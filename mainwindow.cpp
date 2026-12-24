#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QApplication>
#include <QDateTime>
#include <QFile>
#include <QHeaderView>
#include <QMessageBox>
#include <QSqlError>
#include <utility>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QTimer>
#include <QSignalBlocker>

MainWindow::MainWindow() {
  ui = new Ui_MainWindow;
  ui->setupUi(this);

  teams = new QSqlQueryModel(this);
  participants = new QSqlQueryModel(this);
  tasks = new QSqlQueryModel(this);
  solutions = new QSqlQueryModel(this);
  rating = new QSqlQueryModel(this);
  unsolvedTasks = new QSqlQueryModel(this);

  ui->teamsTable->setModel(teams);
  ui->participantsTable->setModel(participants);
  ui->tasksTable->setModel(tasks);
  ui->solutionsTable->setModel(solutions);
  ui->ratingTable->setModel(rating);

  ui->teamCombo->setModel(teams);
  ui->taskCombo->setModel(unsolvedTasks);

  connect(ui->teamsTable->selectionModel(), &QItemSelectionModel::currentRowChanged, this, &MainWindow::loadParticipants);
  connect(ui->teamCombo, &QComboBox::currentIndexChanged, this, &MainWindow::loadUnsolvedTasks);

  connect(ui->tasksTable->selectionModel(), &QItemSelectionModel::currentRowChanged, this, [this]() {
    int row = ui->tasksTable->currentIndex().row();

    if (row >= 0) {
      ui->pointsInput->setValue(tasks->index(row, 3).data().toInt());
    }
  });

  connect(ui->updateButton, &QPushButton::clicked, this, &MainWindow::updatePoints);
  connect(ui->addButton, &QPushButton::clicked, this, &MainWindow::addSolution);
  connect(ui->deleteButton, &QPushButton::clicked, this, &MainWindow::deleteSolution);

  ui->reportCombo->addItem("Общий рейтинг", "getRating.sql");
  ui->reportCombo->addItem("Команды по количеству решений", "getActiveTeams.sql");
  ui->reportCombo->addItem("Первые решения заданий", "getFirstBlood.sql");
  ui->reportCombo->addItem("Баллы команд по категориям", "getCategoryScores.sql");
  ui->reportCombo->addItem("Команды с баллом выше среднего", "getAboveAverage.sql");
  ui->reportCombo->addItem("Задания, решенные менее чем половиной команд", "getHardTasks.sql");
  ui->reportCombo->addItem("Время между первым и последним решением", "getTeamActivity.sql");

  ui->ratingTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

  connect(ui->reportCombo, &QComboBox::currentIndexChanged, this, &MainWindow::loadReport);
  connect(ui->amountInput, &QSpinBox::valueChanged, this, &MainWindow::loadReport);

  connect(ui->addTeamButton, &QPushButton::clicked, this, [this]() { addEntry("team"); });
  connect(ui->addTaskButton, &QPushButton::clicked, this, [this]() { addEntry("task"); });
  connect(ui->addParticipantButton, &QPushButton::clicked, this, [this]() { addEntry("participant"); });

  connect(ui->removeTeamButton, &QPushButton::clicked, this, [this]() { removeEntry("team"); });
  connect(ui->removeTaskButton, &QPushButton::clicked, this, [this]() { removeEntry("task"); });
  connect(ui->removeParticipantButton, &QPushButton::clicked, this, [this]() { removeEntry("participant"); });

  refresh();

  QTimer *timer = new QTimer(this);

  connect(timer, &QTimer::timeout, this, [this]() {
    if (!QApplication::activeModalWidget()) refresh(0, 0, true);
  });

  timer->start(3000);
}

MainWindow::~MainWindow() {
  delete ui;
}

bool MainWindow::prepareQuery(QSqlQuery &query, const QString &filename) {
  QFile file(QApplication::applicationDirPath() + "/sql/query/" + filename);

  if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
    QMessageBox::critical(this, filename, file.errorString());
    return false;
  }

  if (!query.prepare(QString::fromUtf8(file.readAll()))) {
    QMessageBox::critical(this, filename, query.lastError().text());
    return false;
  }

  return true;
}

bool MainWindow::executeQuery(QSqlQuery &query) {
  if (!query.exec()) {
    QString error = query.lastError().text();

    if (query.lastError().nativeErrorCode() == "23505")
      error = "Такая запись уже существует";

    QMessageBox::critical(this, "Ошибка запроса", error);
    return false;
  }

  return true;
}

void MainWindow::loadTeams() {
  QSqlQuery query;

  if (!prepareQuery(query, "getTeams.sql")) return;

  query.bindValue(":competition", 1);

  if (!executeQuery(query)) return;

  teams->setQuery(std::move(query));
  teams->setHeaderData(1, Qt::Horizontal, "Команда");
  teams->setHeaderData(2, Qt::Horizontal, "Учебное заведение");
  teams->setHeaderData(3, Qt::Horizontal, "Участников");

  ui->teamsTable->hideColumn(0);
  ui->teamsTable->resizeColumnsToContents();
  ui->teamsTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
  ui->teamsTable->resizeRowsToContents();
  ui->teamCombo->setModelColumn(1);
  ui->teamsTable->resizeRowsToContents();
}

void MainWindow::loadParticipants() {
  int row = ui->teamsTable->currentIndex().row();

  if (row < 0) return;

  QSqlQuery query;

  if (!prepareQuery(query, "getParticipants.sql")) return;

  query.bindValue(":team", teams->index(row, 0).data());

  if (!executeQuery(query)) return;

  participants->setQuery(std::move(query));
  ui->participantsTable->hideColumn(1);
  participants->setHeaderData(0, Qt::Horizontal, "Никнейм");
  ui->participantsTable->horizontalHeader()->setStretchLastSection(true);
}

void MainWindow::loadTasks() {
  QSqlQuery query;

  if (!prepareQuery(query, "getTasks.sql")) return;

  query.bindValue(":competition", 1);

  if (!executeQuery(query)) return;

  tasks->setQuery(std::move(query));
  tasks->setHeaderData(1, Qt::Horizontal, "Задание");
  tasks->setHeaderData(2, Qt::Horizontal, "Категория");
  tasks->setHeaderData(3, Qt::Horizontal, "Баллы");
  tasks->setHeaderData(4, Qt::Horizontal, "Решений");

  ui->tasksTable->hideColumn(0);
  ui->tasksTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

  QSignalBlocker blockAmount(ui->amountInput);
  ui->amountInput->setMaximum(qMax(1, tasks->rowCount()));
}

void MainWindow::loadSolutions() {
  QSqlQuery query;

  if (!prepareQuery(query, "getSolutions.sql")) return;

  query.bindValue(":competition", 1);

  if (!executeQuery(query)) return;

  solutions->setQuery(std::move(query));
  solutions->setHeaderData(2, Qt::Horizontal, "Команда");
  solutions->setHeaderData(3, Qt::Horizontal, "Задание");
  solutions->setHeaderData(4, Qt::Horizontal, "Баллы");
  solutions->setHeaderData(5, Qt::Horizontal, "Время решения (МСК)");

  ui->solutionsTable->hideColumn(0);
  ui->solutionsTable->hideColumn(1);
  ui->solutionsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void MainWindow::loadReport() {
  QString file = ui->reportCombo->currentData().toString();
  bool active = file == "getActiveTeams.sql";

  ui->amountLabel->setVisible(active);
  ui->amountInput->setVisible(active);

  rating->clear();

  QSqlQuery query;

  if (!prepareQuery(query, file)) return;

  query.bindValue(":competition", 1);
  if (active) query.bindValue(":amount", ui->amountInput->value());

  if (!executeQuery(query)) return;

  rating->setQuery(std::move(query));

  if (file == "getRating.sql" || active) {
    rating->setHeaderData(0, Qt::Horizontal, "Команда");
    rating->setHeaderData(1, Qt::Horizontal, "Решено");
  }

  if (file == "getRating.sql") {
    rating->setHeaderData(2, Qt::Horizontal, "Баллы");
    rating->setHeaderData(3, Qt::Horizontal, "Последнее решение (МСК)");
  }
}

void MainWindow::loadUnsolvedTasks() {
  int row = ui->teamCombo->currentIndex();

  unsolvedTasks->clear();
  ui->addButton->setEnabled(false);

  if (row < 0) return;

  QSqlQuery query;

  if (!prepareQuery(query, "getUnsolvedTasks.sql")) return;

  query.bindValue(":competition", 1);
  query.bindValue(":team", teams->index(row, 0).data());

  if (!executeQuery(query)) return;

  unsolvedTasks->setQuery(std::move(query));
  ui->taskCombo->setModelColumn(1);
  ui->addButton->setEnabled(unsolvedTasks->rowCount() > 0);
}

void MainWindow::updatePoints() {
  int row = ui->tasksTable->currentIndex().row();

  if (row < 0) return;

  int task = tasks->index(row, 0).data().toInt();

  QSqlQuery query;

  if (!prepareQuery(query, "updatePoints.sql")) return;

  query.bindValue(":points", ui->pointsInput->value());
  query.bindValue(":task", task);

  if (!executeQuery(query)) return;

  refresh(0, task);
}

void MainWindow::addSolution() {
  int team = ui->teamCombo->currentIndex();
  int task = ui->taskCombo->currentIndex();

  if (team < 0 || task < 0) return;

  QSqlQuery query;

  if (!prepareQuery(query, "addSolution.sql")) return;

  query.bindValue(":competition", 1);
  query.bindValue(":team", teams->index(team, 0).data());
  query.bindValue(":task", unsolvedTasks->index(task, 0).data());
  query.bindValue(":time", "2026-11-28 " + ui->timeInput->time().toString("HH:mm:ss"));

  if (!executeQuery(query)) return;

  refresh();
}

void MainWindow::deleteSolution() {
  int row = ui->solutionsTable->currentIndex().row();

  if (row < 0) {
    QMessageBox::information(this, "Решения", "Выберите решение в таблице");
    return;
  }

  QString message = "Удалить решение «" + solutions->index(row, 3).data().toString() + "» команды " + solutions->index(row, 2).data().toString() + "?";

  if (QMessageBox::question(this, "Удаление", message, QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes) return;

  QSqlQuery query;

  if (!prepareQuery(query, "deleteSolution.sql")) return;

  query.bindValue(":team", solutions->index(row, 0).data());
  query.bindValue(":task", solutions->index(row, 1).data());

  if (!executeQuery(query)) return;

  refresh();
}

int findRow(QSqlQueryModel *model, int id) {
  for (int row = 0; row < model->rowCount(); row++) {
    if (model->index(row, 0).data().toInt() == id) return row;
  }

  return model->rowCount() ? 0 : -1;
}

void MainWindow::refresh(int teamId, int taskId, bool onlyChanges) {
  if (!dataChanged() && onlyChanges) return;

  int teamRow = ui->teamsTable->currentIndex().row();
  int taskRow = ui->tasksTable->currentIndex().row();

  if (!teamId) teamId = teams->index(teamRow, 0).data().toInt();
  if (!taskId) taskId = tasks->index(taskRow, 0).data().toInt();

  int comboTeam = teams->index(ui->teamCombo->currentIndex(), 0).data().toInt();
  int comboTask = unsolvedTasks->index(ui->taskCombo->currentIndex(), 0).data().toInt();

  QSignalBlocker block(ui->teamCombo);

  participants->clear();
  loadTeams();
  ui->teamsTable->selectRow(findRow(teams, teamId));

  ui->teamCombo->setCurrentIndex(findRow(teams, comboTeam));
  loadUnsolvedTasks();
  ui->taskCombo->setCurrentIndex(findRow(unsolvedTasks, comboTask));

  loadTasks();
  ui->tasksTable->selectRow(findRow(tasks, taskId));

  loadSolutions();
  loadReport();

  ui->addParticipantButton->setEnabled(teams->rowCount() > 0);
  ui->removeTeamButton->setEnabled(teams->rowCount() > 0);
  ui->updateButton->setEnabled(tasks->rowCount() > 0);
  ui->removeTaskButton->setEnabled(tasks->rowCount() > 0);
}

bool MainWindow::dataChanged() {
  QSqlQuery query;
  QFile file(QApplication::applicationDirPath() + "/sql/query/getChanges.sql");

  if (!file.open(QIODevice::ReadOnly) || !query.exec(QString::fromUtf8(file.readAll()))) return false;

  QString current;

  while (query.next()) {
    for (int i = 0; i < 4; i++) current += query.value(i).toString() + "|";
  }

  if (changes == current) return false;

  changes = current;

  return true;
}

void MainWindow::addEntry(QString type) {
  bool team = type == "team";
  bool task = type == "task";
  int row = ui->teamsTable->currentIndex().row();

  if (!team && !task && row < 0) return;

  int teamId = teams->index(row, 0).data().toInt();

  QDialog dialog(this);
  QFormLayout form(&dialog);
  QLineEdit name, detail;
  QSpinBox points;
  QDialogButtonBox buttons(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);

  dialog.setWindowTitle(team ? "Новая команда" : task ? "Новое задание" : "Новый участник");
  dialog.setMinimumWidth(360);

  name.setMaxLength(team || task ? 100 : 50);
  detail.setMaxLength(task ? 50 : 100);

  if (!team && !task) form.addRow("Команда", new QLabel(teams->index(row, 1).data().toString()));
  form.addRow(team || task ? "Название" : "Никнейм", &name);
  if (team || task) form.addRow(team ? "Учебное заведение" : "Категория", &detail);

  if (task) {
    points.setRange(1, ui->pointsInput->maximum());
    points.setValue(100);
    form.addRow("Баллы", &points);
  }

  form.addRow(&buttons);

  connect(&buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
  connect(&buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

  while (dialog.exec() == QDialog::Accepted) {
    if (!name.text().trimmed().isEmpty() && (!(team || task) || !detail.text().trimmed().isEmpty())) break;
    QMessageBox::warning(this, "Добавление", "Заполните все поля");
  }

  if (dialog.result() != QDialog::Accepted) return;

  QSqlDatabase db = QSqlDatabase::database();

  if (!db.transaction()) {
    QMessageBox::critical(this, "База данных", db.lastError().text());
    return;
  }

  QSqlQuery query;
  QString file = team ? "addTeam.sql" : task ? "addTask.sql" : "addParticipant.sql";
  bool ok = prepareQuery(query, file);

  if (ok) {
    if (team || task) {
      query.bindValue(":name", name.text().trimmed());
      query.bindValue(team ? ":organization" : ":category", detail.text().trimmed());

      if (task) query.bindValue(":points", points.value());
    } else {
      query.bindValue(":id", teamId);
      query.bindValue(":nickname", name.text().trimmed());
    }

    ok = executeQuery(query);
  }

  int id = 0;

  if (ok && (team || task)) {
    ok = query.next();

    if (ok) id = query.value(0).toInt();

    query.finish();
  }

  if (ok && team) {
    ok = prepareQuery(query, "registerTeam.sql");

    if (ok) {
      query.bindValue(":id", id);
      ok = executeQuery(query);
    }
  }

  if (!ok || !db.commit()) {
    if (ok) QMessageBox::critical(this, "База данных", db.lastError().text());

    db.rollback();
    return;
  }

  refresh(team ? id : teamId, task ? id : 0);
}

void MainWindow::removeEntry(QString type) {
  QTableView *table = ui->participantsTable;
  QStringList files;
  QString warning;

  if (type == "team") {
    table = ui->teamsTable;
    files << "clearTeamSolutions" << "unregisterTeam" << "clearParticipants" << "deleteTeam";
    warning = "Вместе с командой будут удалены ее участники, регистрация и решения";
  } else if (type == "task") {
    table = ui->tasksTable;
    files << "clearTaskSolutions" << "deleteTask";
    warning = "Все решения этого задания будут удалены. Рейтинг изменится";
  } else {
    files << "deleteParticipant";
    warning = "Решения команды сохранятся";
  }

  int row = table->currentIndex().row();

  if (row < 0) {
    QMessageBox::information(this, "Удаление", "Сначала выберите строку");
    return;
  }

  int column = type == "participant" ? 1 : 0;
  int id = table->model()->index(row, column).data().toInt();
  QString name = table->model()->index(row, 1 - column).data().toString();
  QString message = "Удалить «" + name + "»?\n" + warning;

  if (QMessageBox::question(this, "Удаление", message, QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes) return;

  QSqlDatabase db = QSqlDatabase::database();

  if (!db.transaction()) {
    QMessageBox::critical(this, "База данных", db.lastError().text());
    return;
  }

  for (const QString &file : files) {
    QSqlQuery query;

    if (!prepareQuery(query, file + ".sql")) {
      db.rollback();
      return;
    }

    query.bindValue(":id", id);

    if (!executeQuery(query)) {
      db.rollback();
      return;
    }
  }

  if (!db.commit()) {
    QMessageBox::critical(this, "База данных", db.lastError().text());
    db.rollback();
    return;
  }

  refresh();
}
