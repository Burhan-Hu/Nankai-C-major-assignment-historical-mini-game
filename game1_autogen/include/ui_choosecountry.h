/********************************************************************************
** Form generated from reading UI file 'choosecountry.ui'
**
** Created by: Qt User Interface Compiler version 6.8.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CHOOSECOUNTRY_H
#define UI_CHOOSECOUNTRY_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <musicplayer.h>

QT_BEGIN_NAMESPACE

class Ui_chooseCountry
{
public:
    QGraphicsView *graphicsView;
    QScrollArea *scrollArea;
    QWidget *scrollAreaWidgetContents;
    QVBoxLayout *verticalLayout;
    QPushButton *chooseHei;
    QPushButton *chooseJi;
    QPushButton *chooseLiao;
    QPushButton *chooseMeng;
    QPushButton *chooseHeBei;
    QPushButton *chooseJing;
    QPushButton *chooseJin;
    QPushButton *chooseLu;
    QPushButton *chooseShanXi;
    QPushButton *chooseYu;
    QPushButton *chooseShan;
    QPushButton *chooseLong;
    QPushButton *chooseNing;
    QPushButton *chooseXin;
    QPushButton *chooseQing;
    QPushButton *chooseZang;
    QPushButton *chooseShu;
    QPushButton *chooseChongQing;
    QPushButton *chooseE;
    QPushButton *chooseWan;
    QPushButton *chooseSu;
    QPushButton *chooseHu;
    QPushButton *chooseZhe;
    QPushButton *chooseGan;
    QPushButton *chooseXiang;
    QPushButton *chooseQian;
    QPushButton *chooseMin;
    QPushButton *chooseYue;
    QPushButton *chooseGui;
    QPushButton *chooseYun;
    QPushButton *chooseGang;
    QPushButton *chooseAo;
    QPushButton *chooseQiong;
    QPushButton *chooseTai;
    QPushButton *controlscroll;
    MusicPlayer *playmusicWidegt;

    void setupUi(QWidget *chooseCountry)
    {
        if (chooseCountry->objectName().isEmpty())
            chooseCountry->setObjectName("chooseCountry");
        chooseCountry->resize(800, 600);
        chooseCountry->setMinimumSize(QSize(800, 600));
        chooseCountry->setMaximumSize(QSize(800, 600));
        graphicsView = new QGraphicsView(chooseCountry);
        graphicsView->setObjectName("graphicsView");
        graphicsView->setGeometry(QRect(0, 0, 801, 601));
        scrollArea = new QScrollArea(chooseCountry);
        scrollArea->setObjectName("scrollArea");
        scrollArea->setGeometry(QRect(610, 10, 191, 551));
        scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarPolicy::ScrollBarAlwaysOn);
        scrollArea->setWidgetResizable(true);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName("scrollAreaWidgetContents");
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 172, 1205));
        verticalLayout = new QVBoxLayout(scrollAreaWidgetContents);
        verticalLayout->setObjectName("verticalLayout");
        chooseHei = new QPushButton(scrollAreaWidgetContents);
        chooseHei->setObjectName("chooseHei");

        verticalLayout->addWidget(chooseHei);

        chooseJi = new QPushButton(scrollAreaWidgetContents);
        chooseJi->setObjectName("chooseJi");

        verticalLayout->addWidget(chooseJi);

        chooseLiao = new QPushButton(scrollAreaWidgetContents);
        chooseLiao->setObjectName("chooseLiao");

        verticalLayout->addWidget(chooseLiao);

        chooseMeng = new QPushButton(scrollAreaWidgetContents);
        chooseMeng->setObjectName("chooseMeng");

        verticalLayout->addWidget(chooseMeng);

        chooseHeBei = new QPushButton(scrollAreaWidgetContents);
        chooseHeBei->setObjectName("chooseHeBei");

        verticalLayout->addWidget(chooseHeBei);

        chooseJing = new QPushButton(scrollAreaWidgetContents);
        chooseJing->setObjectName("chooseJing");

        verticalLayout->addWidget(chooseJing);

        chooseJin = new QPushButton(scrollAreaWidgetContents);
        chooseJin->setObjectName("chooseJin");

        verticalLayout->addWidget(chooseJin);

        chooseLu = new QPushButton(scrollAreaWidgetContents);
        chooseLu->setObjectName("chooseLu");

        verticalLayout->addWidget(chooseLu);

        chooseShanXi = new QPushButton(scrollAreaWidgetContents);
        chooseShanXi->setObjectName("chooseShanXi");

        verticalLayout->addWidget(chooseShanXi);

        chooseYu = new QPushButton(scrollAreaWidgetContents);
        chooseYu->setObjectName("chooseYu");

        verticalLayout->addWidget(chooseYu);

        chooseShan = new QPushButton(scrollAreaWidgetContents);
        chooseShan->setObjectName("chooseShan");

        verticalLayout->addWidget(chooseShan);

        chooseLong = new QPushButton(scrollAreaWidgetContents);
        chooseLong->setObjectName("chooseLong");

        verticalLayout->addWidget(chooseLong);

        chooseNing = new QPushButton(scrollAreaWidgetContents);
        chooseNing->setObjectName("chooseNing");

        verticalLayout->addWidget(chooseNing);

        chooseXin = new QPushButton(scrollAreaWidgetContents);
        chooseXin->setObjectName("chooseXin");

        verticalLayout->addWidget(chooseXin);

        chooseQing = new QPushButton(scrollAreaWidgetContents);
        chooseQing->setObjectName("chooseQing");

        verticalLayout->addWidget(chooseQing);

        chooseZang = new QPushButton(scrollAreaWidgetContents);
        chooseZang->setObjectName("chooseZang");

        verticalLayout->addWidget(chooseZang);

        chooseShu = new QPushButton(scrollAreaWidgetContents);
        chooseShu->setObjectName("chooseShu");

        verticalLayout->addWidget(chooseShu);

        chooseChongQing = new QPushButton(scrollAreaWidgetContents);
        chooseChongQing->setObjectName("chooseChongQing");

        verticalLayout->addWidget(chooseChongQing);

        chooseE = new QPushButton(scrollAreaWidgetContents);
        chooseE->setObjectName("chooseE");

        verticalLayout->addWidget(chooseE);

        chooseWan = new QPushButton(scrollAreaWidgetContents);
        chooseWan->setObjectName("chooseWan");

        verticalLayout->addWidget(chooseWan);

        chooseSu = new QPushButton(scrollAreaWidgetContents);
        chooseSu->setObjectName("chooseSu");

        verticalLayout->addWidget(chooseSu);

        chooseHu = new QPushButton(scrollAreaWidgetContents);
        chooseHu->setObjectName("chooseHu");

        verticalLayout->addWidget(chooseHu);

        chooseZhe = new QPushButton(scrollAreaWidgetContents);
        chooseZhe->setObjectName("chooseZhe");

        verticalLayout->addWidget(chooseZhe);

        chooseGan = new QPushButton(scrollAreaWidgetContents);
        chooseGan->setObjectName("chooseGan");

        verticalLayout->addWidget(chooseGan);

        chooseXiang = new QPushButton(scrollAreaWidgetContents);
        chooseXiang->setObjectName("chooseXiang");

        verticalLayout->addWidget(chooseXiang);

        chooseQian = new QPushButton(scrollAreaWidgetContents);
        chooseQian->setObjectName("chooseQian");

        verticalLayout->addWidget(chooseQian);

        chooseMin = new QPushButton(scrollAreaWidgetContents);
        chooseMin->setObjectName("chooseMin");

        verticalLayout->addWidget(chooseMin);

        chooseYue = new QPushButton(scrollAreaWidgetContents);
        chooseYue->setObjectName("chooseYue");

        verticalLayout->addWidget(chooseYue);

        chooseGui = new QPushButton(scrollAreaWidgetContents);
        chooseGui->setObjectName("chooseGui");

        verticalLayout->addWidget(chooseGui);

        chooseYun = new QPushButton(scrollAreaWidgetContents);
        chooseYun->setObjectName("chooseYun");

        verticalLayout->addWidget(chooseYun);

        chooseGang = new QPushButton(scrollAreaWidgetContents);
        chooseGang->setObjectName("chooseGang");

        verticalLayout->addWidget(chooseGang);

        chooseAo = new QPushButton(scrollAreaWidgetContents);
        chooseAo->setObjectName("chooseAo");

        verticalLayout->addWidget(chooseAo);

        chooseQiong = new QPushButton(scrollAreaWidgetContents);
        chooseQiong->setObjectName("chooseQiong");

        verticalLayout->addWidget(chooseQiong);

        chooseTai = new QPushButton(scrollAreaWidgetContents);
        chooseTai->setObjectName("chooseTai");

        verticalLayout->addWidget(chooseTai);

        scrollArea->setWidget(scrollAreaWidgetContents);
        controlscroll = new QPushButton(chooseCountry);
        controlscroll->setObjectName("controlscroll");
        controlscroll->setGeometry(QRect(610, 560, 181, 31));
        playmusicWidegt = new MusicPlayer(chooseCountry);
        playmusicWidegt->setObjectName("playmusicWidegt");
        playmusicWidegt->setGeometry(QRect(760, 0, 40, 40));
        graphicsView->raise();
        controlscroll->raise();
        playmusicWidegt->raise();
        scrollArea->raise();

        retranslateUi(chooseCountry);

        QMetaObject::connectSlotsByName(chooseCountry);
    } // setupUi

    void retranslateUi(QWidget *chooseCountry)
    {
        chooseCountry->setWindowTitle(QCoreApplication::translate("chooseCountry", "Form", nullptr));
        chooseHei->setText(QCoreApplication::translate("chooseCountry", "\351\273\221\351\276\231\346\261\237", nullptr));
        chooseJi->setText(QCoreApplication::translate("chooseCountry", "\345\220\211\346\236\227", nullptr));
        chooseLiao->setText(QCoreApplication::translate("chooseCountry", "\350\276\275\345\256\201", nullptr));
        chooseMeng->setText(QCoreApplication::translate("chooseCountry", "\345\206\205\350\222\231\345\217\244", nullptr));
        chooseHeBei->setText(QCoreApplication::translate("chooseCountry", "\346\262\263\345\214\227", nullptr));
        chooseJing->setText(QCoreApplication::translate("chooseCountry", "\345\214\227\344\272\254", nullptr));
        chooseJin->setText(QCoreApplication::translate("chooseCountry", "\345\244\251\346\264\245", nullptr));
        chooseLu->setText(QCoreApplication::translate("chooseCountry", "\345\261\261\344\270\234", nullptr));
        chooseShanXi->setText(QCoreApplication::translate("chooseCountry", "\345\261\261\350\245\277", nullptr));
        chooseYu->setText(QCoreApplication::translate("chooseCountry", "\346\262\263\345\215\227", nullptr));
        chooseShan->setText(QCoreApplication::translate("chooseCountry", "\351\231\225\350\245\277", nullptr));
        chooseLong->setText(QCoreApplication::translate("chooseCountry", "\347\224\230\350\202\203", nullptr));
        chooseNing->setText(QCoreApplication::translate("chooseCountry", "\345\256\201\345\244\217", nullptr));
        chooseXin->setText(QCoreApplication::translate("chooseCountry", "\346\226\260\347\226\206", nullptr));
        chooseQing->setText(QCoreApplication::translate("chooseCountry", "\351\235\222\346\265\267", nullptr));
        chooseZang->setText(QCoreApplication::translate("chooseCountry", "\350\245\277\350\227\217", nullptr));
        chooseShu->setText(QCoreApplication::translate("chooseCountry", "\345\233\233\345\267\235", nullptr));
        chooseChongQing->setText(QCoreApplication::translate("chooseCountry", "\351\207\215\345\272\206", nullptr));
        chooseE->setText(QCoreApplication::translate("chooseCountry", "\346\271\226\345\214\227", nullptr));
        chooseWan->setText(QCoreApplication::translate("chooseCountry", "\345\256\211\345\276\275", nullptr));
        chooseSu->setText(QCoreApplication::translate("chooseCountry", "\346\261\237\350\213\217", nullptr));
        chooseHu->setText(QCoreApplication::translate("chooseCountry", "\344\270\212\346\265\267", nullptr));
        chooseZhe->setText(QCoreApplication::translate("chooseCountry", "\346\265\231\346\261\237", nullptr));
        chooseGan->setText(QCoreApplication::translate("chooseCountry", "\346\261\237\350\245\277", nullptr));
        chooseXiang->setText(QCoreApplication::translate("chooseCountry", "\346\271\226\345\215\227", nullptr));
        chooseQian->setText(QCoreApplication::translate("chooseCountry", "\350\264\265\345\267\236", nullptr));
        chooseMin->setText(QCoreApplication::translate("chooseCountry", "\347\246\217\345\273\272", nullptr));
        chooseYue->setText(QCoreApplication::translate("chooseCountry", "\345\271\277\344\270\234", nullptr));
        chooseGui->setText(QCoreApplication::translate("chooseCountry", "\345\271\277\350\245\277", nullptr));
        chooseYun->setText(QCoreApplication::translate("chooseCountry", "\344\272\221\345\215\227", nullptr));
        chooseGang->setText(QCoreApplication::translate("chooseCountry", "\351\246\231\346\270\257", nullptr));
        chooseAo->setText(QCoreApplication::translate("chooseCountry", "\346\276\263\351\227\250", nullptr));
        chooseQiong->setText(QCoreApplication::translate("chooseCountry", "\346\265\267\345\215\227", nullptr));
        chooseTai->setText(QCoreApplication::translate("chooseCountry", "\345\217\260\346\271\276", nullptr));
        controlscroll->setText(QCoreApplication::translate("chooseCountry", "\345\205\263\351\227\255/\345\274\200\345\220\257 \346\214\211\351\222\256\351\200\211\346\213\251\346\240\217", nullptr));
    } // retranslateUi

};

namespace Ui {
    class chooseCountry: public Ui_chooseCountry {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CHOOSECOUNTRY_H
