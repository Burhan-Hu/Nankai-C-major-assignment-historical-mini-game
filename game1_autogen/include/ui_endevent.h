/********************************************************************************
** Form generated from reading UI file 'endevent.ui'
**
** Created by: Qt User Interface Compiler version 6.8.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ENDEVENT_H
#define UI_ENDEVENT_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_endEvent
{
public:
    QPushButton *pushButton;
    QLabel *label;

    void setupUi(QWidget *endEvent)
    {
        if (endEvent->objectName().isEmpty())
            endEvent->setObjectName("endEvent");
        endEvent->resize(700, 453);
        pushButton = new QPushButton(endEvent);
        pushButton->setObjectName("pushButton");
        pushButton->setGeometry(QRect(290, 410, 93, 28));
        label = new QLabel(endEvent);
        label->setObjectName("label");
        label->setGeometry(QRect(-2, 8, 700, 453));
        label->raise();
        pushButton->raise();

        retranslateUi(endEvent);

        QMetaObject::connectSlotsByName(endEvent);
    } // setupUi

    void retranslateUi(QWidget *endEvent)
    {
        endEvent->setWindowTitle(QCoreApplication::translate("endEvent", "Form", nullptr));
        pushButton->setText(QCoreApplication::translate("endEvent", "\347\273\223\346\235\237\346\270\270\346\210\217", nullptr));
        label->setText(QCoreApplication::translate("endEvent", "TextLabel", nullptr));
    } // retranslateUi

};

namespace Ui {
    class endEvent: public Ui_endEvent {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ENDEVENT_H
