/********************************************************************************
** Form generated from reading UI file 'unislider.ui'
**
** Created by: Qt User Interface Compiler version 6.8.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_UNISLIDER_H
#define UI_UNISLIDER_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSlider>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_unislider
{
public:
    QSlider *slider;
    QPushButton *OKButton;
    QSpinBox *spinBox;
    QGraphicsView *unislider_bg;

    void setupUi(QWidget *unislider)
    {
        if (unislider->objectName().isEmpty())
            unislider->setObjectName("unislider");
        unislider->resize(446, 60);
        slider = new QSlider(unislider);
        slider->setObjectName("slider");
        slider->setGeometry(QRect(140, 19, 191, 22));
        slider->setOrientation(Qt::Orientation::Horizontal);
        OKButton = new QPushButton(unislider);
        OKButton->setObjectName("OKButton");
        OKButton->setGeometry(QRect(336, 12, 35, 35));
        spinBox = new QSpinBox(unislider);
        spinBox->setObjectName("spinBox");
        spinBox->setGeometry(QRect(47, 17, 40, 25));
        unislider_bg = new QGraphicsView(unislider);
        unislider_bg->setObjectName("unislider_bg");
        unislider_bg->setGeometry(QRect(0, 0, 446, 60));
        unislider_bg->raise();
        slider->raise();
        OKButton->raise();
        spinBox->raise();

        retranslateUi(unislider);

        QMetaObject::connectSlotsByName(unislider);
    } // setupUi

    void retranslateUi(QWidget *unislider)
    {
        unislider->setWindowTitle(QCoreApplication::translate("unislider", "Form", nullptr));
        OKButton->setText(QCoreApplication::translate("unislider", "OK", nullptr));
    } // retranslateUi

};

namespace Ui {
    class unislider: public Ui_unislider {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_UNISLIDER_H
