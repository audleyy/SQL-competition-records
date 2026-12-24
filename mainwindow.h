#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSqlQuery>
#include <QSqlQueryModel>

class Ui_MainWindow;

class MainWindow : public QMainWindow {
private:
  Ui_MainWindow *ui;

  QSqlQueryModel *teams;
  QSqlQueryModel *participants;
  QSqlQueryModel *tasks;
  QSqlQueryModel *solutions;
  QSqlQueryModel *rating;
  QSqlQueryModel *unsolvedTasks;

  bool prepareQuery(QSqlQuery &query, const QString &filename);
  bool executeQuery(QSqlQuery &query);

  void loadTeams();
  void loadParticipants();
  void loadTasks();
  void loadSolutions();
  void loadReport();
  void loadUnsolvedTasks();

  QString changes;

  void refresh(int teamId = 0, int taskId = 0, bool onlyChanges = false);
  bool dataChanged();

  void addEntry(QString type);
  void removeEntry(QString type);

  void updatePoints();
  void addSolution();
  void deleteSolution();

public:
  MainWindow();
  ~MainWindow();
};

#endif
