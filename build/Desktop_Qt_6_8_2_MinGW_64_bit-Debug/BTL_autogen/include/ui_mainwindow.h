/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.8.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QGraphicsView *graphicsView;
    QLineEdit *stationInput;
    QLineEdit *sourceInput;
    QLineEdit *destinationInput;
    QLineEdit *weightInput;
    QLineEdit *startStationInput;
    QPushButton *addStationButton;
    QPushButton *addRouteButton;
    QPushButton *runButton;
    QPushButton *clearButton;
    QTextEdit *outputArea;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(827, 624);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        graphicsView = new QGraphicsView(centralwidget);
        graphicsView->setObjectName("graphicsView");
        graphicsView->setGeometry(QRect(60, 220, 421, 311));
        stationInput = new QLineEdit(centralwidget);
        stationInput->setObjectName("stationInput");
        stationInput->setGeometry(QRect(20, 30, 113, 28));
        sourceInput = new QLineEdit(centralwidget);
        sourceInput->setObjectName("sourceInput");
        sourceInput->setGeometry(QRect(150, 30, 113, 28));
        destinationInput = new QLineEdit(centralwidget);
        destinationInput->setObjectName("destinationInput");
        destinationInput->setGeometry(QRect(300, 30, 141, 28));
        weightInput = new QLineEdit(centralwidget);
        weightInput->setObjectName("weightInput");
        weightInput->setGeometry(QRect(490, 30, 113, 28));
        startStationInput = new QLineEdit(centralwidget);
        startStationInput->setObjectName("startStationInput");
        startStationInput->setGeometry(QRect(640, 30, 131, 28));
        addStationButton = new QPushButton(centralwidget);
        addStationButton->setObjectName("addStationButton");
        addStationButton->setGeometry(QRect(110, 100, 121, 29));
        addRouteButton = new QPushButton(centralwidget);
        addRouteButton->setObjectName("addRouteButton");
        addRouteButton->setGeometry(QRect(280, 100, 83, 29));
        runButton = new QPushButton(centralwidget);
        runButton->setObjectName("runButton");
        runButton->setGeometry(QRect(420, 100, 83, 29));
        clearButton = new QPushButton(centralwidget);
        clearButton->setObjectName("clearButton");
        clearButton->setGeometry(QRect(560, 100, 83, 29));
        outputArea = new QTextEdit(centralwidget);
        outputArea->setObjectName("outputArea");
        outputArea->setGeometry(QRect(540, 260, 211, 211));
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 827, 25));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        stationInput->setText(QCoreApplication::translate("MainWindow", "Input Station", nullptr));
        sourceInput->setText(QCoreApplication::translate("MainWindow", "Input Source", nullptr));
        destinationInput->setText(QCoreApplication::translate("MainWindow", "Input destination", nullptr));
        weightInput->setText(QCoreApplication::translate("MainWindow", "Input weight", nullptr));
        startStationInput->setText(QCoreApplication::translate("MainWindow", "Input start Station", nullptr));
        addStationButton->setText(QCoreApplication::translate("MainWindow", "ADD STATION", nullptr));
        addRouteButton->setText(QCoreApplication::translate("MainWindow", "ADD ROUTE", nullptr));
        runButton->setText(QCoreApplication::translate("MainWindow", "RUN", nullptr));
        clearButton->setText(QCoreApplication::translate("MainWindow", "CLEAR", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
