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
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>
#include <musicplayer.h>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QWidget *menuButtonWidge;
    QPushButton *menuStartButton;
    QPushButton *menuEndButton;
    MusicPlayer *playmusicWidegt;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 600);
        MainWindow->setMinimumSize(QSize(800, 600));
        MainWindow->setMaximumSize(QSize(800, 600));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        menuButtonWidge = new QWidget(centralwidget);
        menuButtonWidge->setObjectName("menuButtonWidge");
        menuButtonWidge->setGeometry(QRect(270, 360, 241, 91));
        menuStartButton = new QPushButton(menuButtonWidge);
        menuStartButton->setObjectName("menuStartButton");
        menuStartButton->setGeometry(QRect(11, -2, 221, 41));
        menuEndButton = new QPushButton(menuButtonWidge);
        menuEndButton->setObjectName("menuEndButton");
        menuEndButton->setGeometry(QRect(11, 43, 221, 41));
        menuEndButton->setAutoRepeatDelay(300);
        playmusicWidegt = new MusicPlayer(centralwidget);
        playmusicWidegt->setObjectName("playmusicWidegt");
        playmusicWidegt->setGeometry(QRect(760, 0, 40, 40));
        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        menuEndButton->setDefault(true);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        menuStartButton->setText(QCoreApplication::translate("MainWindow", "\345\274\200\345\247\213\346\270\270\346\210\217", nullptr));
        menuEndButton->setText(QCoreApplication::translate("MainWindow", "\351\200\200\345\207\272\346\270\270\346\210\217", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
