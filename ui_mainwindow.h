/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.11.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableView>
#include <QtWidgets/QTimeEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralWidget;
    QVBoxLayout *mainLayout;
    QLabel *titleLabel;
    QTabWidget *mainTabs;
    QWidget *teamsTab;
    QHBoxLayout *teamsPageLayout;
    QGroupBox *teamsBox;
    QVBoxLayout *teamsLayout;
    QTableView *teamsTable;
    QHBoxLayout *teamsButtons;
    QPushButton *addTeamButton;
    QPushButton *removeTeamButton;
    QGroupBox *participantsBox;
    QVBoxLayout *participantsLayout;
    QTableView *participantsTable;
    QHBoxLayout *participantsButtons;
    QPushButton *addParticipantButton;
    QPushButton *removeParticipantButton;
    QWidget *tasksTab;
    QVBoxLayout *tasksPageLayout;
    QTableView *tasksTable;
    QHBoxLayout *pointsLayout;
    QLabel *pointsLabel;
    QSpinBox *pointsInput;
    QPushButton *updateButton;
    QPushButton *addTaskButton;
    QPushButton *removeTaskButton;
    QWidget *solutionsTab;
    QVBoxLayout *solutionsPageLayout;
    QGroupBox *entryBox;
    QVBoxLayout *entryLayout;
    QHBoxLayout *fieldsLayout;
    QLabel *teamLabel;
    QComboBox *teamCombo;
    QLabel *taskLabel;
    QComboBox *taskCombo;
    QLabel *timeLabel;
    QTimeEdit *timeInput;
    QPushButton *addButton;
    QTableView *solutionsTable;
    QPushButton *deleteButton;
    QWidget *ratingTab;
    QVBoxLayout *ratingPageLayout;
    QHBoxLayout *filterLayout;
    QComboBox *reportCombo;
    QLabel *amountLabel;
    QSpinBox *amountInput;
    QTableView *ratingTable;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1000, 600);
        centralWidget = new QWidget(MainWindow);
        centralWidget->setObjectName("centralWidget");
        mainLayout = new QVBoxLayout(centralWidget);
        mainLayout->setObjectName("mainLayout");
        titleLabel = new QLabel(centralWidget);
        titleLabel->setObjectName("titleLabel");

        mainLayout->addWidget(titleLabel);

        mainTabs = new QTabWidget(centralWidget);
        mainTabs->setObjectName("mainTabs");
        teamsTab = new QWidget();
        teamsTab->setObjectName("teamsTab");
        teamsPageLayout = new QHBoxLayout(teamsTab);
        teamsPageLayout->setObjectName("teamsPageLayout");
        teamsBox = new QGroupBox(teamsTab);
        teamsBox->setObjectName("teamsBox");
        teamsLayout = new QVBoxLayout(teamsBox);
        teamsLayout->setObjectName("teamsLayout");
        teamsTable = new QTableView(teamsBox);
        teamsTable->setObjectName("teamsTable");
        teamsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
        teamsTable->setSelectionMode(QAbstractItemView::SingleSelection);
        teamsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

        teamsLayout->addWidget(teamsTable);

        teamsButtons = new QHBoxLayout();
        teamsButtons->setObjectName("teamsButtons");
        addTeamButton = new QPushButton(teamsBox);
        addTeamButton->setObjectName("addTeamButton");

        teamsButtons->addWidget(addTeamButton);

        removeTeamButton = new QPushButton(teamsBox);
        removeTeamButton->setObjectName("removeTeamButton");

        teamsButtons->addWidget(removeTeamButton);


        teamsLayout->addLayout(teamsButtons);


        teamsPageLayout->addWidget(teamsBox);

        participantsBox = new QGroupBox(teamsTab);
        participantsBox->setObjectName("participantsBox");
        participantsLayout = new QVBoxLayout(participantsBox);
        participantsLayout->setObjectName("participantsLayout");
        participantsTable = new QTableView(participantsBox);
        participantsTable->setObjectName("participantsTable");
        participantsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
        participantsTable->setSelectionMode(QAbstractItemView::SingleSelection);
        participantsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

        participantsLayout->addWidget(participantsTable);

        participantsButtons = new QHBoxLayout();
        participantsButtons->setObjectName("participantsButtons");
        addParticipantButton = new QPushButton(participantsBox);
        addParticipantButton->setObjectName("addParticipantButton");

        participantsButtons->addWidget(addParticipantButton);

        removeParticipantButton = new QPushButton(participantsBox);
        removeParticipantButton->setObjectName("removeParticipantButton");

        participantsButtons->addWidget(removeParticipantButton);


        participantsLayout->addLayout(participantsButtons);


        teamsPageLayout->addWidget(participantsBox);

        teamsPageLayout->setStretch(0, 3);
        teamsPageLayout->setStretch(1, 1);
        mainTabs->addTab(teamsTab, QString());
        tasksTab = new QWidget();
        tasksTab->setObjectName("tasksTab");
        tasksPageLayout = new QVBoxLayout(tasksTab);
        tasksPageLayout->setObjectName("tasksPageLayout");
        tasksTable = new QTableView(tasksTab);
        tasksTable->setObjectName("tasksTable");
        tasksTable->setSelectionBehavior(QAbstractItemView::SelectRows);
        tasksTable->setSelectionMode(QAbstractItemView::SingleSelection);
        tasksTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

        tasksPageLayout->addWidget(tasksTable);

        pointsLayout = new QHBoxLayout();
        pointsLayout->setObjectName("pointsLayout");
        pointsLabel = new QLabel(tasksTab);
        pointsLabel->setObjectName("pointsLabel");

        pointsLayout->addWidget(pointsLabel);

        pointsInput = new QSpinBox(tasksTab);
        pointsInput->setObjectName("pointsInput");
        pointsInput->setMaximum(2147483647);
        pointsInput->setMinimum(1);

        pointsLayout->addWidget(pointsInput);

        updateButton = new QPushButton(tasksTab);
        updateButton->setObjectName("updateButton");

        pointsLayout->addWidget(updateButton);

        addTaskButton = new QPushButton(tasksTab);
        addTaskButton->setObjectName("addTaskButton");

        pointsLayout->addWidget(addTaskButton);

        removeTaskButton = new QPushButton(tasksTab);
        removeTaskButton->setObjectName("removeTaskButton");

        pointsLayout->addWidget(removeTaskButton);


        tasksPageLayout->addLayout(pointsLayout);

        mainTabs->addTab(tasksTab, QString());
        solutionsTab = new QWidget();
        solutionsTab->setObjectName("solutionsTab");
        solutionsPageLayout = new QVBoxLayout(solutionsTab);
        solutionsPageLayout->setObjectName("solutionsPageLayout");
        entryBox = new QGroupBox(solutionsTab);
        entryBox->setObjectName("entryBox");
        entryLayout = new QVBoxLayout(entryBox);
        entryLayout->setObjectName("entryLayout");
        fieldsLayout = new QHBoxLayout();
        fieldsLayout->setObjectName("fieldsLayout");
        teamLabel = new QLabel(entryBox);
        teamLabel->setObjectName("teamLabel");

        fieldsLayout->addWidget(teamLabel);

        teamCombo = new QComboBox(entryBox);
        teamCombo->setObjectName("teamCombo");

        fieldsLayout->addWidget(teamCombo);

        taskLabel = new QLabel(entryBox);
        taskLabel->setObjectName("taskLabel");

        fieldsLayout->addWidget(taskLabel);

        taskCombo = new QComboBox(entryBox);
        taskCombo->setObjectName("taskCombo");

        fieldsLayout->addWidget(taskCombo);

        timeLabel = new QLabel(entryBox);
        timeLabel->setObjectName("timeLabel");

        fieldsLayout->addWidget(timeLabel);

        timeInput = new QTimeEdit(entryBox);
        timeInput->setObjectName("timeInput");
        timeInput->setMinimumTime(QTime(12, 0, 0));
        timeInput->setTime(QTime(12, 0, 0));

        fieldsLayout->addWidget(timeInput);

        addButton = new QPushButton(entryBox);
        addButton->setObjectName("addButton");

        fieldsLayout->addWidget(addButton);

        fieldsLayout->setStretch(1, 2);
        fieldsLayout->setStretch(3, 2);

        entryLayout->addLayout(fieldsLayout);


        solutionsPageLayout->addWidget(entryBox);

        solutionsTable = new QTableView(solutionsTab);
        solutionsTable->setObjectName("solutionsTable");
        solutionsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
        solutionsTable->setSelectionMode(QAbstractItemView::SingleSelection);
        solutionsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

        solutionsPageLayout->addWidget(solutionsTable);

        deleteButton = new QPushButton(solutionsTab);
        deleteButton->setObjectName("deleteButton");

        solutionsPageLayout->addWidget(deleteButton);

        mainTabs->addTab(solutionsTab, QString());
        ratingTab = new QWidget();
        ratingTab->setObjectName("ratingTab");
        ratingPageLayout = new QVBoxLayout(ratingTab);
        ratingPageLayout->setObjectName("ratingPageLayout");
        filterLayout = new QHBoxLayout();
        filterLayout->setObjectName("filterLayout");
        reportCombo = new QComboBox(ratingTab);
        reportCombo->setObjectName("reportCombo");

        filterLayout->addWidget(reportCombo);

        amountLabel = new QLabel(ratingTab);
        amountLabel->setObjectName("amountLabel");

        filterLayout->addWidget(amountLabel);

        amountInput = new QSpinBox(ratingTab);
        amountInput->setObjectName("amountInput");
        amountInput->setMaximum(12);
        amountInput->setMinimum(1);

        filterLayout->addWidget(amountInput);

        filterLayout->setStretch(0, 1);

        ratingPageLayout->addLayout(filterLayout);

        ratingTable = new QTableView(ratingTab);
        ratingTable->setObjectName("ratingTable");
        ratingTable->setSelectionBehavior(QAbstractItemView::SelectRows);
        ratingTable->setSelectionMode(QAbstractItemView::SingleSelection);
        ratingTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

        ratingPageLayout->addWidget(ratingTable);

        mainTabs->addTab(ratingTab, QString());

        mainLayout->addWidget(mainTabs);

        MainWindow->setCentralWidget(centralWidget);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "CTF Manager \342\200\224 CyberNSK", nullptr));
        titleLabel->setText(QCoreApplication::translate("MainWindow", "CyberNSK   \342\200\242   \320\241\321\202\321\203\320\264\320\265\320\275\321\207\320\265\321\201\320\272\320\270\320\271 \320\267\320\260\321\207\320\265\321\202   \342\200\242   28 \320\275\320\276\321\217\320\261\321\200\321\217 2026", nullptr));
        teamsBox->setTitle(QCoreApplication::translate("MainWindow", "\320\232\320\276\320\274\320\260\320\275\320\264\321\213", nullptr));
        addTeamButton->setText(QCoreApplication::translate("MainWindow", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214", nullptr));
        removeTeamButton->setText(QCoreApplication::translate("MainWindow", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214", nullptr));
        participantsBox->setTitle(QCoreApplication::translate("MainWindow", "\320\241\320\276\321\201\321\202\320\260\320\262 \320\272\320\276\320\274\320\260\320\275\320\264\321\213", nullptr));
        addParticipantButton->setText(QCoreApplication::translate("MainWindow", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214", nullptr));
        removeParticipantButton->setText(QCoreApplication::translate("MainWindow", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214", nullptr));
        mainTabs->setTabText(mainTabs->indexOf(teamsTab), QCoreApplication::translate("MainWindow", "\320\232\320\276\320\274\320\260\320\275\320\264\321\213", nullptr));
        pointsLabel->setText(QCoreApplication::translate("MainWindow", "\320\221\320\260\320\273\320\273\321\213 \320\267\320\260 \320\262\321\213\320\261\321\200\320\260\320\275\320\275\320\276\320\265 \320\267\320\260\320\264\320\260\320\275\320\270\320\265", nullptr));
        updateButton->setText(QCoreApplication::translate("MainWindow", "\320\230\320\267\320\274\320\265\320\275\320\270\321\202\321\214 \321\201\321\202\320\276\320\270\320\274\320\276\321\201\321\202\321\214", nullptr));
        addTaskButton->setText(QCoreApplication::translate("MainWindow", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214 \320\267\320\260\320\264\320\260\320\275\320\270\320\265", nullptr));
        removeTaskButton->setText(QCoreApplication::translate("MainWindow", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214 \320\267\320\260\320\264\320\260\320\275\320\270\320\265", nullptr));
        mainTabs->setTabText(mainTabs->indexOf(tasksTab), QCoreApplication::translate("MainWindow", "\320\227\320\260\320\264\320\260\320\275\320\270\321\217", nullptr));
        entryBox->setTitle(QCoreApplication::translate("MainWindow", "\320\240\320\265\320\263\320\270\321\201\321\202\321\200\320\260\321\206\320\270\321\217 \321\200\320\265\321\210\320\265\320\275\320\270\321\217", nullptr));
        teamLabel->setText(QCoreApplication::translate("MainWindow", "\320\232\320\276\320\274\320\260\320\275\320\264\320\260", nullptr));
        taskLabel->setText(QCoreApplication::translate("MainWindow", "\320\227\320\260\320\264\320\260\320\275\320\270\320\265", nullptr));
        timeLabel->setText(QCoreApplication::translate("MainWindow", "\320\222\321\200\320\265\320\274\321\217 (\320\234\320\241\320\232)", nullptr));
        timeInput->setDisplayFormat(QCoreApplication::translate("MainWindow", "HH:mm:ss", nullptr));
        addButton->setText(QCoreApplication::translate("MainWindow", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214", nullptr));
        deleteButton->setText(QCoreApplication::translate("MainWindow", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214 \320\262\321\213\320\261\321\200\320\260\320\275\320\275\320\276\320\265 \321\200\320\265\321\210\320\265\320\275\320\270\320\265", nullptr));
        mainTabs->setTabText(mainTabs->indexOf(solutionsTab), QCoreApplication::translate("MainWindow", "\320\240\320\265\321\210\320\265\320\275\320\270\321\217", nullptr));
#if QT_CONFIG(accessibility)
        reportCombo->setAccessibleName(QCoreApplication::translate("MainWindow", "\320\222\320\270\320\264 \320\276\321\202\321\207\320\265\321\202\320\260", nullptr));
#endif // QT_CONFIG(accessibility)
        amountLabel->setText(QCoreApplication::translate("MainWindow", "\320\234\320\270\320\275\320\270\320\274\321\203\320\274 \321\200\320\265\321\210\320\265\320\275\320\275\321\213\321\205 \320\267\320\260\320\264\320\260\320\275\320\270\320\271", nullptr));
        mainTabs->setTabText(mainTabs->indexOf(ratingTab), QCoreApplication::translate("MainWindow", "\320\240\320\265\320\271\321\202\320\270\320\275\320\263", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
