#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QApplication>
#include <QDateTime>
#include <QFile>
#include <QHeaderView>
#include <QMessageBox>
#include <QSqlError>
#include <utility>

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
  connect(ui->findButton, &QPushButton::clicked, this, &MainWindow::loadActiveTeams);
  connect(ui->ratingButton, &QPushButton::clicked, this, &MainWindow::loadRating);

  loadTeams();
  loadTasks();
  loadSolutions();
  loadRating();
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
    QMessageBox::critical(this, "Ошибка запроса", query.lastError().text());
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
  ui->teamsTable->selectRow(0);
}

void MainWindow::loadParticipants() {
  int row = ui->teamsTable->currentIndex().row();
  if (row < 0) return;

  QSqlQuery query;
  if (!prepareQuery(query, "getParticipants.sql")) return;

  query.bindValue(":team", teams->index(row, 0).data());

  if (!executeQuery(query)) return;

  participants->setQuery(std::move(query));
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
  ui->tasksTable->selectRow(0);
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

void MainWindow::loadRating() {
  QSqlQuery query;
  if (!prepareQuery(query, "getRating.sql")) return;

  query.bindValue(":competition", 1);

  if (!executeQuery(query)) return;

  rating->setQuery(std::move(query));
  rating->setHeaderData(0, Qt::Horizontal, "Команда");
  rating->setHeaderData(1, Qt::Horizontal, "Решено");
  rating->setHeaderData(2, Qt::Horizontal, "Баллы");
  rating->setHeaderData(3, Qt::Horizontal, "Последнее решение (МСК)");
  ui->ratingTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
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

void MainWindow::loadActiveTeams() {
  QSqlQuery query;
  if (!prepareQuery(query, "getActiveTeams.sql")) return;

  query.bindValue(":competition", 1);
  query.bindValue(":amount", ui->amountInput->value());

  if (!executeQuery(query)) return;

  rating->setQuery(std::move(query));
  rating->setHeaderData(0, Qt::Horizontal, "Команда");
  rating->setHeaderData(1, Qt::Horizontal, "Решено");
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

  loadTasks();
  for (int i = 0; i < tasks->rowCount(); i++) {
    if (tasks->index(i, 0).data().toInt() == task) {
      ui->tasksTable->selectRow(i);
      break;
    }
  }
  loadSolutions();
  loadRating();
  loadUnsolvedTasks();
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

  loadSolutions();
  loadTasks();
  loadRating();
  loadUnsolvedTasks();
}

void MainWindow::deleteSolution() {
  int row = ui->solutionsTable->currentIndex().row();
  if (row < 0) {
    QMessageBox::information(this, "Решения", "Выберите решение в таблице.");
    return;
  }

  QString message = "Удалить решение «" + solutions->index(row, 3).data().toString() + "» команды " + solutions->index(row, 2).data().toString() + "?";
  if (QMessageBox::question(this, "Удаление", message, QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes) return;

  QSqlQuery query;
  if (!prepareQuery(query, "deleteSolution.sql")) return;

  query.bindValue(":team", solutions->index(row, 0).data());
  query.bindValue(":task", solutions->index(row, 1).data());
  
  if (!executeQuery(query)) return;

  loadSolutions();
  loadTasks();
  loadRating();
  loadUnsolvedTasks();
}
