/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>
#include <qcustomplot.h>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QCustomPlot *grafica1;
    QPushButton *conectar;
    QLineEdit *Addresserver;
    QLabel *label;
    QLabel *label_2;
    QLineEdit *port;
    QLineEdit *CantDatos;
    QLabel *label_3;
    QPushButton *solicitar;
    QCustomPlot *grafica2;
    QTextEdit *debug;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(855, 574);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        grafica1 = new QCustomPlot(centralwidget);
        grafica1->setObjectName("grafica1");
        grafica1->setGeometry(QRect(0, 0, 421, 321));
        conectar = new QPushButton(centralwidget);
        conectar->setObjectName("conectar");
        conectar->setGeometry(QRect(170, 400, 75, 31));
        Addresserver = new QLineEdit(centralwidget);
        Addresserver->setObjectName("Addresserver");
        Addresserver->setGeometry(QRect(30, 360, 211, 22));
        label = new QLabel(centralwidget);
        label->setObjectName("label");
        label->setGeometry(QRect(30, 340, 49, 16));
        label_2 = new QLabel(centralwidget);
        label_2->setObjectName("label_2");
        label_2->setGeometry(QRect(30, 390, 49, 16));
        port = new QLineEdit(centralwidget);
        port->setObjectName("port");
        port->setGeometry(QRect(30, 410, 113, 22));
        CantDatos = new QLineEdit(centralwidget);
        CantDatos->setObjectName("CantDatos");
        CantDatos->setGeometry(QRect(280, 360, 113, 22));
        label_3 = new QLabel(centralwidget);
        label_3->setObjectName("label_3");
        label_3->setGeometry(QRect(260, 340, 151, 16));
        solicitar = new QPushButton(centralwidget);
        solicitar->setObjectName("solicitar");
        solicitar->setGeometry(QRect(280, 390, 111, 41));
        grafica2 = new QCustomPlot(centralwidget);
        grafica2->setObjectName("grafica2");
        grafica2->setGeometry(QRect(420, 0, 431, 321));
        debug = new QTextEdit(centralwidget);
        debug->setObjectName("debug");
        debug->setGeometry(QRect(30, 450, 811, 81));
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 855, 22));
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
        conectar->setText(QCoreApplication::translate("MainWindow", "conectar", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "IP", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "Puerto", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "cantidad de datos solicitda", nullptr));
        solicitar->setText(QCoreApplication::translate("MainWindow", "enviar", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
