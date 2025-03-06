/********************************************************************************
** Form generated from reading UI file 'playwidget.ui'
**
** Created by: Qt User Interface Compiler version 6.8.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PLAYWIDGET_H
#define UI_PLAYWIDGET_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_playwidget
{
public:
    QAction *actioneconomy_view;
    QAction *actionpopulation_view;
    QWidget *centralwidget;

    void setupUi(QMainWindow *playwidget)
    {
        if (playwidget->objectName().isEmpty())
            playwidget->setObjectName("playwidget");
        playwidget->resize(800, 600);
        playwidget->setMinimumSize(QSize(800, 600));
        playwidget->setMaximumSize(QSize(800, 600));
        actioneconomy_view = new QAction(playwidget);
        actioneconomy_view->setObjectName("actioneconomy_view");
        actionpopulation_view = new QAction(playwidget);
        actionpopulation_view->setObjectName("actionpopulation_view");
        centralwidget = new QWidget(playwidget);
        centralwidget->setObjectName("centralwidget");
        playwidget->setCentralWidget(centralwidget);

        retranslateUi(playwidget);

        QMetaObject::connectSlotsByName(playwidget);
    } // setupUi

    void retranslateUi(QMainWindow *playwidget)
    {
        playwidget->setWindowTitle(QCoreApplication::translate("playwidget", "MainWindow", nullptr));
        actioneconomy_view->setText(QCoreApplication::translate("playwidget", "economy_view", nullptr));
        actionpopulation_view->setText(QCoreApplication::translate("playwidget", "population_view", nullptr));
    } // retranslateUi

};

namespace Ui {
    class playwidget: public Ui_playwidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PLAYWIDGET_H
