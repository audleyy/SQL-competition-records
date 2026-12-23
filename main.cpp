#include <QApplication>
#include <QMessageBox>
#include <QSqlDatabase>
#include <QSqlError>

#include "mainwindow.h"

int main(int argc, char *argv[]) {
  QApplication app(argc, argv);

  QSqlDatabase db = QSqlDatabase::addDatabase("QPSQL");
  db.setDatabaseName("ctf");

  if (!db.open()) {
    QMessageBox::critical(nullptr, "Ошибка подключения", db.lastError().text());
    return 1;
  }

  MainWindow window;
  window.show();

  return app.exec();
}
