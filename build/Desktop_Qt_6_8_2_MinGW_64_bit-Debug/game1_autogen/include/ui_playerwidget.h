/********************************************************************************
** Form generated from reading UI file 'playerwidget.ui'
**
** Created by: Qt User Interface Compiler version 6.8.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PLAYERWIDGET_H
#define UI_PLAYERWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_playerwidget
{
public:
    QGraphicsView *graphicsView;
    QPushButton *nextTurnButton;

    void setupUi(QWidget *playerwidget)
    {
        if (playerwidget->objectName().isEmpty())
            playerwidget->setObjectName("playerwidget");
        playerwidget->resize(800, 600);
        playerwidget->setMinimumSize(QSize(800, 600));
        playerwidget->setMaximumSize(QSize(800, 600));
        graphicsView = new QGraphicsView(playerwidget);
        graphicsView->setObjectName("graphicsView");
        graphicsView->setGeometry(QRect(0, 0, 801, 601));
        nextTurnButton = new QPushButton(playerwidget);
        nextTurnButton->setObjectName("nextTurnButton");
        nextTurnButton->setGeometry(QRect(700, 570, 93, 28));

        retranslateUi(playerwidget);

        QMetaObject::connectSlotsByName(playerwidget);
    } // setupUi

    void retranslateUi(QWidget *playerwidget)
    {
        playerwidget->setWindowTitle(QCoreApplication::translate("playerwidget", "Form", nullptr));
        nextTurnButton->setText(QCoreApplication::translate("playerwidget", "\344\270\213\344\270\252\345\233\236\345\220\210", nullptr));
    } // retranslateUi

};

namespace Ui {
    class playerwidget: public Ui_playerwidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PLAYERWIDGET_H
