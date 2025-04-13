/********************************************************************************
** Form generated from reading UI file 'playerwidget.ui'
**
** Created by: Qt User Interface Compiler version 6.8.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PLAYERWIDGET_H
#define UI_PLAYERWIDGET_H

#include <QtCharts/QChartView>
#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QWidget>
#include <musicplayer.h>
#include "unislider.h"

QT_BEGIN_NAMESPACE

class Ui_playerwidget
{
public:
    QGraphicsView *graphicsView;
    QPushButton *nextTurnButton;
    QLabel *turnNumLabel;
    QGroupBox *groupBox;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QLabel *money;
    QLabel *label_2;
    QLabel *adm;
    QComboBox *comboBox;
    QPushButton *infoWidgetButton;
    QWidget *InfoWidget;
    QScrollArea *infoWidgetScrollArea;
    QWidget *scrollAreaWidgetContents_2;
    QHBoxLayout *horizontalLayout_2;
    QChartView *chart;
    QPushButton *chartButton1;
    QPushButton *chartButton2;
    QPushButton *chartButton3;
    QPushButton *chartButton4;
    unislider *populationSlider;
    unislider *economySlider;
    unislider *techSlider;
    QLabel *label1;
    QLabel *techLabel;
    QLabel *label_3;
    QLabel *hateWarLabel;
    QLabel *label_4;
    QLabel *populationpercentLabel;
    QLabel *label_5;
    QLabel *label_6;
    QLabel *label_7;
    QLabel *label_8;
    QLabel *economypercentLabel;
    QPushButton *techWidgetLinkButton;
    QGraphicsView *graphicsView_4;
    QWidget *armyWidget;
    QPushButton *addarmyButton;
    QPushButton *reducearmyButton;
    QPushButton *moveButton;
    QPushButton *backButton;
    unislider *armySlider;
    QPushButton *ESCButton;
    QWidget *countryInfo;
    QLabel *label_9;
    QLabel *countryName;
    QLabel *label_11;
    QLabel *dipRelation;
    QLabel *label_13;
    QLabel *dipState;
    QLabel *label_15;
    QLabel *regionNum;
    QLabel *label_17;
    QPushButton *warButton;
    QPushButton *improveButton;
    QPushButton *allyButton;
    QPushButton *insultButton;
    QPushButton *peaceButton;
    QPushButton *endAllyButton;
    QPushButton *countryInfoQuitButton;
    QGraphicsView *graphicsView_3;
    QLabel *label_14;
    QWidget *peaceWidget;
    QLabel *label_10;
    QLabel *warPointLabel;
    QPushButton *peaceWidgetQuitButton;
    QPushButton *requestButton;
    QGraphicsView *graphicsView_2;
    QWidget *checkBoxGroupWidget;
    QWidget *techWidget;
    QGraphicsView *tech_graphicsView;
    QLabel *label_12;
    QLabel *techLabel_2;
    QLabel *label_16;
    QLabel *unusedtechLabel;
    QLabel *label_19;
    QLabel *label_20;
    QLabel *label_21;
    QLabel *label_22;
    QLabel *label_23;
    QSpinBox *populationSpinBox;
    QSpinBox *economySpinBox;
    QSpinBox *admSpinBox;
    QSpinBox *armySpinBox;
    QSpinBox *techSpinBox;
    QPushButton *techWidgetQuitButton;
    QPushButton *quitButton;
    QScrollArea *regionInfo;
    QWidget *scrollAreaWidgetContents;
    QGridLayout *gridLayout;
    QLabel *cityNum;
    QLabel *populationLabel;
    QFrame *line_3;
    QLabel *factoryNumLabel;
    QLabel *label_18;
    QLabel *economyNumLabel;
    QPushButton *addSchoolButton;
    QFrame *line_2;
    QPushButton *addCattleButton;
    QFrame *line_6;
    QLabel *regionName;
    QLabel *schoolNumLabel;
    QLabel *cattleNum;
    QLabel *economyNum;
    QLabel *cityNumLabel;
    QLabel *regionNameLabel;
    QFrame *line;
    QFrame *line_4;
    QLabel *factoryNum;
    QPushButton *addCityButton;
    QLabel *cattleNumLabel;
    QPushButton *addFactoryButton;
    QLabel *populationNum;
    QFrame *line_5;
    QLabel *schoolNum;
    QLabel *label_24;
    QLabel *label_25;
    MusicPlayer *playmusicWidegt;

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
        nextTurnButton->setGeometry(QRect(750, 550, 51, 51));
        turnNumLabel = new QLabel(playerwidget);
        turnNumLabel->setObjectName("turnNumLabel");
        turnNumLabel->setGeometry(QRect(650, 0, 351, 20));
        groupBox = new QGroupBox(playerwidget);
        groupBox->setObjectName("groupBox");
        groupBox->setGeometry(QRect(0, 0, 491, 61));
        horizontalLayout = new QHBoxLayout(groupBox);
        horizontalLayout->setObjectName("horizontalLayout");
        label = new QLabel(groupBox);
        label->setObjectName("label");

        horizontalLayout->addWidget(label);

        money = new QLabel(groupBox);
        money->setObjectName("money");

        horizontalLayout->addWidget(money);

        label_2 = new QLabel(groupBox);
        label_2->setObjectName("label_2");

        horizontalLayout->addWidget(label_2);

        adm = new QLabel(groupBox);
        adm->setObjectName("adm");

        horizontalLayout->addWidget(adm);

        comboBox = new QComboBox(groupBox);
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->setObjectName("comboBox");

        horizontalLayout->addWidget(comboBox);

        infoWidgetButton = new QPushButton(groupBox);
        infoWidgetButton->setObjectName("infoWidgetButton");

        horizontalLayout->addWidget(infoWidgetButton);

        InfoWidget = new QWidget(playerwidget);
        InfoWidget->setObjectName("InfoWidget");
        InfoWidget->setGeometry(QRect(0, 60, 800, 400));
        InfoWidget->setMinimumSize(QSize(800, 400));
        InfoWidget->setMaximumSize(QSize(800, 400));
        InfoWidget->setFocusPolicy(Qt::FocusPolicy::TabFocus);
        InfoWidget->setContextMenuPolicy(Qt::ContextMenuPolicy::DefaultContextMenu);
        infoWidgetScrollArea = new QScrollArea(InfoWidget);
        infoWidgetScrollArea->setObjectName("infoWidgetScrollArea");
        infoWidgetScrollArea->setGeometry(QRect(0, 0, 801, 211));
        infoWidgetScrollArea->setWidgetResizable(true);
        scrollAreaWidgetContents_2 = new QWidget();
        scrollAreaWidgetContents_2->setObjectName("scrollAreaWidgetContents_2");
        scrollAreaWidgetContents_2->setGeometry(QRect(0, 0, 1522, 222));
        horizontalLayout_2 = new QHBoxLayout(scrollAreaWidgetContents_2);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        chart = new QChartView(scrollAreaWidgetContents_2);
        chart->setObjectName("chart");
        chart->setMinimumSize(QSize(1500, 200));
        chart->setMaximumSize(QSize(1500, 200));
        chartButton1 = new QPushButton(chart);
        chartButton1->setObjectName("chartButton1");
        chartButton1->setGeometry(QRect(10, 110, 31, 28));
        chartButton2 = new QPushButton(chart);
        chartButton2->setObjectName("chartButton2");
        chartButton2->setGeometry(QRect(10, 80, 31, 28));
        chartButton3 = new QPushButton(chart);
        chartButton3->setObjectName("chartButton3");
        chartButton3->setGeometry(QRect(10, 50, 31, 28));
        chartButton4 = new QPushButton(chart);
        chartButton4->setObjectName("chartButton4");
        chartButton4->setGeometry(QRect(10, 20, 31, 28));

        horizontalLayout_2->addWidget(chart);

        infoWidgetScrollArea->setWidget(scrollAreaWidgetContents_2);
        populationSlider = new unislider(InfoWidget);
        populationSlider->setObjectName("populationSlider");
        populationSlider->setGeometry(QRect(350, 220, 446, 60));
        economySlider = new unislider(InfoWidget);
        economySlider->setObjectName("economySlider");
        economySlider->setGeometry(QRect(350, 280, 447, 60));
        techSlider = new unislider(InfoWidget);
        techSlider->setObjectName("techSlider");
        techSlider->setGeometry(QRect(350, 337, 447, 60));
        label1 = new QLabel(InfoWidget);
        label1->setObjectName("label1");
        label1->setGeometry(QRect(10, 220, 81, 19));
        techLabel = new QLabel(InfoWidget);
        techLabel->setObjectName("techLabel");
        techLabel->setGeometry(QRect(130, 220, 69, 19));
        label_3 = new QLabel(InfoWidget);
        label_3->setObjectName("label_3");
        label_3->setGeometry(QRect(10, 250, 91, 19));
        hateWarLabel = new QLabel(InfoWidget);
        hateWarLabel->setObjectName("hateWarLabel");
        hateWarLabel->setGeometry(QRect(130, 250, 69, 19));
        label_4 = new QLabel(InfoWidget);
        label_4->setObjectName("label_4");
        label_4->setGeometry(QRect(10, 280, 69, 19));
        populationpercentLabel = new QLabel(InfoWidget);
        populationpercentLabel->setObjectName("populationpercentLabel");
        populationpercentLabel->setGeometry(QRect(130, 280, 69, 19));
        label_5 = new QLabel(InfoWidget);
        label_5->setObjectName("label_5");
        label_5->setGeometry(QRect(250, 240, 91, 20));
        label_6 = new QLabel(InfoWidget);
        label_6->setObjectName("label_6");
        label_6->setGeometry(QRect(260, 300, 69, 19));
        label_7 = new QLabel(InfoWidget);
        label_7->setObjectName("label_7");
        label_7->setGeometry(QRect(260, 350, 69, 19));
        label_8 = new QLabel(InfoWidget);
        label_8->setObjectName("label_8");
        label_8->setGeometry(QRect(10, 310, 69, 19));
        economypercentLabel = new QLabel(InfoWidget);
        economypercentLabel->setObjectName("economypercentLabel");
        economypercentLabel->setGeometry(QRect(130, 310, 69, 19));
        techWidgetLinkButton = new QPushButton(InfoWidget);
        techWidgetLinkButton->setObjectName("techWidgetLinkButton");
        techWidgetLinkButton->setGeometry(QRect(10, 327, 201, 71));
        graphicsView_4 = new QGraphicsView(InfoWidget);
        graphicsView_4->setObjectName("graphicsView_4");
        graphicsView_4->setGeometry(QRect(0, 0, 800, 401));
        graphicsView_4->raise();
        infoWidgetScrollArea->raise();
        populationSlider->raise();
        economySlider->raise();
        techSlider->raise();
        label1->raise();
        techLabel->raise();
        label_3->raise();
        hateWarLabel->raise();
        label_4->raise();
        populationpercentLabel->raise();
        label_5->raise();
        label_6->raise();
        label_7->raise();
        label_8->raise();
        economypercentLabel->raise();
        techWidgetLinkButton->raise();
        armyWidget = new QWidget(playerwidget);
        armyWidget->setObjectName("armyWidget");
        armyWidget->setGeometry(QRect(230, 570, 401, 31));
        addarmyButton = new QPushButton(armyWidget);
        addarmyButton->setObjectName("addarmyButton");
        addarmyButton->setGeometry(QRect(10, 0, 93, 28));
        reducearmyButton = new QPushButton(armyWidget);
        reducearmyButton->setObjectName("reducearmyButton");
        reducearmyButton->setGeometry(QRect(110, 0, 93, 28));
        moveButton = new QPushButton(armyWidget);
        moveButton->setObjectName("moveButton");
        moveButton->setGeometry(QRect(210, 0, 93, 28));
        backButton = new QPushButton(armyWidget);
        backButton->setObjectName("backButton");
        backButton->setGeometry(QRect(310, 0, 93, 28));
        armySlider = new unislider(playerwidget);
        armySlider->setObjectName("armySlider");
        armySlider->setGeometry(QRect(220, 540, 447, 61));
        ESCButton = new QPushButton(armySlider);
        ESCButton->setObjectName("ESCButton");
        ESCButton->setGeometry(QRect(373, 12, 35, 35));
        countryInfo = new QWidget(playerwidget);
        countryInfo->setObjectName("countryInfo");
        countryInfo->setGeometry(QRect(500, 60, 301, 471));
        label_9 = new QLabel(countryInfo);
        label_9->setObjectName("label_9");
        label_9->setGeometry(QRect(30, 70, 69, 19));
        countryName = new QLabel(countryInfo);
        countryName->setObjectName("countryName");
        countryName->setGeometry(QRect(180, 70, 69, 19));
        label_11 = new QLabel(countryInfo);
        label_11->setObjectName("label_11");
        label_11->setGeometry(QRect(30, 150, 69, 19));
        dipRelation = new QLabel(countryInfo);
        dipRelation->setObjectName("dipRelation");
        dipRelation->setGeometry(QRect(180, 150, 69, 19));
        label_13 = new QLabel(countryInfo);
        label_13->setObjectName("label_13");
        label_13->setGeometry(QRect(30, 190, 111, 19));
        dipState = new QLabel(countryInfo);
        dipState->setObjectName("dipState");
        dipState->setGeometry(QRect(180, 190, 69, 19));
        label_15 = new QLabel(countryInfo);
        label_15->setObjectName("label_15");
        label_15->setGeometry(QRect(30, 110, 69, 19));
        regionNum = new QLabel(countryInfo);
        regionNum->setObjectName("regionNum");
        regionNum->setGeometry(QRect(180, 110, 69, 19));
        label_17 = new QLabel(countryInfo);
        label_17->setObjectName("label_17");
        label_17->setGeometry(QRect(110, 240, 141, 19));
        warButton = new QPushButton(countryInfo);
        warButton->setObjectName("warButton");
        warButton->setGeometry(QRect(30, 290, 93, 28));
        improveButton = new QPushButton(countryInfo);
        improveButton->setObjectName("improveButton");
        improveButton->setGeometry(QRect(30, 330, 93, 28));
        allyButton = new QPushButton(countryInfo);
        allyButton->setObjectName("allyButton");
        allyButton->setGeometry(QRect(30, 370, 93, 28));
        insultButton = new QPushButton(countryInfo);
        insultButton->setObjectName("insultButton");
        insultButton->setGeometry(QRect(160, 330, 93, 28));
        peaceButton = new QPushButton(countryInfo);
        peaceButton->setObjectName("peaceButton");
        peaceButton->setGeometry(QRect(160, 290, 93, 28));
        endAllyButton = new QPushButton(countryInfo);
        endAllyButton->setObjectName("endAllyButton");
        endAllyButton->setGeometry(QRect(160, 370, 93, 28));
        countryInfoQuitButton = new QPushButton(countryInfo);
        countryInfoQuitButton->setObjectName("countryInfoQuitButton");
        countryInfoQuitButton->setGeometry(QRect(268, 45, 31, 30));
        graphicsView_3 = new QGraphicsView(countryInfo);
        graphicsView_3->setObjectName("graphicsView_3");
        graphicsView_3->setGeometry(QRect(0, 0, 301, 469));
        label_14 = new QLabel(countryInfo);
        label_14->setObjectName("label_14");
        label_14->setGeometry(QRect(120, 15, 69, 19));
        peaceWidget = new QWidget(countryInfo);
        peaceWidget->setObjectName("peaceWidget");
        peaceWidget->setGeometry(QRect(0, 0, 301, 469));
        label_10 = new QLabel(peaceWidget);
        label_10->setObjectName("label_10");
        label_10->setGeometry(QRect(90, 10, 69, 21));
        warPointLabel = new QLabel(peaceWidget);
        warPointLabel->setObjectName("warPointLabel");
        warPointLabel->setGeometry(QRect(150, 10, 69, 21));
        peaceWidgetQuitButton = new QPushButton(peaceWidget);
        peaceWidgetQuitButton->setObjectName("peaceWidgetQuitButton");
        peaceWidgetQuitButton->setGeometry(QRect(268, 45, 31, 28));
        requestButton = new QPushButton(peaceWidget);
        requestButton->setObjectName("requestButton");
        requestButton->setGeometry(QRect(190, 390, 93, 28));
        graphicsView_2 = new QGraphicsView(peaceWidget);
        graphicsView_2->setObjectName("graphicsView_2");
        graphicsView_2->setGeometry(QRect(0, 0, 301, 469));
        checkBoxGroupWidget = new QWidget(peaceWidget);
        checkBoxGroupWidget->setObjectName("checkBoxGroupWidget");
        checkBoxGroupWidget->setGeometry(QRect(40, 60, 221, 321));
        graphicsView_2->raise();
        label_10->raise();
        warPointLabel->raise();
        peaceWidgetQuitButton->raise();
        requestButton->raise();
        checkBoxGroupWidget->raise();
        graphicsView_3->raise();
        label_9->raise();
        countryName->raise();
        label_11->raise();
        dipRelation->raise();
        label_13->raise();
        dipState->raise();
        label_15->raise();
        regionNum->raise();
        label_17->raise();
        warButton->raise();
        improveButton->raise();
        allyButton->raise();
        insultButton->raise();
        peaceButton->raise();
        endAllyButton->raise();
        countryInfoQuitButton->raise();
        label_14->raise();
        peaceWidget->raise();
        techWidget = new QWidget(playerwidget);
        techWidget->setObjectName("techWidget");
        techWidget->setGeometry(QRect(0, 270, 232, 191));
        tech_graphicsView = new QGraphicsView(techWidget);
        tech_graphicsView->setObjectName("tech_graphicsView");
        tech_graphicsView->setGeometry(QRect(0, 0, 228, 187));
        label_12 = new QLabel(techWidget);
        label_12->setObjectName("label_12");
        label_12->setGeometry(QRect(20, 30, 69, 19));
        techLabel_2 = new QLabel(techWidget);
        techLabel_2->setObjectName("techLabel_2");
        techLabel_2->setGeometry(QRect(140, 30, 69, 19));
        label_16 = new QLabel(techWidget);
        label_16->setObjectName("label_16");
        label_16->setGeometry(QRect(20, 50, 69, 19));
        unusedtechLabel = new QLabel(techWidget);
        unusedtechLabel->setObjectName("unusedtechLabel");
        unusedtechLabel->setGeometry(QRect(140, 50, 69, 19));
        label_19 = new QLabel(techWidget);
        label_19->setObjectName("label_19");
        label_19->setGeometry(QRect(20, 80, 69, 19));
        label_20 = new QLabel(techWidget);
        label_20->setObjectName("label_20");
        label_20->setGeometry(QRect(20, 100, 69, 19));
        label_21 = new QLabel(techWidget);
        label_21->setObjectName("label_21");
        label_21->setGeometry(QRect(20, 120, 69, 19));
        label_22 = new QLabel(techWidget);
        label_22->setObjectName("label_22");
        label_22->setGeometry(QRect(20, 140, 69, 19));
        label_23 = new QLabel(techWidget);
        label_23->setObjectName("label_23");
        label_23->setGeometry(QRect(20, 160, 69, 19));
        populationSpinBox = new QSpinBox(techWidget);
        populationSpinBox->setObjectName("populationSpinBox");
        populationSpinBox->setGeometry(QRect(130, 80, 31, 20));
        economySpinBox = new QSpinBox(techWidget);
        economySpinBox->setObjectName("economySpinBox");
        economySpinBox->setGeometry(QRect(130, 100, 31, 21));
        admSpinBox = new QSpinBox(techWidget);
        admSpinBox->setObjectName("admSpinBox");
        admSpinBox->setGeometry(QRect(130, 120, 31, 21));
        armySpinBox = new QSpinBox(techWidget);
        armySpinBox->setObjectName("armySpinBox");
        armySpinBox->setGeometry(QRect(130, 140, 31, 21));
        techSpinBox = new QSpinBox(techWidget);
        techSpinBox->setObjectName("techSpinBox");
        techSpinBox->setGeometry(QRect(130, 160, 31, 21));
        techWidgetQuitButton = new QPushButton(techWidget);
        techWidgetQuitButton->setObjectName("techWidgetQuitButton");
        techWidgetQuitButton->setGeometry(QRect(200, 0, 31, 31));
        quitButton = new QPushButton(playerwidget);
        quitButton->setObjectName("quitButton");
        quitButton->setGeometry(QRect(690, 550, 51, 51));
        regionInfo = new QScrollArea(playerwidget);
        regionInfo->setObjectName("regionInfo");
        regionInfo->setGeometry(QRect(0, 420, 221, 181));
        regionInfo->setStyleSheet(QString::fromUtf8(""));
        regionInfo->setWidgetResizable(true);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName("scrollAreaWidgetContents");
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 309, 345));
        gridLayout = new QGridLayout(scrollAreaWidgetContents);
        gridLayout->setObjectName("gridLayout");
        cityNum = new QLabel(scrollAreaWidgetContents);
        cityNum->setObjectName("cityNum");

        gridLayout->addWidget(cityNum, 8, 1, 1, 1);

        populationLabel = new QLabel(scrollAreaWidgetContents);
        populationLabel->setObjectName("populationLabel");

        gridLayout->addWidget(populationLabel, 6, 0, 1, 1);

        line_3 = new QFrame(scrollAreaWidgetContents);
        line_3->setObjectName("line_3");
        line_3->setFrameShape(QFrame::Shape::HLine);
        line_3->setFrameShadow(QFrame::Shadow::Sunken);

        gridLayout->addWidget(line_3, 7, 0, 1, 2);

        factoryNumLabel = new QLabel(scrollAreaWidgetContents);
        factoryNumLabel->setObjectName("factoryNumLabel");

        gridLayout->addWidget(factoryNumLabel, 10, 0, 1, 1);

        label_18 = new QLabel(scrollAreaWidgetContents);
        label_18->setObjectName("label_18");

        gridLayout->addWidget(label_18, 0, 0, 1, 1);

        economyNumLabel = new QLabel(scrollAreaWidgetContents);
        economyNumLabel->setObjectName("economyNumLabel");

        gridLayout->addWidget(economyNumLabel, 4, 0, 1, 1);

        addSchoolButton = new QPushButton(scrollAreaWidgetContents);
        addSchoolButton->setObjectName("addSchoolButton");

        gridLayout->addWidget(addSchoolButton, 12, 2, 1, 1);

        line_2 = new QFrame(scrollAreaWidgetContents);
        line_2->setObjectName("line_2");
        line_2->setFrameShape(QFrame::Shape::HLine);
        line_2->setFrameShadow(QFrame::Shadow::Sunken);

        gridLayout->addWidget(line_2, 5, 0, 1, 2);

        addCattleButton = new QPushButton(scrollAreaWidgetContents);
        addCattleButton->setObjectName("addCattleButton");

        gridLayout->addWidget(addCattleButton, 14, 2, 1, 1);

        line_6 = new QFrame(scrollAreaWidgetContents);
        line_6->setObjectName("line_6");
        line_6->setFrameShape(QFrame::Shape::HLine);
        line_6->setFrameShadow(QFrame::Shadow::Sunken);

        gridLayout->addWidget(line_6, 13, 0, 1, 2);

        regionName = new QLabel(scrollAreaWidgetContents);
        regionName->setObjectName("regionName");

        gridLayout->addWidget(regionName, 2, 1, 1, 1);

        schoolNumLabel = new QLabel(scrollAreaWidgetContents);
        schoolNumLabel->setObjectName("schoolNumLabel");

        gridLayout->addWidget(schoolNumLabel, 12, 0, 1, 1);

        cattleNum = new QLabel(scrollAreaWidgetContents);
        cattleNum->setObjectName("cattleNum");

        gridLayout->addWidget(cattleNum, 14, 1, 1, 1);

        economyNum = new QLabel(scrollAreaWidgetContents);
        economyNum->setObjectName("economyNum");

        gridLayout->addWidget(economyNum, 4, 1, 1, 1);

        cityNumLabel = new QLabel(scrollAreaWidgetContents);
        cityNumLabel->setObjectName("cityNumLabel");

        gridLayout->addWidget(cityNumLabel, 8, 0, 1, 1);

        regionNameLabel = new QLabel(scrollAreaWidgetContents);
        regionNameLabel->setObjectName("regionNameLabel");

        gridLayout->addWidget(regionNameLabel, 2, 0, 1, 1);

        line = new QFrame(scrollAreaWidgetContents);
        line->setObjectName("line");
        line->setFrameShape(QFrame::Shape::HLine);
        line->setFrameShadow(QFrame::Shadow::Sunken);

        gridLayout->addWidget(line, 3, 0, 1, 2);

        line_4 = new QFrame(scrollAreaWidgetContents);
        line_4->setObjectName("line_4");
        line_4->setFrameShape(QFrame::Shape::HLine);
        line_4->setFrameShadow(QFrame::Shadow::Sunken);

        gridLayout->addWidget(line_4, 9, 0, 1, 2);

        factoryNum = new QLabel(scrollAreaWidgetContents);
        factoryNum->setObjectName("factoryNum");

        gridLayout->addWidget(factoryNum, 10, 1, 1, 1);

        addCityButton = new QPushButton(scrollAreaWidgetContents);
        addCityButton->setObjectName("addCityButton");

        gridLayout->addWidget(addCityButton, 8, 2, 1, 1);

        cattleNumLabel = new QLabel(scrollAreaWidgetContents);
        cattleNumLabel->setObjectName("cattleNumLabel");

        gridLayout->addWidget(cattleNumLabel, 14, 0, 1, 1);

        addFactoryButton = new QPushButton(scrollAreaWidgetContents);
        addFactoryButton->setObjectName("addFactoryButton");

        gridLayout->addWidget(addFactoryButton, 10, 2, 1, 1);

        populationNum = new QLabel(scrollAreaWidgetContents);
        populationNum->setObjectName("populationNum");

        gridLayout->addWidget(populationNum, 6, 1, 1, 1);

        line_5 = new QFrame(scrollAreaWidgetContents);
        line_5->setObjectName("line_5");
        line_5->setFrameShape(QFrame::Shape::HLine);
        line_5->setFrameShadow(QFrame::Shadow::Sunken);

        gridLayout->addWidget(line_5, 11, 0, 1, 2);

        schoolNum = new QLabel(scrollAreaWidgetContents);
        schoolNum->setObjectName("schoolNum");

        gridLayout->addWidget(schoolNum, 12, 1, 1, 1);

        label_24 = new QLabel(scrollAreaWidgetContents);
        label_24->setObjectName("label_24");

        gridLayout->addWidget(label_24, 1, 0, 1, 1);

        label_25 = new QLabel(scrollAreaWidgetContents);
        label_25->setObjectName("label_25");

        gridLayout->addWidget(label_25, 0, 1, 1, 1);

        regionInfo->setWidget(scrollAreaWidgetContents);
        playmusicWidegt = new MusicPlayer(playerwidget);
        playmusicWidegt->setObjectName("playmusicWidegt");
        playmusicWidegt->setGeometry(QRect(760, 20, 40, 40));
        graphicsView->raise();
        nextTurnButton->raise();
        turnNumLabel->raise();
        groupBox->raise();
        armyWidget->raise();
        armySlider->raise();
        countryInfo->raise();
        quitButton->raise();
        InfoWidget->raise();
        techWidget->raise();
        regionInfo->raise();
        playmusicWidegt->raise();

        retranslateUi(playerwidget);

        QMetaObject::connectSlotsByName(playerwidget);
    } // setupUi

    void retranslateUi(QWidget *playerwidget)
    {
        playerwidget->setWindowTitle(QCoreApplication::translate("playerwidget", "Form", nullptr));
        nextTurnButton->setText(QCoreApplication::translate("playerwidget", "\344\270\213\345\233\236\345\220\210", nullptr));
        turnNumLabel->setText(QCoreApplication::translate("playerwidget", "        \345\233\236\345\220\210\346\225\260\357\274\2321", nullptr));
        groupBox->setTitle(QString());
        label->setText(QCoreApplication::translate("playerwidget", "\350\264\242\346\224\277:", nullptr));
        money->setText(QString());
        label_2->setText(QCoreApplication::translate("playerwidget", "\350\241\214\346\224\277\345\212\233", nullptr));
        adm->setText(QString());
        comboBox->setItemText(0, QCoreApplication::translate("playerwidget", "\345\234\260\345\214\272\350\247\206\345\233\276", nullptr));
        comboBox->setItemText(1, QCoreApplication::translate("playerwidget", "\347\273\217\346\265\216\350\247\206\345\233\276", nullptr));
        comboBox->setItemText(2, QCoreApplication::translate("playerwidget", "\344\272\272\345\217\243\350\247\206\345\233\276", nullptr));

        infoWidgetButton->setText(QCoreApplication::translate("playerwidget", "\346\211\223\345\274\200/\345\205\263\351\227\255\344\277\241\346\201\257\347\225\214\351\235\242", nullptr));
        chartButton1->setText(QCoreApplication::translate("playerwidget", "\344\272\272\345\217\243", nullptr));
        chartButton2->setText(QCoreApplication::translate("playerwidget", "\347\273\217\346\265\216", nullptr));
        chartButton3->setText(QCoreApplication::translate("playerwidget", "\347\247\221\346\212\200", nullptr));
        chartButton4->setText(QCoreApplication::translate("playerwidget", "\347\273\274\345\220\210", nullptr));
        label1->setText(QCoreApplication::translate("playerwidget", "\347\247\221\347\240\224\351\200\237\345\272\246\357\274\232", nullptr));
        techLabel->setText(QCoreApplication::translate("playerwidget", "TextLabel", nullptr));
        label_3->setText(QCoreApplication::translate("playerwidget", "\345\216\214\346\210\230\345\272\246\357\274\232", nullptr));
        hateWarLabel->setText(QCoreApplication::translate("playerwidget", "TextLabel", nullptr));
        label_4->setText(QCoreApplication::translate("playerwidget", "\346\200\273\344\272\272\345\217\243\345\242\236\351\225\277\347\216\207\357\274\232", nullptr));
        populationpercentLabel->setText(QCoreApplication::translate("playerwidget", "TextLabel", nullptr));
        label_5->setText(QCoreApplication::translate("playerwidget", "\344\272\272\345\217\243\345\242\236\351\225\277\345\210\272\346\277\200", nullptr));
        label_6->setText(QCoreApplication::translate("playerwidget", "\347\273\217\346\265\216\346\212\225\350\265\204", nullptr));
        label_7->setText(QCoreApplication::translate("playerwidget", "\347\247\221\347\240\224\347\273\217\350\264\271", nullptr));
        label_8->setText(QCoreApplication::translate("playerwidget", "\346\200\273\347\273\217\346\265\216\345\242\236\351\225\277\347\216\207", nullptr));
        economypercentLabel->setText(QCoreApplication::translate("playerwidget", "TextLabel", nullptr));
        techWidgetLinkButton->setText(QCoreApplication::translate("playerwidget", "\347\247\221\346\212\200\347\202\271\345\210\206\351\205\215\347\225\214\351\235\242", nullptr));
        addarmyButton->setText(QCoreApplication::translate("playerwidget", "\345\276\201\345\205\265", nullptr));
        reducearmyButton->setText(QCoreApplication::translate("playerwidget", "\350\247\243\346\225\243\351\203\250\351\230\237", nullptr));
        moveButton->setText(QCoreApplication::translate("playerwidget", "\347\247\273\345\212\250/\350\277\233\346\224\273", nullptr));
        backButton->setText(QCoreApplication::translate("playerwidget", "\350\277\224\345\233\236", nullptr));
        ESCButton->setText(QCoreApplication::translate("playerwidget", "\303\227", nullptr));
        label_9->setText(QCoreApplication::translate("playerwidget", "\345\212\277\345\212\233\345\220\215\347\247\260", nullptr));
        countryName->setText(QCoreApplication::translate("playerwidget", "TextLabel", nullptr));
        label_11->setText(QCoreApplication::translate("playerwidget", "\344\270\216\346\210\221\346\226\271\345\205\263\347\263\273", nullptr));
        dipRelation->setText(QCoreApplication::translate("playerwidget", "TextLabel", nullptr));
        label_13->setText(QCoreApplication::translate("playerwidget", "\344\270\216\346\210\221\346\226\271\345\244\226\344\272\244\347\212\266\346\200\201", nullptr));
        dipState->setText(QCoreApplication::translate("playerwidget", "TextLabel", nullptr));
        label_15->setText(QCoreApplication::translate("playerwidget", "\345\234\260\345\214\272\346\225\260\351\207\217", nullptr));
        regionNum->setText(QCoreApplication::translate("playerwidget", "TextLabel", nullptr));
        label_17->setText(QCoreApplication::translate("playerwidget", "\345\244\226\344\272\244\350\241\214\345\212\250", nullptr));
        warButton->setText(QCoreApplication::translate("playerwidget", "\345\256\243\346\210\230", nullptr));
        improveButton->setText(QCoreApplication::translate("playerwidget", "\346\224\271\345\226\204\345\205\263\347\263\273", nullptr));
        allyButton->setText(QCoreApplication::translate("playerwidget", "\346\217\220\345\207\272\345\220\214\347\233\237", nullptr));
        insultButton->setText(QCoreApplication::translate("playerwidget", "\345\244\226\344\272\244\344\276\256\350\276\261", nullptr));
        peaceButton->setText(QCoreApplication::translate("playerwidget", "\350\256\256\345\222\214", nullptr));
        endAllyButton->setText(QCoreApplication::translate("playerwidget", "\346\226\255\347\273\235\345\220\214\347\233\237", nullptr));
        countryInfoQuitButton->setText(QString());
        label_14->setText(QCoreApplication::translate("playerwidget", "\345\244\226\344\272\244\347\225\214\351\235\242", nullptr));
        label_10->setText(QCoreApplication::translate("playerwidget", "\346\210\230\344\272\211\345\210\206\346\225\260:", nullptr));
        warPointLabel->setText(QCoreApplication::translate("playerwidget", "TextLabel", nullptr));
        peaceWidgetQuitButton->setText(QString());
        requestButton->setText(QCoreApplication::translate("playerwidget", "\346\217\220\344\272\244\345\222\214\350\260\210\346\235\241\344\273\266", nullptr));
        label_12->setText(QCoreApplication::translate("playerwidget", "\346\200\273\347\247\221\346\212\200\347\202\271\346\225\260\357\274\232", nullptr));
        techLabel_2->setText(QCoreApplication::translate("playerwidget", "TextLabel", nullptr));
        label_16->setText(QCoreApplication::translate("playerwidget", "\346\234\252\344\275\277\347\224\250\347\247\221\346\212\200\347\202\271\346\225\260\357\274\232", nullptr));
        unusedtechLabel->setText(QCoreApplication::translate("playerwidget", "TextLabel", nullptr));
        label_19->setText(QCoreApplication::translate("playerwidget", "\344\272\272\345\217\243\357\274\232", nullptr));
        label_20->setText(QCoreApplication::translate("playerwidget", "\347\273\217\346\265\216\357\274\232", nullptr));
        label_21->setText(QCoreApplication::translate("playerwidget", "\350\241\214\346\224\277\357\274\232", nullptr));
        label_22->setText(QCoreApplication::translate("playerwidget", "\345\206\233\344\272\213\357\274\232", nullptr));
        label_23->setText(QCoreApplication::translate("playerwidget", "\347\247\221\346\212\200\347\240\224\347\251\266\357\274\232", nullptr));
        techWidgetQuitButton->setText(QString());
        quitButton->setText(QCoreApplication::translate("playerwidget", "\351\200\200\345\207\272", nullptr));
        cityNum->setText(QCoreApplication::translate("playerwidget", "TextLabel", nullptr));
        populationLabel->setText(QCoreApplication::translate("playerwidget", "\344\272\272\345\217\243\346\200\273\351\207\217", nullptr));
        factoryNumLabel->setText(QCoreApplication::translate("playerwidget", "\345\267\245\345\216\202\346\225\260", nullptr));
        label_18->setText(QString());
        economyNumLabel->setText(QCoreApplication::translate("playerwidget", "\347\273\217\346\265\216\346\200\273\351\207\217", nullptr));
        addSchoolButton->setText(QCoreApplication::translate("playerwidget", "PushButton", nullptr));
        addCattleButton->setText(QCoreApplication::translate("playerwidget", "PushButton", nullptr));
        regionName->setText(QCoreApplication::translate("playerwidget", "TextLabel", nullptr));
        schoolNumLabel->setText(QCoreApplication::translate("playerwidget", "\345\255\246\346\240\241\346\225\260", nullptr));
        cattleNum->setText(QCoreApplication::translate("playerwidget", "TextLabel", nullptr));
        economyNum->setText(QCoreApplication::translate("playerwidget", "TextLabel", nullptr));
        cityNumLabel->setText(QCoreApplication::translate("playerwidget", "\345\237\216\345\270\202\345\273\272\350\256\276\351\235\242\347\247\257", nullptr));
        regionNameLabel->setText(QCoreApplication::translate("playerwidget", "\345\234\260\345\220\215", nullptr));
        factoryNum->setText(QCoreApplication::translate("playerwidget", "TextLabel", nullptr));
        addCityButton->setText(QCoreApplication::translate("playerwidget", "PushButton", nullptr));
        cattleNumLabel->setText(QCoreApplication::translate("playerwidget", "\351\230\262\345\276\241\345\267\245\344\272\213\346\225\260", nullptr));
        addFactoryButton->setText(QCoreApplication::translate("playerwidget", "PushButton", nullptr));
        populationNum->setText(QCoreApplication::translate("playerwidget", "TextLabel", nullptr));
        schoolNum->setText(QCoreApplication::translate("playerwidget", "TextLabel", nullptr));
        label_24->setText(QString());
        label_25->setText(QCoreApplication::translate("playerwidget", "\345\234\260\345\214\272\344\277\241\346\201\257\347\225\214\351\235\242", nullptr));
    } // retranslateUi

};

namespace Ui {
    class playerwidget: public Ui_playerwidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PLAYERWIDGET_H
