package main

import (
	"database/sql"
	"fmt"
	"os"
	"path/filepath"
	"regexp"
	"strings"
	"text/tabwriter"
	"time"

	_ "github.com/lib/pq"
)

const competitionID = 1

type request struct {
	file  string
	title string
	args  []any
}

type team struct {
	id   int64
	name string
}

func main() {
	if err := run(); err != nil {
		fmt.Fprintln(os.Stderr, "Ошибка:", err)
		os.Exit(1)
	}
}

func sqlDir() (string, error) {
	exe, _ := os.Executable()

	for _, root := range []string{filepath.Dir(exe), ".", ".."} {
		dir := filepath.Join(root, "sql")
		info, err := os.Stat(filepath.Join(dir, "query"))
		if err == nil && info.IsDir() {
			return dir, nil
		}
	}

	return "", fmt.Errorf("не найдена папка sql/query")
}

var sqlMarker = regexp.MustCompile(`::|:[a-zA-Z_][a-zA-Z_0-9]*`)

func loadQuery(dir, name string) (string, error) {
	data, err := os.ReadFile(filepath.Join(dir, "query", name+".sql"))
	if err != nil {
		return "", err
	}

	// Заменяем :имя на $1, $2 и т. д., сохраняя приведения типов PostgreSQL (::).
	params := make(map[string]string)
	text := sqlMarker.ReplaceAllStringFunc(string(data), func(key string) string {
		if key == "::" {
			return key
		}

		if _, exists := params[key]; !exists {
			params[key] = fmt.Sprintf("$%d", len(params)+1)
		}

		return params[key]
	})

	return text, nil
}

func run() error {
	dir, err := sqlDir()
	if err != nil {
		return err
	}

	if os.Getenv("PGHOST") == "" {
		os.Setenv("PGHOST", "/var/run/postgresql")
	}
	if os.Getenv("PGDATABASE") == "" {
		os.Setenv("PGDATABASE", "ctf")
	}

	db, err := sql.Open("postgres", "connect_timeout=5")
	if err != nil {
		return err
	}
	defer db.Close()

	tx, err := db.Begin()
	if err != nil {
		return err
	}
	defer tx.Rollback()

	fmt.Println("CyberNSK — данные соревнования")
	if err := printReports(tx, dir); err != nil {
		return err
	}

	fmt.Println("\nИзменения в транзакции")
	if err := testChanges(tx, dir); err != nil {
		return err
	}

	if err := tx.Rollback(); err != nil {
		return err
	}

	fmt.Println("ROLLBACK — изменения отменены.")
	return nil
}

func printReports(tx *sql.Tx, dir string) error {
	reports := []request{
		{"getTeams", "Команды", []any{competitionID}},
		{"getParticipants", "Участники", nil},
		{"getTasks", "Задания", []any{competitionID}},
		{"getSolutions", "История решений", []any{competitionID}},
		{"getUnsolvedTasks", "Нерешенные задания", []any{competitionID}},
		{"getRating", "Общий рейтинг", []any{competitionID}},
		{"getActiveTeams", "Команды с восемью и более решениями", []any{competitionID, 8}},
		{"getFirstBlood", "Первые решения", nil},
		{"getCategoryScores", "Баллы по категориям", nil},
		{"getAboveAverage", "Команды выше среднего", nil},
		{"getHardTasks", "Задания, решенные менее чем половиной команд", nil},
		{"getTeamActivity", "Время между первым и последним решением", nil},
		{"getChanges", "Проверка изменений", nil},
	}

	var selected team
	for _, report := range reports {
		if report.file == "getParticipants" || report.file == "getUnsolvedTasks" {
			if selected.name == "" {
				continue
			}

			report.title += " — " + selected.name
			report.args = append(report.args, selected.id)
		}

		fmt.Printf("\n%s (%s.sql)\n", report.title, report.file)
		text, err := loadQuery(dir, report.file)
		if err != nil {
			return err
		}

		rows, err := tx.Query(text, report.args...)
		if err != nil {
			return fmt.Errorf("%s.sql: %w", report.file, err)
		}

		if err := printRows(rows, report.file, &selected); err != nil {
			return fmt.Errorf("%s.sql: %w", report.file, err)
		}
	}

	return nil
}

func insertReturningID(tx *sql.Tx, dir, file string, args ...any) (int64, error) {
	text, err := loadQuery(dir, file)
	if err != nil {
		return 0, err
	}

	var id int64
	if err := tx.QueryRow(text, args...).Scan(&id); err != nil {
		return 0, fmt.Errorf("%s.sql: %w", file, err)
	}

	return id, nil
}

func testChanges(tx *sql.Tx, dir string) error {
	suffix := fmt.Sprint(time.Now().UnixNano())
	nickname := "student_" + suffix

	teamID, err := insertReturningID(tx, dir, "addTeam", "Test_"+suffix, "НГТУ")
	if err != nil {
		return err
	}
	fmt.Println("Создана тестовая команда (addTeam.sql)")

	taskID, err := insertReturningID(tx, dir, "addTask", "Task_"+suffix, "Web", 100)
	if err != nil {
		return err
	}
	fmt.Println("Создано тестовое задание (addTask.sql)")

	setup := []request{
		{"registerTeam", "Регистрация команды", []any{teamID}},
		{"addParticipant", "Добавление участника", []any{teamID, nickname}},
	}
	if err := executeAll(tx, dir, setup); err != nil {
		return err
	}

	text, err := loadQuery(dir, "getParticipants")
	if err != nil {
		return err
	}

	var name string
	var participantID int64
	if err := tx.QueryRow(text, teamID).Scan(&name, &participantID); err != nil {
		return fmt.Errorf("getParticipants.sql: %w", err)
	}

	if name != nickname {
		return fmt.Errorf("не удалось подтвердить добавление участника")
	}

	solution := request{"addSolution", "Добавление решения", []any{competitionID, teamID, taskID, "2026-11-28 15:10"}}
	actions := []request{
		{"addParticipant", "Добавление второго участника", []any{teamID, "second_" + suffix}},
		solution,
		{"updatePoints", "Изменение стоимости до 150 баллов", []any{150, taskID}},
		{"deleteSolution", "Удаление одного решения", []any{teamID, taskID}},
		{"deleteParticipant", "Удаление одного участника", []any{participantID}},

		solution,
		{"clearTaskSolutions", "Удаление решений задания", []any{taskID}},
		solution,
		{"clearTeamSolutions", "Удаление решений команды", []any{teamID}},

		{"deleteTask", "Удаление задания", []any{taskID}},
		{"unregisterTeam", "Отмена регистрации", []any{teamID}},
		{"clearParticipants", "Удаление остальных участников", []any{teamID}},
		{"deleteTeam", "Удаление команды", []any{teamID}},
	}

	return executeAll(tx, dir, actions)
}

func executeAll(tx *sql.Tx, dir string, actions []request) error {
	for _, action := range actions {
		if err := execute(tx, dir, action); err != nil {
			return err
		}
	}

	return nil
}

func execute(tx *sql.Tx, dir string, r request) error {
	text, err := loadQuery(dir, r.file)
	if err != nil {
		return err
	}

	result, err := tx.Exec(text, r.args...)
	if err != nil {
		return fmt.Errorf("%s.sql: %w", r.file, err)
	}

	n, err := result.RowsAffected()
	if err != nil {
		return err
	}

	if n != 1 {
		return fmt.Errorf("%s.sql: ожидалась одна строка, получено %d", r.file, n)
	}

	fmt.Printf("%s (%s.sql) — затронуто строк: %d\n", r.title, r.file, n)
	return nil
}

func printRows(rows *sql.Rows, file string, selected *team) error {
	defer rows.Close()

	if file == "getChanges" {
		count := 0
		for rows.Next() {
			count++
		}

		if err := rows.Err(); err != nil {
			return err
		}

		fmt.Println("Проверено версий строк:", count)
		return nil
	}

	names, err := rows.Columns()
	if err != nil {
		return err
	}

	out := tabwriter.NewWriter(os.Stdout, 0, 4, 3, ' ', 0)
	var headers []string
	if file == "getRating" {
		headers = append(headers, "Место")
	}

	for _, name := range names {
		if name != "id" {
			headers = append(headers, name)
		}
	}
	fmt.Fprintln(out, strings.Join(headers, "\t"))

	values := make([]any, len(names))
	dest := make([]any, len(names))
	for i := range dest {
		dest[i] = &values[i]
	}

	count := 0
	for rows.Next() {
		if err := rows.Scan(dest...); err != nil {
			return err
		}
		count++

		if file == "getTeams" && (count == 1 || values[1] == "SqWD") {
			selected.id = values[0].(int64)
			selected.name = values[1].(string)
		}

		var fields []string
		if file == "getRating" {
			fields = append(fields, fmt.Sprint(count))
		}

		for i, value := range values {
			if names[i] != "id" {
				fields = append(fields, formatValue(value))
			}
		}

		fmt.Fprintln(out, strings.Join(fields, "\t"))
	}

	if err := rows.Err(); err != nil {
		return err
	}

	if count == 0 {
		fmt.Fprintln(out, "Нет данных.")
	}

	return out.Flush()
}

func formatValue(value any) string {
	switch v := value.(type) {
	case nil:
		return "—"
	case time.Time:
		return v.Format("02.01.2006 15:04:05")
	case []byte:
		return string(v)
	default:
		return fmt.Sprint(v)
	}
}
