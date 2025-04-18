#include "playerwidget.h"
#include "ui_playerwidget.h"
#include "global.h"
#include <QPixmap>
#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QPolygonF>
#include <QMouseEvent>
#include<QDebug>
#include <QGraphicsView>
#include<QGraphicsOpacityEffect>
#include<QWheelEvent>
#include"region.h"
#include<unislider.h>
#include<QSlider.h>
#include<QCheckBox.h>
#include<QMessageBox.h>
#include <QtMultimedia/QMediaPlayer>
#include<musicplayer.h>
#include <QAudioOutput>
#include<endevent.h>
playerwidget::playerwidget(QWidget *parent,QGraphicsScene *scene,Country *playcountry)
    : QWidget(parent),scene(scene),playcountry(playcountry),
     ui(new Ui::playerwidget)
{
    ui->setupUi(this);
    this->setWindowTitle("游玩界面");
    // 设置 playerwidget 为独立窗口
    this->setWindowFlags(Qt::Window);

    ui->graphicsView->setScene(scene);

    // 禁用滚动条
    ui->graphicsView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->graphicsView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    // 设置变换锚点为鼠标指针位置
    ui->graphicsView->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    // 设置 viewport 的滚动策略
    ui->graphicsView->viewport()->setAutoFillBackground(true);
    ui->graphicsView->viewport()->setAttribute(Qt::WA_TransparentForMouseEvents, false);
    ui->graphicsView->viewport()->setFocusPolicy(Qt::StrongFocus);
    ui->graphicsView->installEventFilter(this);//安装事件过滤器

    ui->groupBox->setTitle(playcountry->getName()+"基本情况：");
    ui->money->setText(QString::number(playcountry->money)+"+"+QString::number(playcountry->allincome));
    ui->adm->setText(QString::number(playcountry->adm)+"+"+QString::number(playcountry->add_adm));


    connect(ui->comboBox, &QComboBox::currentIndexChanged, this,&playerwidget::comboIndexChanged);

    ui->peaceWidget->hide();
    ui->InfoWidget->hide();
    ui->armyWidget->hide();
    ui->armySlider->hide();
    ui->countryInfo->setStyleSheet("QWidget { color: white; }");
    ui->peaceWidget->setStyleSheet("QWidget { color: white; }");
    ui->techWidget->setStyleSheet("QWidget { color: white; }");
    ui->InfoWidget->setStyleSheet("QLabel { color: white; }");
    connect(ui->infoWidgetButton,&QPushButton::clicked,this,[=](){
        if(ui->InfoWidget->isHidden())ui->InfoWidget->show();
        else {ui->InfoWidget->hide();  ui->techWidget->hide();}
        QMediaPlayer *player = new QMediaPlayer(this);
        QAudioOutput *audioOutput = new QAudioOutput(this);
        player->setAudioOutput(audioOutput);
        audioOutput->setVolume(1.0);
        player->setSource(QUrl("qrc:/musicBase/click_close.wav"));
        player->play();
    });
    connect(ui->quitButton,&QPushButton::clicked,this,[=](){QApplication::exit(0);});

    ui->populationpercentLabel->setText(QString::number(playcountry->populationPercent()));
    ui->economypercentLabel->setText(QString::number(playcountry->economyPercent()));
    ui->techLabel->setText(QString::number(playcountry->techPercent()));
    ui->hateWarLabel->setText(QString::number(playcountry->hateWar_level));

    ui->populationSlider->setMaxNum(playcountry->allpopulation()/10000);
    ui->economySlider->setMaxNum(playcountry->alleconomy()/20);
    ui->techSlider->setMaxNum(playcountry->techPercent()*playcountry->alleconomy());

    //集中设置背景ui与Icon
    QGraphicsScene *widgetScene1 = new QGraphicsScene();
    QPixmap widgetpip_1(":IconBase/countryWidget_bg.png");
    QGraphicsPixmapItem *item1 = new QGraphicsPixmapItem(widgetpip_1);
    widgetScene1->addItem(item1);
    ui->graphicsView_3->setScene(widgetScene1);
    ui->graphicsView_2->setScene(widgetScene1);

    QGraphicsScene *widgetScene2 = new QGraphicsScene();
    QPixmap widgetpip_2(":IconBase/techWidget_bg.png");
    QGraphicsPixmapItem *item2 = new QGraphicsPixmapItem(widgetpip_2);
    widgetScene2->addItem(item2);
    ui->tech_graphicsView->setScene(widgetScene2);

    QGraphicsScene *widgetScene3 = new QGraphicsScene();
    QPixmap widgetpip_3(":IconBase/InfoWidget_bg.png");
    QGraphicsPixmapItem *item3 = new QGraphicsPixmapItem(widgetpip_3);
    widgetScene3->addItem(item3);
    ui->graphicsView_4->setScene(widgetScene3);

    ui->regionInfo->setStyleSheet(
        "QScrollBar { background: gray; }"
        "QWidget#scrollAreaWidgetContents { "
        "  background-image: url(:/IconBase/regionInfo_bg.png); "
        "  background-repeat: no-repeat;"
        "  background-attachment: fixed;"
        " }"
        );
    ui->scrollAreaWidgetContents->setStyleSheet(
        "color: white;"
        );
    ui->infoWidgetScrollArea->setStyleSheet(
        "QScrollBar { background: gray; }"
        "QWidget#scrollAreaWidgetContents_2 { background-color: black; }"
        );

    ui->techWidgetLinkButton->setStyleSheet(
        "QPushButton {"
        "  border: none;"
        "  font-weight: bold;"
        "  background-image: url(:IconBase/tech_commandLinkButton.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"
        "  background-position: center center;"
        "  background-attachment: fixed;"
        "}"
        "QPushButton:hover { color: red; }"
        "QPushButton:pressed { background-color: lightgray; }"
        );

    ui->techWidgetQuitButton->setStyleSheet(
     "QPushButton {"
    "  border: none;"
    "  background-image: url(:IconBase/quitbutton.png);"
    "  color: white;"
    "  background-repeat: no-repeat;"
    "  background-position: center center;"
    "  background-attachment: fixed;"
    "}"
    );
    ui->countryInfoQuitButton->setStyleSheet(
     "QPushButton {"
    "  border: none;"
    "  background-image: url(:IconBase/quitbutton.png);"
    "  color: white;"
    "  background-repeat: no-repeat;"
    "  background-position: center center;"
    "  background-attachment: fixed;"
    "}"
    );
    ui->peaceWidgetQuitButton->setStyleSheet(
     "QPushButton {"
     "  border: none;"
     "  background-image: url(:IconBase/quitbutton.png);"
     "  color: white;"
     "  background-repeat: no-repeat;"
     "  background-position: center center;"
     "  background-attachment: fixed;"
     "}"
     );
    ui->nextTurnButton->setStyleSheet(
     "QPushButton {"
     "  border: none;"
     "  background-image: url(:IconBase/nextTurn_button.png);"
     "  color: white;"
     "  background-repeat: no-repeat;"
     "  background-position: center center;"
     "  background-attachment: fixed;"
     "}"
      "QPushButton:hover {"
        "    color: red;"
      "}"

    );
    ui->quitButton->setStyleSheet(
      "QPushButton {"
      "  border: none;"
      "  background-image: url(:IconBase/nextTurn_button.png);"
      "  color: white;"
      "  background-repeat: no-repeat;"
      "  background-position: center center;"
      "  background-attachment: fixed;"
      "}"
      "QPushButton:hover {"
        "    color: red;"
      "}"
      );
    ui->ESCButton->setStyleSheet(
        "QPushButton {"
        "  border: none;"
        "  background-image: url(:IconBase/unisliderOKbutton.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"
        "  background-position: center center;"
        "  background-attachment: fixed;"
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
        );
    ui->addarmyButton->setStyleSheet(
        "QPushButton {"
        "  border: none;"
        "  background-image: url(:IconBase/army_button.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"
        "  background-position: center center;"
        "  background-attachment: fixed;"
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"

        );
    ui->reducearmyButton->setStyleSheet(
        "QPushButton {"
        "  border: none;"
        "  background-image: url(:IconBase/army_button.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"
        "  background-position: center center;"
        "  background-attachment: fixed;"
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
        );
    ui->moveButton->setStyleSheet(
        "QPushButton {"
        "  border: none;"
        "  background-image: url(:IconBase/army_button_2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"
        "  background-position: center center;"
        "  background-attachment: fixed;"
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
        );
    ui->backButton->setStyleSheet(
        "QPushButton {"
        "  border: none;"
        "  background-image: url(:IconBase/army_button_2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"
        "  background-position: center center;"
        "  background-attachment: fixed;"
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
        );
    ui->groupBox->setStyleSheet(
        "QGroupBox {"
        "  border: none;"
        "  background-image: url(:IconBase/groupBox_bg.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"
        "  background-position: center center;"
        "  background-attachment: fixed;"
        "}"
        "QLabel{"
        "    color: white;"
        "}"
        );
    ui->label->setText("<img src=':/IconBase/money.png' width='20' height='20'> 财政");
    ui->label_2->setText("<img src=':/IconBase/adm.png' width='20' height='20'> 行政力");
    ui->economyNumLabel->setText("<img src=':/IconBase/money.png' width='20' height='20'> 经济总量");
    ui->populationLabel->setText("<img src=':/IconBase/population.png' width='20' height='20'> 人口总量");
    ui->cityNumLabel->setText("<img src=':/IconBase/city.png' width='20' height='20'> 城市建设面积");
    ui->factoryNumLabel->setText("<img src=':/IconBase/factory.png' width='20' height='20'> 工厂数量");
    ui->schoolNumLabel->setText("<img src=':/IconBase/school.png' width='20' height='20'> 学校数量");
    ui->cattleNumLabel->setText("<img src=':/IconBase/fort.png' width='20' height='20'> 防御工事数量");
    ui->turnNumLabel->setStyleSheet(
        "QLabel {"
        "  border: none;"
        "  background-image: url(IconBase/turnNumLabel.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"
        "  background-attachment: fixed;"
        "}"
    );
    connect(ui->populationSlider, &unislider::sliderValueChanged, playcountry, &Country::populationSliderValueChanged);
    connect(ui->economySlider, &unislider::sliderValueChanged, playcountry, &Country::economySliderValueChanged);
    connect(ui->techSlider, &unislider::sliderValueChanged, playcountry, &Country::techSliderValueChanged);
    playcountry->updateArmy();


    // 获取提升后的 QChartView
    chartView = ui->chart;

    // 创建 QChart 对象
    QChart* chart = new QChart();
    chart->setBackgroundBrush(QBrush(QColor(120, 120, 120, 70)));
    chart->setAnimationOptions(QChart::SeriesAnimations);
    // 创建独立的 QBarSeries
    QBarSeries* populationSeries = new QBarSeries();
    QBarSeries* economySeries = new QBarSeries();
    QBarSeries* techSeries = new QBarSeries();
    QBarSeries* comprehensionSeries = new QBarSeries();

    // 创建 QBarSet 并添加到对应的 QBarSeries
    QBarSet* populationSet = new QBarSet("人口总量排名");
    QBarSet* economySet = new QBarSet("经济总量排名");
    QBarSet* techSet = new QBarSet("科技点数排名");
    QBarSet* comprehensionSet = new QBarSet("综合实力排名");
    // 添加初始数据
    populationSeries->append(populationSet);
    economySeries->append(economySet);
    techSeries->append(techSet);
    comprehensionSeries->append(comprehensionSet);

    // 添加 X 轴和 Y 轴
    QBarCategoryAxis* axisX = new QBarCategoryAxis();
    QValueAxis* axisY = new QValueAxis();

    // 将轴添加到图表
    chart->addAxis(axisX, Qt::AlignBottom);
    chart->addAxis(axisY, Qt::AlignLeft);

    // 设置图表到 QChartView
    chartView->setChart(chart);
    chartView->setRenderHint(QPainter::Antialiasing);


    // 连接按钮信号
    connect(ui->chartButton1, &QPushButton::clicked,this,[=](){
        // 移除旧的 QBarSeries
        chart->removeSeries(populationSeries);
        chart->removeSeries(economySeries);
        chart->removeSeries(techSeries);
        chart->removeSeries(comprehensionSeries);
        populationSeries->clear();
        axisX->clear();

        QBarSet* populationSet = new QBarSet("人口总量排名");

        QList<Country*> sortedCountries = countries;
        std::sort(sortedCountries.begin(), sortedCountries.end(), [](Country* a, Country* b) {
            return a->allpopulation() > b->allpopulation();
        });
        for (const auto& country : sortedCountries) {
            populationSet->append(country->allpopulation()); // 添加数据
            axisX->append(country->getName());           // 添加分类轴标签
        }
        axisY->setRange(0,sortedCountries[0]->allpopulation());

        // 添加人口总量排名数据
        populationSeries->append(populationSet);
        chart->addSeries(populationSeries);
        populationSeries->attachAxis(axisX);
        populationSeries->attachAxis(axisY);

        QMediaPlayer *player = new QMediaPlayer(this);
        QAudioOutput *audioOutput = new QAudioOutput(this);
        player->setAudioOutput(audioOutput);
        audioOutput->setVolume(1.0);
        player->setSource(QUrl("qrc:/musicBase/click_close.wav"));
        player->play();

    });
    connect(ui->chartButton2, &QPushButton::clicked,this, [=](){
        // 移除旧的 QBarSeries
        chart->removeSeries(populationSeries);
        chart->removeSeries(economySeries);
        chart->removeSeries(techSeries);
        chart->removeSeries(comprehensionSeries);
        economySeries->clear();
        axisX->clear();
        QBarSet* economySet = new QBarSet("经济总量排名");


        QList<Country*> sortedCountries = countries;
        std::sort(sortedCountries.begin(), sortedCountries.end(), [](Country* a,Country* b) {
            return a->alleconomy() > b->alleconomy();
        });
        for (const auto& country : sortedCountries) {
            economySet->append(country->alleconomy()); // 添加数据
            axisX->append(country->getName());           // 添加分类轴标签
        }
        axisY->setRange(0,sortedCountries[0]->alleconomy());

        // 添加经济总量排名数据
        economySeries->append(economySet);
        chart->addSeries(economySeries);
        populationSeries->attachAxis(axisX);
        populationSeries->attachAxis(axisY);

        QMediaPlayer *player = new QMediaPlayer(this);
        QAudioOutput *audioOutput = new QAudioOutput(this);
        player->setAudioOutput(audioOutput);
        audioOutput->setVolume(1.0);
        player->setSource(QUrl("qrc:/musicBase/click_close.wav"));
        player->play();
    });

    connect(ui->chartButton3, &QPushButton::clicked,this, [=](){
        chart->removeSeries(populationSeries);
        chart->removeSeries(economySeries);
        chart->removeSeries(techSeries);
        chart->removeSeries(comprehensionSeries);
        techSeries->clear();
        axisX->clear();
        QBarSet* techSet = new QBarSet("科技排名");


        QList<Country*> sortedCountries = countries;
        std::sort(sortedCountries.begin(), sortedCountries.end(), [](Country* a,Country* b) {
            return a->tech> b->tech;
        });
        for (const auto& country : sortedCountries) {
            techSet->append(country->tech); // 添加数据
            axisX->append(country->getName());           // 添加分类轴标签
        }
        axisY->setRange(0,sortedCountries[0]->tech);

        // 添加经济总量排名数据
        techSeries->append(techSet);
        chart->addSeries(techSeries);
        populationSeries->attachAxis(axisX);
        populationSeries->attachAxis(axisY);

        QMediaPlayer *player = new QMediaPlayer(this);
        QAudioOutput *audioOutput = new QAudioOutput(this);
        player->setAudioOutput(audioOutput);
        audioOutput->setVolume(1.0); // 设置音量为100%
        player->setSource(QUrl("qrc:/musicBase/click_close.wav"));
        player->play();
    });
    connect(ui->chartButton4, &QPushButton::clicked,this, [=](){
        chart->removeSeries(populationSeries);
        chart->removeSeries(economySeries);
        chart->removeSeries(techSeries);
        chart->removeSeries(comprehensionSeries);
        comprehensionSeries->clear();
        axisX->clear();
        QBarSet* comprehensionSet = new QBarSet("综合实力排名");

        QList<Country*> sortedCountries = countries;
        std::sort(sortedCountries.begin(), sortedCountries.end(), [](Country* a,Country* b) {
            return a->comprehension() > b->comprehension();
        });
        for (const auto& country : sortedCountries) {
            comprehensionSet->append(country->comprehension()); // 添加数据
            axisX->append(country->getName());           // 添加分类轴标签
        }
        axisY->setRange(0,sortedCountries[0]->comprehension());

        // 添加经济总量排名数据
        comprehensionSeries->append(comprehensionSet);
        chart->addSeries(comprehensionSeries);
        populationSeries->attachAxis(axisX);
        populationSeries->attachAxis(axisY);

        QMediaPlayer *player = new QMediaPlayer(this);
        QAudioOutput *audioOutput = new QAudioOutput(this);
        player->setAudioOutput(audioOutput);
        audioOutput->setVolume(1.0); // 设置音量为100%
        player->setSource(QUrl("qrc:/musicBase/click_close.wav"));
        player->play();
    });

    //国家外交窗口
    ui->countryInfo->hide();
    //地块信息窗口
    ui->regionInfo->hide();
    for (int n = 0; n < countries.size(); ++n) {
        Country* country = countries[n];
        for(Region *region:country->giveRegions())
        {
            connect(region,&Region::leftClicked,this,[=](){
                if(isMovingArmy==true&&region!=currentRegion&&currentRegion->adjacentRegions.contains(region))
                {
                    ui->armySlider->show();
                    ui->armySlider->setMaxNum(currentRegion->army);
                    if(isMovingArmy==true&&((this->playcountry->inWar.contains(country)&&region->occupied==false)||(country==this->playcountry&&region->occupied==true))&&!this->playcountry->occupiedRegion.contains(region))
                    {connect(ui->armySlider, &unislider::sliderValueChanged,currentRegion, [this,country,region](int num){
                            QMediaPlayer *player = new QMediaPlayer(this);
                            QAudioOutput *audioOutput = new QAudioOutput(this);
                            player->setAudioOutput(audioOutput);
                            audioOutput->setVolume(1.0);
                            player->setSource(QUrl("qrc:/musicBase/ui_doctrine_tab_special_forces_02.wav"));
                            player->play();

                            sourceRegion.append(currentRegion);
                            targetRegion.append(region);
                            moveArmyNum.append(num);
                            currentRegion->addArmy(-num);
                            ui->armySlider->hide();
                            currentRegion = region;
                            isMovingArmy = false;
                            if(ui->armySlider->isHidden())
                            {
                                disconnect(ui->armySlider, &unislider::sliderValueChanged, nullptr, nullptr);
                                disconnect(ui->moveButton, &QPushButton::clicked,nullptr, nullptr);
                            }

                            ui->armyWidget->hide();
                        });
                    }
                    else if(isMovingArmy==true&&((country==this->playcountry&&region->occupied==false)||this->playcountry->occupiedRegion.contains(region)))
                    {connect(ui->armySlider, &unislider::sliderValueChanged,currentRegion, [this,country,region](int num){
                            QMediaPlayer *player = new QMediaPlayer(this);
                            QAudioOutput *audioOutput = new QAudioOutput(this);
                            player->setAudioOutput(audioOutput);
                            audioOutput->setVolume(1.0);
                            player->setSource(QUrl("qrc:/musicBase/ui_doctrine_tab_special_forces_02.wav"));
                            player->play();

                            sourceRegion.append(currentRegion);
                            targetRegion.append(region);
                            moveArmyNum.append(num);
                            currentRegion->addArmy(-num);
                            ui->armySlider->hide();
                            if(ui->armySlider->isHidden())
                            {
                                disconnect(ui->armySlider, &unislider::sliderValueChanged, nullptr, nullptr);
                                disconnect(ui->moveButton, &QPushButton::clicked,nullptr, nullptr);
                            }
                            ui->armyWidget->hide();
                        });
                    }
                    else
                    {
                        ui->armySlider->hide();
                    }
                    isMovingArmy = false;


                }


                else if((country==this->playcountry&&region->occupied==false)||playcountry->occupiedRegion.contains(region))
                {
                    if(ui->armyWidget->isVisible()||ui->armySlider->isVisible())
                    {
                        ui->armyWidget->hide();
                        ui->armySlider->hide();
                        disconnect(ui->addarmyButton, &QPushButton::clicked,currentRegion, nullptr);
                        disconnect(ui->armySlider, &unislider::sliderValueChanged,currentRegion,nullptr);
                        disconnect(ui->reducearmyButton,&QPushButton::clicked,currentRegion,nullptr);
                        \
                    }
                    currentRegion = region;
                    ui->armyWidget->show();
                    if(region->added==true||playcountry->occupiedRegion.contains(region))ui->addarmyButton->hide();
                    else{ui->addarmyButton->show();}

                    connect(ui->backButton,&QPushButton::clicked,region,[=](){
                        ui->armyWidget->hide();
                        if(ui->armyWidget->isHidden())
                        {
                            disconnect(ui->addarmyButton,&QPushButton::clicked,region,nullptr);
                            disconnect(ui->reducearmyButton,&QPushButton::clicked,region,nullptr);

                        }

                    });

                    connect(ui->addarmyButton,&QPushButton::clicked,region,[=](){
                        ui->armySlider->show();
                        ui->armySlider->setMaxNum(region->population*0.0002*(1-(double)playcountry->hateWar_level/200));

                        connect(ui->ESCButton,&QPushButton::clicked,this,[=](){
                            ui->armySlider->hide();
                            disconnect(ui->armySlider, &unislider::sliderValueChanged,region,nullptr);
                        });

                        connect(ui->armySlider, &unislider::sliderValueChanged,region , [=](int num){
                            if(playcountry->adm>=10)
                            {
                                playcountry->adm-=10;
                                ui->adm->setText(QString::number(playcountry->adm)+"+"+QString::number(playcountry->add_adm));

                                ui->countryInfo->hide();
                                QMediaPlayer *player = new QMediaPlayer(this);
                                QAudioOutput *audioOutput = new QAudioOutput(this);
                                player->setAudioOutput(audioOutput);
                                audioOutput->setVolume(1.0);
                                player->setSource(QUrl("qrc:/musicBase/ui_doctrine_tab_special_forces_02.wav"));
                                player->play();

                                region->addArmy(num);
                                region->population-=num*5/2;
                                region->economy-=(num/(2*region->population*0.0002))*region->economy*0.01;
                                region->showArmy();
                                playcountry->money-=num*2;
                                ui->money->setText(QString::number(playcountry->money)+"+"+QString::number(playcountry->allincome));
                                region->added=true;
                            }
                            ui->armySlider->hide();
                            if(ui->armySlider->isHidden())
                            {
                                disconnect(ui->armySlider, &unislider::sliderValueChanged,region,nullptr);
                            }

                        });
                        ui->armyWidget->hide();
                        if(ui->armyWidget->isHidden())
                        {
                            disconnect(ui->addarmyButton, &QPushButton::clicked,region, nullptr);
                            disconnect(ui->reducearmyButton,&QPushButton::clicked,region,nullptr);

                        }

                    });
                    connect(ui->reducearmyButton,&QPushButton::clicked,region,[=](){

                        ui->armySlider->show();
                        ui->armySlider->setMaxNum(region->army);
                        connect(ui->ESCButton,&QPushButton::clicked,this,[=](){
                            ui->armySlider->hide();
                            disconnect(ui->armySlider, &unislider::sliderValueChanged,region,nullptr);
                        });
                        connect(ui->armySlider, &unislider::sliderValueChanged,region , [=](int num){
                            if(playcountry->adm>=10)
                            {
                                playcountry->adm-=10;
                                ui->adm->setText(QString::number(playcountry->adm)+"+"+QString::number(playcountry->add_adm));

                                QMediaPlayer *player = new QMediaPlayer(this);
                                QAudioOutput *audioOutput = new QAudioOutput(this);
                                player->setAudioOutput(audioOutput);
                                audioOutput->setVolume(1.0);
                                player->setSource(QUrl("qrc:/musicBase/ui_doctrine_tab_special_forces_02.wav"));
                                player->play();

                                region->addArmy(-num);
                                region->showArmy();
                            }
                            ui->armySlider->hide();
                            if(ui->armySlider->isHidden())
                            {
                                disconnect(ui->armySlider, &unislider::sliderValueChanged,region,nullptr);
                            }
                        });
                        ui->armyWidget->hide();
                        if(ui->armyWidget->isHidden())
                        {
                            disconnect(ui->addarmyButton, &QPushButton::clicked,region, nullptr);
                            disconnect(ui->reducearmyButton,&QPushButton::clicked,region,nullptr);

                        }
                    });
                    connect(ui->moveButton, &QPushButton::clicked, this, [=](){
                        if(playcountry->adm>=10)
                        {
                            playcountry->adm-=10;
                            ui->adm->setText(QString::number(playcountry->adm)+"+"+QString::number(playcountry->add_adm));

                            isMovingArmy = true;
                            ui->armyWidget->hide();
                            currentRegion=region;
                        }
                        disconnect(ui->addarmyButton, &QPushButton::clicked, currentRegion, nullptr);
                        disconnect(ui->reducearmyButton, &QPushButton::clicked, currentRegion, nullptr);
                    });

                }
                else
                {
                    ui->armyWidget->hide();
                    disconnect(ui->addarmyButton, &QPushButton::clicked,currentRegion, nullptr);
                    disconnect(ui->armySlider, &unislider::sliderValueChanged,currentRegion,nullptr);
                    disconnect(ui->reducearmyButton,&QPushButton::clicked,currentRegion,nullptr);
                }
            });

            connect(region,&Region::rightClicked, this,[=]()
                    {
                        if(country==this->playcountry)
                        {
                            QMediaPlayer *player = new QMediaPlayer(this);
                            QAudioOutput *audioOutput = new QAudioOutput(this);
                            player->setAudioOutput(audioOutput);
                            audioOutput->setVolume(1.0); // 设置音量为100%
                            player->setSource(QUrl("qrc:/musicBase/click_close.wav"));
                            player->play();

                            ui->regionName->setText(region->getName());
                            ui->populationNum->setText(QString::number(region->population));
                            ui->economyNum->setText(QString::number(region->economy));
                            ui->cityNum->setText(QString::number(region->citynum));
                            ui->factoryNum->setText(QString::number(region->factorynum));
                            ui->schoolNum->setText(QString::number(region->schoolnum));
                            ui->cattleNum->setText(QString::number(region->cattlenum));

                            ui->addSchoolButton->setText(QString::number(7000*(1+0.4*region->schoolnum)));
                            ui->addCityButton->setText(QString::number(7000*(1+0.4*region->citynum)));
                            ui->addFactoryButton->setText(QString::number(7000*(1+0.4*region->factorynum)));
                            ui->addCattleButton->setText(QString::number(7000*(1+0.4*region->factorynum)));
                            //断开旧链接，循环中防止重复连接
                            disconnect(ui->addSchoolButton, &QPushButton::clicked, this, nullptr);
                            disconnect(ui->addCityButton, &QPushButton::clicked, this, nullptr);
                            disconnect(ui->addFactoryButton, &QPushButton::clicked, this, nullptr);
                            disconnect(ui->addCattleButton, &QPushButton::clicked, this, nullptr);

                            // 连接信号和槽
                            connect(ui->addSchoolButton, &QPushButton::clicked, this, [=](){
                                if(playcountry->adm>=5)
                                {
                                    playcountry->adm-=5;
                                    ui->adm->setText(QString::number(playcountry->adm)+"+"+QString::number(playcountry->add_adm));
                                    QMediaPlayer *player = new QMediaPlayer(this);
                                    QAudioOutput *audioOutput = new QAudioOutput(this);
                                    player->setAudioOutput(audioOutput);
                                    audioOutput->setVolume(1.0);
                                    player->setSource(QUrl("qrc:/musicBase/ui_production_line_ship_start.wav"));
                                    player->play();

                                    int cost=7000 * (1 + 0.4 * region->schoolnum);
                                    region->schoolnum += 1;
                                    // 重新设置按钮文本
                                    this->playcountry->money-=cost;
                                    ui->addSchoolButton->setText(QString::number(cost));
                                    ui->schoolNum->setText(QString::number(region->schoolnum));
                                    ui->money->setText(QString::number(playcountry->money)+"+"+QString::number(playcountry->allincome));
                                }

                            });

                            connect(ui->addCityButton, &QPushButton::clicked, this, [=](){
                                if(playcountry->adm>=5)
                                {
                                    playcountry->adm-=5;
                                    ui->adm->setText(QString::number(playcountry->adm)+"+"+QString::number(playcountry->add_adm));

                                    QMediaPlayer *player = new QMediaPlayer(this);
                                    QAudioOutput *audioOutput = new QAudioOutput(this);
                                    player->setAudioOutput(audioOutput);
                                    audioOutput->setVolume(1.0);
                                    player->setSource(QUrl("qrc:/musicBase/ui_production_line_ship_start.wav"));
                                    player->play();

                                    int cost=7000 * (1 + 0.4 * region->citynum);
                                    region->citynum += 1;
                                    this->playcountry->money-=cost;
                                    // 重新设置按钮文本
                                    ui->addCityButton->setText(QString::number(cost));
                                    ui->cityNum->setText(QString::number(region->citynum));
                                    ui->money->setText(QString::number(playcountry->money)+"+"+QString::number(playcountry->allincome));
                                }


                            });

                            connect(ui->addFactoryButton, &QPushButton::clicked, this, [=](){
                                if(playcountry->adm>=5)
                                {
                                    playcountry->adm-=5;
                                    ui->adm->setText(QString::number(playcountry->adm)+"+"+QString::number(playcountry->add_adm));

                                    QMediaPlayer *player = new QMediaPlayer(this);
                                    QAudioOutput *audioOutput = new QAudioOutput(this);
                                    player->setAudioOutput(audioOutput);
                                    audioOutput->setVolume(1.0);
                                    player->setSource(QUrl("qrc:/musicBase/ui_production_line_ship_start.wav"));
                                    player->play();

                                    int cost=7000 * (1 + 0.4 * region->factorynum);
                                    region->factorynum += 1;
                                    this->playcountry->money-=cost;
                                    // 重新设置按钮文本
                                    ui->addFactoryButton->setText(QString::number(cost));
                                    ui->factoryNum->setText(QString::number(region->factorynum));
                                    ui->money->setText(QString::number(playcountry->money)+"+"+QString::number(playcountry->allincome));

                                }

                            });
                            connect(ui->addCattleButton, &QPushButton::clicked, this, [=](){
                                if(playcountry->adm>=5)
                                {
                                    playcountry->adm-=5;
                                    ui->adm->setText(QString::number(playcountry->adm)+"+"+QString::number(playcountry->add_adm));

                                    QMediaPlayer *player = new QMediaPlayer(this);
                                    QAudioOutput *audioOutput = new QAudioOutput(this);
                                    player->setAudioOutput(audioOutput);
                                    audioOutput->setVolume(1.0);
                                    player->setSource(QUrl("qrc:/musicBase/ui_production_line_ship_start.wav"));
                                    player->play();

                                    int cost=7000 * (1 + 0.4 * region->cattlenum);
                                    region->cattlenum += 1;
                                    this->playcountry->money-=cost;
                                    // 重新设置按钮文本
                                    ui->addCattleButton->setText(QString::number(cost));
                                    ui->cattleNum->setText(QString::number(region->cattlenum));
                                    ui->money->setText(QString::number(playcountry->money)+"+"+QString::number(playcountry->allincome));

                                }

                            });

                            if(ui->regionInfo->isVisible())
                            {
                                ui->regionInfo->hide();
                            }
                            else
                            {
                                ui->regionInfo->show();
                            }
                        }
                        if(country!=this->playcountry)
                        {
                            int dipIndex = countries.indexOf(country); // 使用 indexOf 查找索引
                            ui->countryInfo->show();
                            qDebug()<<playcountry->recorderNum[dipIndex];

                            ui->countryName->setText(country->getName());
                            ui->regionNum->setText(QString::number(country->regionNum));
                            if(playcountry->ally.contains(country))ui->warButton->hide();
                            else if(playcountry->recorderNum[dipIndex]>turnNum&&!playcountry->inWar.contains(country))
                            {
                                ui->warButton->hide();
                                ui->peaceButton->hide();
                            }
                            else if(playcountry->inWar.contains(country))
                            {
                                ui->allyButton->hide();
                                ui->warButton->hide();
                                if(playcountry->recorderNum[dipIndex]<turnNum)ui->peaceButton->show();
                                else ui->peaceButton->hide();
                            }
                            else
                            {
                                ui->warButton->show();
                                ui->allyButton->show();
                                ui->peaceButton->hide();
                            }

                            ui->dipRelation->setText(QString::number(playcountry->dipRelation[dipIndex]));
                            ui->dipState->setText(playcountry->dipState[dipIndex]);

                            connect(ui->warButton,&QPushButton::clicked, this,[=](){
                                if(playcountry->adm<10)return;
                                playcountry->adm-=10;
                                ui->adm->setText(QString::number(playcountry->adm)+"+"+QString::number(playcountry->add_adm));

                                QMediaPlayer *player = new QMediaPlayer(this);
                                QAudioOutput *audioOutput = new QAudioOutput(this);
                                player->setAudioOutput(audioOutput);
                                audioOutput->setVolume(1.0);
                                player->setSource(QUrl("qrc:/musicBase/start_game_02.wav"));
                                player->play();

                                if(!playcountry->inWar.contains(country))
                                {
                                    playcountry->dipRelation[dipIndex]-=100;

                                }
                                ui->peaceButton->hide();
                                playcountry->recorderNum[dipIndex]=this->turnNum+10;

                                playcountry->inWar.append(country);
                                country->inWar.append(playcountry);
                                ui->dipRelation->setText(QString::number(playcountry->dipRelation[dipIndex]));
                                playcountry->dipState[dipIndex]="交战";
                                ui->dipState->setText(playcountry->dipState[dipIndex]);
                                qDebug()<<country->getName();

                            });

                            connect(ui->improveButton,&QPushButton::clicked, this,[=](){
                                if(playcountry->adm<25)return;
                                playcountry->adm-=25;
                                ui->adm->setText(QString::number(playcountry->adm)+"+"+QString::number(playcountry->add_adm));
                                tempTurn=turnNum+5;
                                currentCountry=country;

                            });
                            connect(ui->insultButton,&QPushButton::clicked, this,[=](){
                                if(playcountry->adm<10)return;
                                playcountry->adm-=10;
                                ui->adm->setText(QString::number(playcountry->adm)+"+"+QString::number(playcountry->add_adm));

                                playcountry->updateDipRelation(-20,country);
                                ui->dipRelation->setText(QString::number(playcountry->dipRelation[dipIndex]));
                                if(playcountry->ally.contains(country))
                                {
                                    for (int i = 0; i < playcountry->ally.size();i++ ) \
                                        {
                                            if (playcountry->ally[i] == country)
                                            {
                                                if(playcountry->ally.size()==1)playcountry->ally.clear();
                                                else
                                                {
                                                    // 替换目标元素为最后一个元素
                                                    Country *temp=playcountry->ally[i];
                                                    playcountry->ally[i]=playcountry->ally.back();
                                                    playcountry->ally.back()=temp;

                                                    // 缩小数组大小
                                                    playcountry->ally.pop_back();
                                                    break;
                                                }

                                            }
                                        }
                                }


                            });

                            connect(ui->allyButton,&QPushButton::clicked, this,[=](){
                                if(playcountry->dipRelation[dipIndex]>=20)
                                {
                                    if(playcountry->adm<10)return;
                                    playcountry->adm-=10;
                                    ui->adm->setText(QString::number(playcountry->adm)+"+"+QString::number(playcountry->add_adm));

                                    playcountry->ally.append(country);
                                    playcountry->dipState[dipIndex]="同盟";
                                }


                            });
                            connect(ui->endAllyButton,&QPushButton::clicked, this,[=](){
                                if(playcountry->ally.contains(country))
                                {
                                    if(playcountry->adm<10)return;
                                    playcountry->adm-=10;
                                    ui->adm->setText(QString::number(playcountry->adm)+"+"+QString::number(playcountry->add_adm));

                                    for (int i = 0; i < playcountry->ally.size();i++ ) \
                                    {
                                        if (playcountry->ally[i] == country)
                                        { // 检查是否是需要删除的元素
                                            if(playcountry->ally.size()==1)playcountry->ally.clear();
                                            else
                                            {
                                                // 替换目标元素为最后一个元素
                                                Country *temp=playcountry->ally[i];
                                                playcountry->ally[i]=playcountry->ally.back();
                                                playcountry->ally.back()=temp;

                                                // 缩小数组大小
                                                playcountry->ally.pop_back();
                                                break;
                                            }

                                        }
                                    }
                                    playcountry->dipState[dipIndex]="和平对等";
                                }
                                for(Region *region:country->giveRegions())
                                {
                                    region->armyLabel->hide();

                                }

                            });
                            connect(ui->countryInfoQuitButton,&QPushButton::clicked, this,[=](){
                                ui->countryInfo->hide();
                                QMediaPlayer *player = new QMediaPlayer(this);
                                QAudioOutput *audioOutput = new QAudioOutput(this);
                                player->setAudioOutput(audioOutput);
                                audioOutput->setVolume(1.0); // 设置音量为100%
                                player->setSource(QUrl("qrc:/musicBase/click_close.wav"));
                                player->play();
                                disconnect(ui->warButton,&QPushButton::clicked, nullptr,nullptr);
                                disconnect(ui->insultButton,&QPushButton::clicked, nullptr,nullptr);
                                disconnect(ui->improveButton,&QPushButton::clicked, nullptr,nullptr);
                                disconnect(ui->peaceButton,&QPushButton::clicked, nullptr,nullptr);
                                disconnect(ui->endAllyButton,&QPushButton::clicked, nullptr,nullptr);
                                disconnect(ui->allyButton,&QPushButton::clicked, nullptr,nullptr);
                                disconnect(ui->countryInfoQuitButton,&QPushButton::clicked, nullptr,nullptr);

                            });

                        }

                    });
        }
    }

    ui->techWidget->hide();
    connect(ui->techWidgetQuitButton, &QPushButton::clicked, this,[=](){
        ui->techWidget->hide();
        QMediaPlayer *player = new QMediaPlayer(this);
        QAudioOutput *audioOutput = new QAudioOutput(this);
        player->setAudioOutput(audioOutput);
        audioOutput->setVolume(1.0);
        player->setSource(QUrl("qrc:/musicBase/click_research.wav"));
        player->play();
    });
    connect(ui->techWidgetLinkButton, &QPushButton::clicked, this,[=](){
        ui->techWidget->show();
        QMediaPlayer *player = new QMediaPlayer(this);
        QAudioOutput *audioOutput = new QAudioOutput(this);
        player->setAudioOutput(audioOutput);
        audioOutput->setVolume(1.0);
        player->setSource(QUrl("qrc:/musicBase/click_research.wav"));
        player->play();
    });

    playcountry->unusedTech=playcountry->tech;
    ui->techLabel_2->setText(QString::number(playcountry->tech));
    ui->unusedtechLabel->setText(QString::number(playcountry->unusedTech));
    connect(ui->populationSpinBox,&QSpinBox::valueChanged,this,[=](){
        playcountry->unusedTech--;
        ui->populationSpinBox->setRange(ui->populationSpinBox->value(), ui->populationSpinBox->value()+playcountry->unusedTech);
        ui->economySpinBox->setRange(ui->economySpinBox->value(), ui->economySpinBox->value()+playcountry->unusedTech);
        ui->admSpinBox->setRange(ui->admSpinBox->value(), ui->admSpinBox->value()+playcountry->unusedTech);
        ui->armySpinBox->setRange(ui->armySpinBox->value(), ui->armySpinBox->value()+playcountry->unusedTech);
        ui->techSpinBox->setRange(ui->techSpinBox->value(), ui->techSpinBox->value()+playcountry->unusedTech);

        ui->unusedtechLabel->setText(QString::number(playcountry->unusedTech));

    });
    connect(ui->economySpinBox,&QSpinBox::valueChanged,this,[=](){
        playcountry->unusedTech--;
        ui->populationSpinBox->setRange(ui->populationSpinBox->value(), ui->populationSpinBox->value()+playcountry->unusedTech);
        ui->economySpinBox->setRange(ui->economySpinBox->value(), ui->economySpinBox->value()+playcountry->unusedTech);
        ui->admSpinBox->setRange(ui->admSpinBox->value(), ui->admSpinBox->value()+playcountry->unusedTech);
        ui->armySpinBox->setRange(ui->armySpinBox->value(), ui->armySpinBox->value()+playcountry->unusedTech);
        ui->techSpinBox->setRange(ui->techSpinBox->value(), ui->techSpinBox->value()+playcountry->unusedTech);

        ui->unusedtechLabel->setText(QString::number(playcountry->unusedTech));

    });
    connect(ui->admSpinBox,&QSpinBox::valueChanged,this,[=](){
        playcountry->unusedTech--;
        ui->populationSpinBox->setRange(ui->populationSpinBox->value(), ui->populationSpinBox->value()+playcountry->unusedTech);
        ui->economySpinBox->setRange(ui->economySpinBox->value(), ui->economySpinBox->value()+playcountry->unusedTech);
        ui->admSpinBox->setRange(ui->admSpinBox->value(), ui->admSpinBox->value()+playcountry->unusedTech);
        ui->armySpinBox->setRange(ui->armySpinBox->value(), ui->armySpinBox->value()+playcountry->unusedTech);
        ui->techSpinBox->setRange(ui->techSpinBox->value(), ui->techSpinBox->value()+playcountry->unusedTech);

        ui->unusedtechLabel->setText(QString::number(playcountry->unusedTech));

    });
    connect(ui->armySpinBox,&QSpinBox::valueChanged,this,[=](){
        playcountry->unusedTech--;
        ui->populationSpinBox->setRange(ui->populationSpinBox->value(), ui->populationSpinBox->value()+playcountry->unusedTech);
        ui->economySpinBox->setRange(ui->economySpinBox->value(), ui->economySpinBox->value()+playcountry->unusedTech);
        ui->admSpinBox->setRange(ui->admSpinBox->value(), ui->admSpinBox->value()+playcountry->unusedTech);
        ui->armySpinBox->setRange(ui->armySpinBox->value(), ui->armySpinBox->value()+playcountry->unusedTech);
        ui->techSpinBox->setRange(ui->techSpinBox->value(), ui->techSpinBox->value()+playcountry->unusedTech);

        ui->unusedtechLabel->setText(QString::number(playcountry->unusedTech));

    });
    connect(ui->techSpinBox,&QSpinBox::valueChanged,this,[=](){
        playcountry->unusedTech--;
        ui->populationSpinBox->setRange(ui->populationSpinBox->value(), ui->populationSpinBox->value()+playcountry->unusedTech);
        ui->economySpinBox->setRange(ui->economySpinBox->value(), ui->economySpinBox->value()+playcountry->unusedTech);
        ui->admSpinBox->setRange(ui->admSpinBox->value(), ui->admSpinBox->value()+playcountry->unusedTech);
        ui->armySpinBox->setRange(ui->armySpinBox->value(), ui->armySpinBox->value()+playcountry->unusedTech);
        ui->techSpinBox->setRange(ui->techSpinBox->value(), ui->techSpinBox->value()+playcountry->unusedTech);

        ui->unusedtechLabel->setText(QString::number(playcountry->unusedTech));

    });
    connect(ui->nextTurnButton,&QPushButton::clicked,this,[=](){

        nextTurn();
        ui->turnNumLabel->setText(QString("        回合数：%1").arg(turnNum));
    });


}

bool playerwidget::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == ui->graphicsView && event->type() == QEvent::Wheel)
    {
        QWheelEvent *wheelEvent = static_cast<QWheelEvent *>(event);

        // 定义最大和最小缩放比例
        const qreal maxScaleFactor = 4.0;  // 最大放大倍数
        const qreal minScaleFactor = 1.0;  // 最小缩小倍数

        // 获取当前的缩放比例（水平方向）
        qreal currentScaleFactor = ui->graphicsView->transform().m11();

        if (wheelEvent->angleDelta().y() > 0)
        {
            // 向上滚动，放大
            if (currentScaleFactor < maxScaleFactor)
            {
                ui->graphicsView->scale(1.1, 1.1);
            }
        }
        else
        {
            // 向下滚动，缩小
            if (currentScaleFactor > minScaleFactor)
            {
                ui->graphicsView->scale(0.9, 0.9);
            }
        }

        // 阻止事件进一步传递
        return true;
    }

    return QWidget::eventFilter(obj, event);  // 调用基类的事件过滤器

}
void playerwidget::nextTurn()
{
    //判定游戏是否结束
    for(Region*region:playcountry->giveRegions())
    {
        if(playcountry->money+playcountry->alleconomy()<0)
        {
            //弹出结束窗口
            QDialog* gameover = new QDialog(nullptr);
            gameover->setWindowTitle("游戏结束");
            QLabel* label = new QLabel("财政崩溃，游戏结束！", gameover);
            QPushButton* okButton = new QPushButton("确定", gameover);
            connect(okButton, &QPushButton::clicked, this, [=](){this->close();gameover->close();});

            // 布局
            QVBoxLayout* layout = new QVBoxLayout(gameover);
            layout->addWidget(label);
            layout->addWidget(okButton);
            gameover->setLayout(layout);
            gameover->show();
            break;
        }
        if((region==playcountry->giveRegions().back()&&region->occupied==true))
        {
            //弹出结束窗口
            QDialog* gameover = new QDialog(nullptr);
            gameover->setWindowTitle("游戏结束");
            QLabel* label = new QLabel("失去所有领土，游戏结束！", gameover);
            QPushButton* okButton = new QPushButton("确定", gameover);
            connect(okButton, &QPushButton::clicked, this, [=](){this->close();gameover->close();});

            // 布局
            QVBoxLayout* layout = new QVBoxLayout(gameover);
            layout->addWidget(label);
            layout->addWidget(okButton);
            gameover->setLayout(layout);
            gameover->show();
        }
        if(region->occupied==false)break;
    }
    for(int i=0 ; i<34 ;i++)
    {
        if(!countries[i]->giveRegions().isEmpty()&&countries[i]!=playcountry)break;
        else if(i==34)
        {
            endEvent* end = new endEvent(this);
            end->move(50,50);
            end->show();
            for (int i = 0; i < musicList.size(); ++i) {
                if (musicList[i]->playbackState() == QMediaPlayer::PlayingState) {
                    musicList[i]->pause();
                    break;
                }
            }
        }
    }
    ui->populationSlider->populationvalueChange();
    ui->economySlider->economyvalueChange();
    ui->techSlider->techvalueChange();

    //更新连接
    updateconnect();
    for(Region*region:playcountry->giveRegions())
    {
        double temp=0;
        temp=region->population_percent;
        region->population_percent=0;
        region->population_percent=temp+ui->populationSpinBox->value()*0.0001;
        temp=region->economy_percent;
        region->economy_percent=0;
        region->economy_percent=temp+ui->economySpinBox->value()*0.0001;
        temp=playcountry->tech_percent;
        playcountry->tech_percent=0;
        playcountry->tech_percent=temp+ui->techSpinBox->value()*0.002;
    }
    playcountry->add_adm=50+ui->admSpinBox->value();
    playcountry->armycost=2-ui->armySpinBox->value()*0.05;

    playcountry->money-=ui->populationSlider->getnum();
    playcountry->money-=ui->economySlider->getnum();
    playcountry->money-=ui->techSlider->getnum();
    playcountry->updateArmy();


    if(tempTurn!=turnNum)
    {
        playcountry->updateDipRelation(5,currentCountry);
    }
    else
    {
        tempTurn=turnNum;
        currentCountry=nullptr;
    }


    for (int n = 0; n < countries.size(); ++n) {
        Country* country = countries[n];

        country->updateRegions();
        country->updateAllIncome();
        country->updateMoney();
        country->updateTech();
        country->updateAdm();
        country->updateHateWarLevel(turnNum);
        QList<Region *> regions=country->giveRegions();

        for(Region *region:regions)
        {
            region->added=false;
            region->updateNeedPoint();

        }

        if(country!=playcountry)
        {
            country->AIplayer(turnNum,playcountry);
            //第一回合分配科技点
            if(turnNum==1)
            {
                country->techDistribution.fill(country->tech/5);
                country->unusedTech=country->tech%5;
            }

        }


    }
    ui->adm->setText(QString::number(playcountry->adm)+"+"+QString::number(playcountry->add_adm));
    ui->populationpercentLabel->setText(QString::number(playcountry->populationPercent()));
    ui->economypercentLabel->setText(QString::number(playcountry->economyPercent()));
    ui->techLabel->setText(QString::number(playcountry->techPercent()));
    ui->populationSlider->setMaxNum(playcountry->allpopulation()/10000);
    ui->economySlider->setMaxNum(playcountry->alleconomy()/20);
    ui->techSlider->setMaxNum(playcountry->techPercent()*playcountry->alleconomy());
    ui->money->setText(QString::number(playcountry->money)+"+"+QString::number(playcountry->allincome-ui->populationSlider->getnum()-ui->economySlider->getnum()-ui->techSlider->getnum()));
    ui->hateWarLabel->setText(QString::number(playcountry->hateWar_level));

    int size = std::min({sourceRegion.size(), targetRegion.size(), moveArmyNum.size()});
    for (int i = 0; i < size; ++i) {
        if(!playcountry->occupiedRegion.contains(targetRegion[i])&&!playcountry->giveRegions().contains(targetRegion[i])||(playcountry->giveRegions().contains(targetRegion[i])&&targetRegion[i]->occupied==true))
        {
            //已被其他占领的，退回军队
            if(!playcountry->giveRegions().contains(targetRegion[i])&&(!playcountry->occupiedRegion.contains(targetRegion[i])&&targetRegion[i]->occupied==true))
            {
                sourceRegion[i]->addArmy(moveArmyNum[i]);
            }
            else
            {
                playcountry->war(sourceRegion[i],targetRegion[i],moveArmyNum[i]);
                sourceRegion[i]->showArmy();
                targetRegion[i]->showArmy();
            }
        }
        else
        {
            targetRegion[i]->addArmy(moveArmyNum[i]);
            sourceRegion[i]->showArmy();
            targetRegion[i]->showArmy();
        }

    }
    for(Region *region:playcountry->occupiedRegion)
    {
        region->armyLabel->setDefaultTextColor(Qt::black);

    }

    for (int n = 0; n < countries.size(); ++n) {
        Country* country = countries[n];

        for(Region *region : country->occupiedRegion)
        {
            if(playcountry!=country&&playcountry->giveRegions().contains(region))
            {
                region->armyLabel->setDefaultTextColor(Qt::red);
            }
            if(country->giveRegions().contains(region))
            {
                country->occupiedRegion.removeAll(region);
                region->occupied=false;
                qDebug()<<region->getName()<<"重载";
                region->setStripeVisibility(false);
            }
        }

        if(playcountry->ally.contains(country))
        {
            for (Region* region : country->giveRegions()) {
                region->armyLabel->setDefaultTextColor(Qt::green);
            }
        }
        if(playcountry->inWar.contains(country))
        {
            for (Region* region : country->giveRegions()) {
                if(!playcountry->occupiedRegion.contains(region))
                {
                    region->armyLabel->setDefaultTextColor(Qt::red);
                    region->showArmy();
                }
            }
            country->updateArmy();
        }

    }
    for(Region *region:playcountry->giveRegions())
    {
        if(region->occupied==false)
            region->armyLabel->setDefaultTextColor(Qt::black);
    }
    for(Country *country:countries)country->paintOccupiedRegion(scene);
    sourceRegion.clear();
    targetRegion.clear();
    moveArmyNum.clear();

    turnNum++;
}
void playerwidget::populationView()
{
    long long maxpopulation=0;
    long long minpopulation=0;

    for (int n = 0; n < countries.size(); ++n) {
        Country* country = countries[n];

        QList<Region *> regions=country->giveRegions();
        for(Region *region:regions)
        {

            if(region->population>maxpopulation)
            {
                maxpopulation=region->population;
            }
            if(region->population<minpopulation)
            {
                minpopulation=region->population;
            }
        }

    }
    for (int n = 0; n < countries.size(); ++n) {
        Country* country = countries[n];

        QList<Region *> regions=country->giveRegions();
        for(Region *region:regions)
        {
            double green = 255.0 - (region->population * (255.0 - 90.0)) / maxpopulation;
            double red = 200.0 - (region->population * (200.0 - 0.0)) / maxpopulation;
            double blue = 200.0 - (region->population * (200.0 - 0.0)) / maxpopulation;
            green = qBound(0.0, green, 255.0); // 确保 green 在 [0, 255] 范围内
            red = qBound(0.0, red, 255.0); // 确保 green 在 [0, 255] 范围内
            blue = qBound(0.0, blue, 255.0); // 确保 green 在 [0, 255] 范围内
            region->setColor(QColor(red,green,blue));
        }
    }
    QMediaPlayer *player = new QMediaPlayer(this);
    QAudioOutput *audioOutput = new QAudioOutput(this);
    player->setAudioOutput(audioOutput);
    audioOutput->setVolume(1.0); // 设置音量为100%
    player->setSource(QUrl("qrc:/musicBase/click_close.wav"));
    player->play();
}
void playerwidget::economyView()
{
    int maxeconomy=0;
    int mineconomy=0;

    for (int n = 0; n < countries.size(); ++n) {
        Country* country = countries[n];

        QList<Region *> regions=country->giveRegions();
        for(Region *region:regions)
        {

            if(region->economy>maxeconomy)
            {
                maxeconomy=region->economy;
            }
            if(region->economy<mineconomy)
            {
                mineconomy=region->economy;
            }
        }

    }
    for (int n = 0; n < countries.size(); ++n) {
        Country* country = countries[n];

        QList<Region *> regions=country->giveRegions();
        for(Region *region:regions)
        {
            double red = 255.0 - (region->economy * (255.0 - 90.0)) / maxeconomy;
            double green = 200.0 - (region->economy * (200.0 - 0.0)) / maxeconomy;
            double blue = 200.0 - (region->economy * (200.0 - 0.0)) / maxeconomy;
            green = qBound(0.0, green, 255.0); // 确保 green 在 [0, 255] 范围内
            red = qBound(0.0, red, 255.0); // 确保 green 在 [0, 255] 范围内
            blue = qBound(0.0, blue, 255.0); // 确保 green 在 [0, 255] 范围内
            region->setColor(QColor(red,green,blue));
        }

    }
    QMediaPlayer *player = new QMediaPlayer(this);
    QAudioOutput *audioOutput = new QAudioOutput(this);
    player->setAudioOutput(audioOutput);
    audioOutput->setVolume(1.0); // 设置音量为100%
    player->setSource(QUrl("qrc:/musicBase/click_close.wav"));
    player->play();
}
void playerwidget::regionView()
{
    for (int n = 0; n < countries.size(); ++n) {
        Country* country = countries[n];

        country->setColor(country->getColor() );
    }
    QMediaPlayer *player = new QMediaPlayer(this);
    QAudioOutput *audioOutput = new QAudioOutput(this);
    player->setAudioOutput(audioOutput);
    audioOutput->setVolume(1.0); // 设置音量为100%
    player->setSource(QUrl("qrc:/musicBase/click_close.wav"));
    player->play();
}


void  playerwidget::comboIndexChanged(int index)
{
    switch (index)
    {
    case 0:
        this->regionView();
        break;
    case 1:
        this->economyView();
        break;
    case 2:
        this->populationView();
        break;
    }
}
void playerwidget::updateconnect()
{
    disconnect(ui->peaceButton, &QPushButton::clicked, nullptr, nullptr);
    for (int n = 0; n < countries.size(); ++n) {
        Country* country = countries[n];


        QList<Region *> regions=country->giveRegions();

        for(Region *region:regions)
        {
            disconnect(region,&Region::leftClicked,nullptr,nullptr);
            disconnect(ui->armySlider, &unislider::sliderValueChanged, nullptr, nullptr);
            disconnect(region,&Region::rightClicked, nullptr,nullptr);
        }
    }

    for (int n = 0; n < countries.size(); ++n) {
        Country* country = countries[n];

        QList<Region *> regions=country->giveRegions();
        for(Region *region:regions)
        {
            connect(region,&Region::leftClicked,this,[=](){
                if(isMovingArmy==true&&region!=currentRegion&&currentRegion->adjacentRegions.contains(region))
                {
                    ui->armySlider->show();
                    ui->armySlider->setMaxNum(currentRegion->army);
                    if(isMovingArmy==true&&((this->playcountry->inWar.contains(country)&&region->occupied==false)||(country==this->playcountry&&region->occupied==true))&&!this->playcountry->occupiedRegion.contains(region))
                    {connect(ui->armySlider, &unislider::sliderValueChanged,currentRegion, [this,country,region](int num){
                            playcountry->adm-=10;
                            ui->adm->setText(QString::number(playcountry->adm)+"+"+QString::number(playcountry->add_adm));

                            QMediaPlayer *player = new QMediaPlayer(this);
                            QAudioOutput *audioOutput = new QAudioOutput(this);
                            player->setAudioOutput(audioOutput);
                            audioOutput->setVolume(1.0);
                            player->setSource(QUrl("qrc:/musicBase/ui_doctrine_tab_special_forces_02.wav"));
                            player->play();

                            sourceRegion.append(currentRegion);
                            targetRegion.append(region);
                            moveArmyNum.append(num);
                            currentRegion->addArmy(-num);
                            ui->armySlider->hide();
                            currentRegion = region;
                            isMovingArmy = false;
                            if(ui->armySlider->isHidden())
                            {
                                disconnect(ui->armySlider, &unislider::sliderValueChanged, nullptr, nullptr);
                                disconnect(ui->moveButton, &QPushButton::clicked,nullptr, nullptr);
                            }

                            ui->armyWidget->hide();
                        });
                    }
                    else if(isMovingArmy==true&&((country==this->playcountry&&region->occupied==false)||this->playcountry->occupiedRegion.contains(region)))
                    {connect(ui->armySlider, &unislider::sliderValueChanged,currentRegion, [this,country,region](int num){
                            playcountry->adm-=10;
                            ui->adm->setText(QString::number(playcountry->adm)+"+"+QString::number(playcountry->add_adm));

                            QMediaPlayer *player = new QMediaPlayer(this);
                            QAudioOutput *audioOutput = new QAudioOutput(this);
                            player->setAudioOutput(audioOutput);
                            audioOutput->setVolume(1.0);
                            player->setSource(QUrl("qrc:/musicBase/ui_doctrine_tab_special_forces_02.wav"));
                            player->play();

                            sourceRegion.append(currentRegion);
                            targetRegion.append(region);
                            moveArmyNum.append(num);
                            currentRegion->addArmy(-num);
                            ui->armySlider->hide();
                            if(ui->armySlider->isHidden())
                            {
                                disconnect(ui->armySlider, &unislider::sliderValueChanged, nullptr, nullptr);
                                disconnect(ui->moveButton, &QPushButton::clicked,nullptr, nullptr);
                            }
                            ui->armyWidget->hide();
                        });
                    }
                    else
                    {
                        ui->armySlider->hide();
                    }
                    isMovingArmy = false;


                }


                else if((country==this->playcountry&&region->occupied==false)||playcountry->occupiedRegion.contains(region))
                {
                    if(ui->armyWidget->isVisible()||ui->armySlider->isVisible())
                    {
                        ui->armyWidget->hide();
                        ui->armySlider->hide();
                        disconnect(ui->addarmyButton, &QPushButton::clicked,currentRegion, nullptr);
                        disconnect(ui->armySlider, &unislider::sliderValueChanged,currentRegion,nullptr);
                        disconnect(ui->reducearmyButton,&QPushButton::clicked,currentRegion,nullptr);
                        \
                    }
                    currentRegion = region;
                    ui->armyWidget->show();
                    if(region->added==true||playcountry->occupiedRegion.contains(region))ui->addarmyButton->hide();
                    else{ui->addarmyButton->show();}

                    connect(ui->backButton,&QPushButton::clicked,region,[=](){
                        ui->armyWidget->hide();
                        if(ui->armyWidget->isHidden())
                        {
                            disconnect(ui->addarmyButton,&QPushButton::clicked,region,nullptr);
                            disconnect(ui->reducearmyButton,&QPushButton::clicked,region,nullptr);

                        }

                    });

                    connect(ui->addarmyButton,&QPushButton::clicked,region,[=](){
                        ui->armySlider->show();
                        ui->armySlider->setMaxNum(region->population*0.0002*(1-(double)playcountry->hateWar_level/200));

                        connect(ui->ESCButton,&QPushButton::clicked,this,[=](){
                            ui->armySlider->hide();
                            disconnect(ui->armySlider, &unislider::sliderValueChanged,region,nullptr);
                        });

                        connect(ui->armySlider, &unislider::sliderValueChanged,region , [=](int num){
                            if(playcountry->adm>=10)
                            {
                                playcountry->adm-=10;
                                ui->adm->setText(QString::number(playcountry->adm)+"+"+QString::number(playcountry->add_adm));

                                ui->countryInfo->hide();
                                QMediaPlayer *player = new QMediaPlayer(this);
                                QAudioOutput *audioOutput = new QAudioOutput(this);
                                player->setAudioOutput(audioOutput);
                                audioOutput->setVolume(1.0);
                                player->setSource(QUrl("qrc:/musicBase/ui_doctrine_tab_special_forces_02.wav"));
                                player->play();

                                region->addArmy(num);
                                region->population-=num*5/2;
                                region->economy-=(num/(2*region->population*0.0002))*region->economy*0.01;
                                region->showArmy();
                                playcountry->money-=num*2;
                                ui->money->setText(QString::number(playcountry->money)+"+"+QString::number(playcountry->allincome));
                                region->added=true;
                            }
                            ui->armySlider->hide();
                            if(ui->armySlider->isHidden())
                            {
                                disconnect(ui->armySlider, &unislider::sliderValueChanged,region,nullptr);
                            }

                        });
                        ui->armyWidget->hide();
                        if(ui->armyWidget->isHidden())
                        {
                            disconnect(ui->addarmyButton, &QPushButton::clicked,region, nullptr);
                            disconnect(ui->reducearmyButton,&QPushButton::clicked,region,nullptr);

                        }

                    });
                    connect(ui->reducearmyButton,&QPushButton::clicked,region,[=](){

                        ui->armySlider->show();
                        ui->armySlider->setMaxNum(region->army);
                        connect(ui->ESCButton,&QPushButton::clicked,this,[=](){
                            ui->armySlider->hide();
                            disconnect(ui->armySlider, &unislider::sliderValueChanged,region,nullptr);
                        });
                        connect(ui->armySlider, &unislider::sliderValueChanged,region , [=](int num){
                            if(playcountry->adm>=10)
                            {
                                playcountry->adm-=10;
                                ui->adm->setText(QString::number(playcountry->adm)+"+"+QString::number(playcountry->add_adm));

                                QMediaPlayer *player = new QMediaPlayer(this);
                                QAudioOutput *audioOutput = new QAudioOutput(this);
                                player->setAudioOutput(audioOutput);
                                audioOutput->setVolume(1.0);
                                player->setSource(QUrl("qrc:/musicBase/ui_doctrine_tab_special_forces_02.wav"));
                                player->play();

                                region->addArmy(-num);
                                region->showArmy();
                            }
                            ui->armySlider->hide();
                            if(ui->armySlider->isHidden())
                            {
                                disconnect(ui->armySlider, &unislider::sliderValueChanged,region,nullptr);
                            }
                        });
                        ui->armyWidget->hide();
                        if(ui->armyWidget->isHidden())
                        {
                            disconnect(ui->addarmyButton, &QPushButton::clicked,region, nullptr);
                            disconnect(ui->reducearmyButton,&QPushButton::clicked,region,nullptr);

                        }
                    });
                    connect(ui->moveButton, &QPushButton::clicked, this, [=](){
                        if(playcountry->adm>=10)
                        {
                            isMovingArmy = true;
                            ui->armyWidget->hide();
                            currentRegion=region;
                        }
                        disconnect(ui->addarmyButton, &QPushButton::clicked, currentRegion, nullptr);
                        disconnect(ui->reducearmyButton, &QPushButton::clicked, currentRegion, nullptr);
                    });

                }
                else
                {
                    ui->armyWidget->hide();
                    disconnect(ui->addarmyButton, &QPushButton::clicked,currentRegion, nullptr);
                    disconnect(ui->armySlider, &unislider::sliderValueChanged,currentRegion,nullptr);
                    disconnect(ui->reducearmyButton,&QPushButton::clicked,currentRegion,nullptr);
                }

            });

            connect(region,&Region::rightClicked, this,[=]()
            {
                if(country==this->playcountry)
                {
                    QMediaPlayer *player = new QMediaPlayer(this);
                    QAudioOutput *audioOutput = new QAudioOutput(this);
                    player->setAudioOutput(audioOutput);
                    audioOutput->setVolume(1.0); // 设置音量为100%
                    player->setSource(QUrl("qrc:/musicBase/click_close.wav"));
                    player->play();

                    ui->regionName->setText(region->getName());
                    ui->populationNum->setText(QString::number(region->population));
                    ui->economyNum->setText(QString::number(region->economy));
                    ui->cityNum->setText(QString::number(region->citynum));
                    ui->factoryNum->setText(QString::number(region->factorynum));
                    ui->schoolNum->setText(QString::number(region->schoolnum));
                    ui->cattleNum->setText(QString::number(region->cattlenum));

                    ui->addSchoolButton->setText(QString::number(7000*(1+0.4*region->schoolnum)));
                    ui->addCityButton->setText(QString::number(7000*(1+0.4*region->citynum)));
                    ui->addFactoryButton->setText(QString::number(7000*(1+0.4*region->factorynum)));
                    ui->addCattleButton->setText(QString::number(7000*(1+0.4*region->factorynum)));
                    //断开旧链接，循环中防止重复连接
                    disconnect(ui->addSchoolButton, &QPushButton::clicked, this, nullptr);
                    disconnect(ui->addCityButton, &QPushButton::clicked, this, nullptr);
                    disconnect(ui->addFactoryButton, &QPushButton::clicked, this, nullptr);
                    disconnect(ui->addCattleButton, &QPushButton::clicked, this, nullptr);

                    // 连接信号和槽
                    connect(ui->addSchoolButton, &QPushButton::clicked, this, [=](){
                        if(playcountry->adm>=5)
                        {
                            playcountry->adm-=5;
                            ui->adm->setText(QString::number(playcountry->adm)+"+"+QString::number(playcountry->add_adm));
                            QMediaPlayer *player = new QMediaPlayer(this);
                            QAudioOutput *audioOutput = new QAudioOutput(this);
                            player->setAudioOutput(audioOutput);
                            audioOutput->setVolume(1.0);
                            player->setSource(QUrl("qrc:/musicBase/ui_production_line_ship_start.wav"));
                            player->play();

                            int cost=7000 * (1 + 0.4 * region->schoolnum);
                            region->schoolnum += 1;
                            // 重新设置按钮文本
                            this->playcountry->money-=cost;
                            ui->addSchoolButton->setText(QString::number(cost));
                            ui->schoolNum->setText(QString::number(region->schoolnum));
                            ui->money->setText(QString::number(playcountry->money)+"+"+QString::number(playcountry->allincome));
                        }

                    });

                    connect(ui->addCityButton, &QPushButton::clicked, this, [=](){
                        if(playcountry->adm>=5)
                        {
                            playcountry->adm-=5;
                            ui->adm->setText(QString::number(playcountry->adm)+"+"+QString::number(playcountry->add_adm));
                            QMediaPlayer *player = new QMediaPlayer(this);
                            QAudioOutput *audioOutput = new QAudioOutput(this);
                            player->setAudioOutput(audioOutput);
                            audioOutput->setVolume(1.0);
                            player->setSource(QUrl("qrc:/musicBase/ui_production_line_ship_start.wav"));
                            player->play();

                            int cost=7000 * (1 + 0.4 * region->citynum);
                            region->citynum += 1;
                            this->playcountry->money-=cost;
                            // 重新设置按钮文本
                            ui->addCityButton->setText(QString::number(cost));
                            ui->cityNum->setText(QString::number(region->citynum));
                            ui->money->setText(QString::number(playcountry->money)+"+"+QString::number(playcountry->allincome));
                        }


                    });

                    connect(ui->addFactoryButton, &QPushButton::clicked, this, [=](){
                        if(playcountry->adm>=5)
                        {
                            playcountry->adm-=5;
                            ui->adm->setText(QString::number(playcountry->adm)+"+"+QString::number(playcountry->add_adm));
                            QMediaPlayer *player = new QMediaPlayer(this);
                            QAudioOutput *audioOutput = new QAudioOutput(this);
                            player->setAudioOutput(audioOutput);
                            audioOutput->setVolume(1.0);
                            player->setSource(QUrl("qrc:/musicBase/ui_production_line_ship_start.wav"));
                            player->play();

                            int cost=7000 * (1 + 0.4 * region->factorynum);
                            region->factorynum += 1;
                            this->playcountry->money-=cost;
                            // 重新设置按钮文本
                            ui->addFactoryButton->setText(QString::number(cost));
                            ui->factoryNum->setText(QString::number(region->factorynum));
                            ui->money->setText(QString::number(playcountry->money)+"+"+QString::number(playcountry->allincome));

                        }

                    });
                    connect(ui->addCattleButton, &QPushButton::clicked, this, [=](){
                        if(playcountry->adm>=5)
                        {
                            playcountry->adm-=5;
                            ui->adm->setText(QString::number(playcountry->adm)+"+"+QString::number(playcountry->add_adm));
                            QMediaPlayer *player = new QMediaPlayer(this);
                            QAudioOutput *audioOutput = new QAudioOutput(this);
                            player->setAudioOutput(audioOutput);
                            audioOutput->setVolume(1.0);
                            player->setSource(QUrl("qrc:/musicBase/ui_production_line_ship_start.wav"));
                            player->play();

                            int cost=7000 * (1 + 0.4 * region->cattlenum);
                            region->cattlenum += 1;
                            this->playcountry->money-=cost;
                            // 重新设置按钮文本
                            ui->addCattleButton->setText(QString::number(cost));
                            ui->cattleNum->setText(QString::number(region->cattlenum));
                            ui->money->setText(QString::number(playcountry->money)+"+"+QString::number(playcountry->allincome));
                        }


                    });

                    if(ui->regionInfo->isVisible())
                    {
                        ui->regionInfo->hide();
                    }
                    else
                    {
                        ui->regionInfo->show();
                    }
                }
                if(country!=this->playcountry)
                {
                    int dipIndex = countries.indexOf(country); // 使用 indexOf 查找索引
                    ui->countryInfo->show();
                    ui->countryName->setText(country->getName());
                    ui->regionNum->setText(QString::number(country->regionNum));
                    if(playcountry->ally.contains(country))ui->warButton->hide();
                    else if(playcountry->recorderNum[dipIndex]>turnNum&&!playcountry->inWar.contains(country))
                    {
                        ui->warButton->hide();
                        ui->peaceButton->hide();
                    }
                    else if(playcountry->inWar.contains(country))
                    {
                        ui->allyButton->hide();
                        ui->warButton->hide();
                        if(playcountry->recorderNum[dipIndex]<turnNum)ui->peaceButton->show();
                        else ui->peaceButton->hide();
                    }
                    else
                    {
                        ui->warButton->show();
                        ui->allyButton->show();
                        ui->peaceButton->hide();
                    }

                    ui->dipRelation->setText(QString::number(playcountry->dipRelation[dipIndex]));
                    ui->dipState->setText(playcountry->dipState[dipIndex]);

                    connect(ui->warButton,&QPushButton::clicked, this,[=](){
                        if(playcountry->adm>=10)
                        {
                            playcountry->adm-=10;
                            ui->adm->setText(QString::number(playcountry->adm)+"+"+QString::number(playcountry->add_adm));

                            ui->countryInfo->hide();
                            QMediaPlayer *player = new QMediaPlayer(this);
                            QAudioOutput *audioOutput = new QAudioOutput(this);
                            player->setAudioOutput(audioOutput);
                            audioOutput->setVolume(1.0);
                            player->setSource(QUrl("qrc:/musicBase/start_game_02.wav"));
                            player->play();

                            if(!playcountry->inWar.contains(country))
                            {
                                playcountry->dipRelation[dipIndex]-=100;

                            }
                            ui->peaceButton->hide();
                            playcountry->recorderNum[dipIndex]=this->turnNum+10;

                            playcountry->inWar.append(country);
                            country->inWar.append(playcountry);
                            ui->dipRelation->setText(QString::number(playcountry->dipRelation[dipIndex]));
                            playcountry->dipState[dipIndex]="交战";
                            ui->dipState->setText(playcountry->dipState[dipIndex]);
                        }
                    });

                    connect(ui->improveButton,&QPushButton::clicked, this,[=](){
                        if(playcountry->adm>=25)
                        {
                            playcountry->adm-=25;
                            ui->adm->setText(QString::number(playcountry->adm)+"+"+QString::number(playcountry->add_adm));
                            tempTurn=turnNum+5;
                            currentCountry=country;
                        }

                    });
                    connect(ui->insultButton,&QPushButton::clicked, this,[=](){
                        if(playcountry->adm>=10)
                        {
                            playcountry->adm-=10;
                            ui->adm->setText(QString::number(playcountry->adm)+"+"+QString::number(playcountry->add_adm));
                            playcountry->updateDipRelation(-20,country);
                            ui->dipRelation->setText(QString::number(playcountry->dipRelation[dipIndex]));
                            if(playcountry->ally.contains(country))
                            {
                                for (int i = 0; i < playcountry->ally.size();i++ ) \
                                    {
                                        if (playcountry->ally[i] == country)
                                        {
                                            if(playcountry->ally.size()==1)playcountry->ally.clear();
                                            else
                                            {
                                                // 替换目标元素为最后一个元素
                                                Country *temp=playcountry->ally[i];
                                                playcountry->ally[i]=playcountry->ally.back();
                                                playcountry->ally.back()=temp;

                                                // 缩小数组大小
                                                playcountry->ally.pop_back();
                                                break;
                                            }

                                        }
                                    }
                            }
                        }
                    });
                    connect(ui->peaceButton,&QPushButton::clicked, this,[=](){

                        QMediaPlayer *player = new QMediaPlayer(this);
                        QAudioOutput *audioOutput = new QAudioOutput(this);
                        player->setAudioOutput(audioOutput);
                        audioOutput->setVolume(1.0);
                        player->setSource(QUrl("qrc:/musicBase/peace_conference_01.wav"));
                        player->play();
                        for (QCheckBox* checkBox : checkBoxList) {
                            disconnect(checkBox, nullptr, nullptr, nullptr);
                            ui->checkBoxGroupWidget->layout()->removeWidget(checkBox);
                            delete checkBox;
                        }
                        for (QLabel* label : labelList) {
                            ui->checkBoxGroupWidget->layout()->removeWidget(label);
                            delete label;
                        }
                        QLayout *oldLayout = ui->checkBoxGroupWidget->layout();
                        if (oldLayout) {
                            QLayoutItem *item;
                            while ((item = oldLayout->takeAt(0)) != nullptr) {
                                delete item;           // 删除布局项
                            }
                            delete oldLayout;          // 删除旧布局
                        }
                        // 清理 checkBoxList
                        checkBoxList.clear();
                        labelList.clear();

                        for(Region *region:playcountry->occupiedRegion)
                        {
                            if(country->giveRegions().contains(region))
                            {
                                warpoint+=region->needpoint;
                                if(region->army!=0)warpoint+=region->army/50;
                                else warpoint-=10;
                            }

                        }
                        for(Region *region:playcountry->giveRegions())
                        {
                            if(region->occupied==true)
                            {
                                warpoint-=region->needpoint;
                                if(region->army!=0)warpoint-=region->army/50;
                                else warpoint+=10;
                            }
                        }
                        ui->warPointLabel->setText(QString::number(warpoint));
                        // 遍历occupiedRegion列表
                        QVBoxLayout *vLayout = new QVBoxLayout(ui->checkBoxGroupWidget);
                        QList<int> tempIndex;
                        int tempSize=0;
                        for (int i = 0; i < playcountry->occupiedRegion.size(); ++i)
                        {
                            if(country->giveRegions().contains(playcountry->occupiedRegion[i]))
                            {
                                tempIndex.append(i);
                                QHBoxLayout *hLayout = new QHBoxLayout();
                                // 创建QLabel
                                QLabel *label = new QLabel("占领 " + playcountry->occupiedRegion[i]->getName(), ui->checkBoxGroupWidget);
                                hLayout->addWidget(label);

                                // 创建QRadioButton
                                QCheckBox *checkBox = new QCheckBox(QString::number(playcountry->occupiedRegion[i]->needpoint), ui->checkBoxGroupWidget);
                                hLayout->addWidget(checkBox);
                                vLayout->addLayout(hLayout);

                                checkBoxList.append(checkBox); // 将QCheckBox添加到列表中
                                labelList.append(label);
                            }

                        }
                        tempSize=tempIndex.size();
                        for (int i = 0; i < country->occupiedRegion.size(); ++i) {
                            if(playcountry->giveRegions().contains(country->occupiedRegion[i]))
                            {
                                tempIndex.append(i);
                                QHBoxLayout *hLayout = new QHBoxLayout();
                                // 创建QLabel
                                QLabel *label = new QLabel("割让 " + country->occupiedRegion[i]->getName(), ui->checkBoxGroupWidget);
                                hLayout->addWidget(label);

                                // 创建QRadioButton
                                QCheckBox *checkBox = new QCheckBox(QString::number(country->occupiedRegion[i]->needpoint), ui->checkBoxGroupWidget);
                                hLayout->addWidget(checkBox);
                                vLayout->addLayout(hLayout);

                                checkBoxList.append(checkBox); // 将QCheckBox添加到列表中
                                labelList.append(label);
                            }
                        }
                        QHBoxLayout *hLayout = new QHBoxLayout();
                        QLabel *label = new QLabel("要求战争赔款", ui->checkBoxGroupWidget);
                        QCheckBox *checkBox = new QCheckBox(QString::number(country->allincome/50), ui->checkBoxGroupWidget);
                        hLayout->addWidget(label);
                        labelList.append(label);
                        checkBoxList.append(checkBox); // 将QCheckBox添加到列表中
                        hLayout->addWidget(checkBox);
                        vLayout->addLayout(hLayout);
                        QHBoxLayout *hLayout2 = new QHBoxLayout();
                        QLabel *label2 = new QLabel("要求成为附庸", ui->checkBoxGroupWidget);
                        QCheckBox *checkBox2 = new QCheckBox(QString::number(country->allpopulation()/2000000+country->alleconomy()/500), ui->checkBoxGroupWidget);
                        hLayout2->addWidget(label2);
                        labelList.append(label2);
                        checkBoxList.append(checkBox2); // 将QCheckBox添加到列表中
                        hLayout2->addWidget(checkBox2);
                        vLayout->addLayout(hLayout2);

                        // 设置和平小部件的布局
                        ui->checkBoxGroupWidget->setLayout(vLayout);
                        // 遍历存储的QCheckBox，获取勾选状态
                        for (int i = 0; i < checkBoxList.size(); ++i) {
                            connect(checkBoxList[i], &QCheckBox::checkStateChanged, this, [this, i,country,tempIndex,tempSize](Qt::CheckState state){
                                if(i==checkBoxList.size()-2)
                                {
                                    if (state == Qt::Checked){
                                        warpoint-=country->allincome/50;
                                        ui->warPointLabel->setText(QString::number(warpoint));
                                        if(warpoint<0)ui->requestButton->hide();
                                        else ui->requestButton->show();
                                    }
                                    else if (state == Qt::Unchecked) {
                                        warpoint+=country->allincome/50;
                                        ui->warPointLabel->setText(QString::number(warpoint));
                                        if(warpoint<0)ui->requestButton->hide();
                                        else ui->requestButton->show();
                                    }
                                }
                                else if(i==checkBoxList.size()-1)
                                {
                                    if (state == Qt::Checked){
                                        warpoint-=country->allpopulation()/2000000+country->alleconomy()/500;
                                        ui->warPointLabel->setText(QString::number(warpoint));
                                        if(warpoint<0)ui->requestButton->hide();
                                        else ui->requestButton->show();
                                    }
                                    else if (state == Qt::Unchecked) {
                                        warpoint-=country->allpopulation()/2000000+country->alleconomy()/500;
                                        ui->warPointLabel->setText(QString::number(warpoint));
                                        if(warpoint<0)ui->requestButton->hide();
                                        else ui->requestButton->show();
                                    }
                                }
                                else if(i < tempSize)
                                {
                                    if (state == Qt::Checked){
                                        warpoint-=playcountry->occupiedRegion[tempIndex[i]]->needpoint;
                                        ui->warPointLabel->setText(QString::number(warpoint));
                                        if(warpoint<0)ui->requestButton->hide();
                                        else ui->requestButton->show();
                                    }
                                    else if (state == Qt::Unchecked) {
                                        warpoint+=playcountry->occupiedRegion[tempIndex[i]]->needpoint;
                                        ui->warPointLabel->setText(QString::number(warpoint));
                                        if(warpoint<0)ui->requestButton->hide();
                                        else ui->requestButton->show();
                                    }
                                }
                                else
                                {
                                    if (state == Qt::Checked){
                                        warpoint+=country->occupiedRegion[tempIndex[i]]->needpoint;
                                        ui->warPointLabel->setText(QString::number(warpoint));
                                        if(warpoint<0)ui->requestButton->hide();
                                        else ui->requestButton->show();
                                    }
                                    else if (state == Qt::Unchecked) {
                                        warpoint-=country->occupiedRegion[tempIndex[i]]->needpoint;
                                        ui->warPointLabel->setText(QString::number(warpoint));
                                        if(warpoint<0)ui->requestButton->hide();
                                        else ui->requestButton->show();
                                    }
                                }
                            });
                            ui->peaceWidget->show();
                        }

                        connect(ui->peaceWidgetQuitButton,&QPushButton::clicked, this,[=](){
                            ui->peaceWidget->hide();
                            warpoint=0;
                            disconnect(ui->peaceWidgetQuitButton,&QPushButton::clicked,nullptr,nullptr);

                        });
                        connect(ui->requestButton,&QPushButton::clicked, this,[=](){
                            if(playcountry->adm>=10)
                            {
                                playcountry->adm-=10;
                                ui->adm->setText(QString::number(playcountry->adm)+"+"+QString::number(playcountry->add_adm));
                                playcountry->dipState[dipIndex]="和平对等";
                                ui->dipState->setText(playcountry->dipState[dipIndex]);
                                for (int i = 0; i < checkBoxList.size(); ++i) {
                                    if(i==checkBoxList.size()-2)
                                    {
                                        if (checkBoxList[i]->isChecked())
                                        {
                                            playcountry->money+=country->alleconomy()/200;
                                            country->money-=country->alleconomy()/200;
                                        }
                                    }
                                    else if(i==checkBoxList.size()-1)
                                    {
                                        if (checkBoxList[i]->isChecked())
                                        {
                                            playcountry->dipState[dipIndex]="附庸";
                                            ui->dipState->setText(playcountry->dipState[dipIndex]);


                                        }
                                    }
                                    else if(i < tempSize)
                                    {
                                        if (checkBoxList[i]->isChecked())
                                        {
                                            playcountry->addNewRegion(playcountry->occupiedRegion[tempIndex[i]]);
                                            country->removeRegion(playcountry->occupiedRegion[tempIndex[i]]);
                                            country->regionNum--;

                                        }
                                        else playcountry->occupiedRegion[tempIndex[i]]->occupied=false;
                                    }
                                    else
                                    {
                                        if (checkBoxList[i]->isChecked())
                                        {
                                            country->addNewRegion(country->occupiedRegion[tempIndex[i]]);
                                            playcountry->removeRegion(country->occupiedRegion[tempIndex[i]]);
                                            playcountry->regionNum--;

                                        }
                                        else country->occupiedRegion[tempIndex[i]]->occupied=false;
                                    }

                                }
                                playcountry->inWar.removeAll(country);
                                country->inWar.removeAll(playcountry);
                                for (int i = 0; i < playcountry->occupiedRegion.size(); ++i)
                                {
                                    if(country->giveRegions().contains(playcountry->occupiedRegion[i]))
                                    {
                                        playcountry->occupiedRegion[i]->setStripeVisibility(false);
                                        Region *temp=playcountry->occupiedRegion[i];
                                        playcountry->occupiedRegion[i]=playcountry->occupiedRegion.back();
                                        playcountry->occupiedRegion.back()=temp;
                                        playcountry->occupiedRegion.pop_back();
                                        i--;
                                    }
                                }
                                for (int i = 0; i < country->occupiedRegion.size(); ++i)
                                {
                                    if(playcountry->giveRegions().contains(country->occupiedRegion[i]))
                                    {
                                        country->occupiedRegion[i]->setStripeVisibility(false);
                                        Region *temp=country->occupiedRegion[i];
                                        country->occupiedRegion[i]=country->occupiedRegion.back();
                                        country->occupiedRegion.back()=temp;
                                        country->occupiedRegion.pop_back();
                                        i--;
                                    }
                                }
                                ui->peaceWidget->hide();
                                // 重置 warpoint
                                warpoint = 0;
                                playcountry->recorderNum[dipIndex]=turnNum+10;

                                disconnect(ui->peaceButton,&QPushButton::clicked,nullptr,nullptr);
                                disconnect(ui->peaceWidgetQuitButton,&QPushButton::clicked,nullptr,nullptr);
                                disconnect(ui->requestButton,&QPushButton::clicked,nullptr,nullptr);
                            }
                        });

                    });
                    connect(ui->allyButton,&QPushButton::clicked, this,[=](){
                        if(playcountry->adm<10)
                        {
                            playcountry->adm-=10;
                            ui->adm->setText(QString::number(playcountry->adm)+"+"+QString::number(playcountry->add_adm));

                            if(playcountry->dipRelation[dipIndex]>=50)
                            {
                                playcountry->ally.append(country);
                                playcountry->dipState[dipIndex]="同盟";
                            }
                        }

                    });
                    connect(ui->endAllyButton,&QPushButton::clicked, this,[=](){
                        if(playcountry->adm>=10)
                        {
                            playcountry->adm-=10;
                            ui->adm->setText(QString::number(playcountry->adm)+"+"+QString::number(playcountry->add_adm));

                            if(playcountry->ally.contains(country))
                            {
                                for (int i = 0; i < playcountry->ally.size();i++ ) \
                                    {
                                        if (playcountry->ally[i] == country)
                                        { // 检查是否是需要删除的元素
                                            if(playcountry->ally.size()==1)playcountry->ally.clear();
                                            else
                                            {
                                                // 替换目标元素为最后一个元素
                                                Country *temp=playcountry->ally[i];
                                                playcountry->ally[i]=playcountry->ally.back();
                                                playcountry->ally.back()=temp;

                                                // 缩小数组大小
                                                playcountry->ally.pop_back();
                                                break;
                                            }

                                        }
                                    }
                                playcountry->dipState[dipIndex]="和平对等";
                            }
                            for(Region *region:country->giveRegions())
                            {
                                region->armyLabel->hide();

                            }
                        }

                    });
                    connect(ui->countryInfoQuitButton,&QPushButton::clicked, this,[=](){
                        ui->countryInfo->hide();
                        QMediaPlayer *player = new QMediaPlayer(this);
                        QAudioOutput *audioOutput = new QAudioOutput(this);
                        player->setAudioOutput(audioOutput);
                        audioOutput->setVolume(1.0); // 设置音量为100%
                        player->setSource(QUrl("qrc:/musicBase/click_close.wav"));
                        player->play();
                        disconnect(ui->warButton,&QPushButton::clicked, nullptr,nullptr);
                        disconnect(ui->insultButton,&QPushButton::clicked, nullptr,nullptr);
                        disconnect(ui->improveButton,&QPushButton::clicked, nullptr,nullptr);
                        disconnect(ui->peaceButton,&QPushButton::clicked, nullptr,nullptr);
                        disconnect(ui->endAllyButton,&QPushButton::clicked, nullptr,nullptr);
                        disconnect(ui->allyButton,&QPushButton::clicked, nullptr,nullptr);
                        disconnect(ui->countryInfoQuitButton,&QPushButton::clicked, nullptr,nullptr);

                    });


                }


            });
        }
    }

    disconnect(ui->populationSpinBox, &QSpinBox::valueChanged, nullptr, nullptr);
    disconnect(ui->economySpinBox, &QSpinBox::valueChanged, nullptr, nullptr);
    disconnect(ui->admSpinBox, &QSpinBox::valueChanged, nullptr, nullptr);
    disconnect(ui->armySpinBox, &QSpinBox::valueChanged, nullptr, nullptr);
    disconnect(ui->techSpinBox, &QSpinBox::valueChanged, nullptr, nullptr);

    ui->populationSpinBox->setRange(ui->populationSpinBox->value(), ui->populationSpinBox->value()+playcountry->unusedTech);
    ui->economySpinBox->setRange(ui->economySpinBox->value(), ui->economySpinBox->value()+playcountry->unusedTech);
    ui->admSpinBox->setRange(ui->admSpinBox->value(), ui->admSpinBox->value()+playcountry->unusedTech);
    ui->armySpinBox->setRange(ui->armySpinBox->value(), ui->armySpinBox->value()+playcountry->unusedTech);
    ui->techSpinBox->setRange(ui->techSpinBox->value(), ui->techSpinBox->value()+playcountry->unusedTech);


    ui->techLabel_2->setText(QString::number(playcountry->tech));
    ui->unusedtechLabel->setText(QString::number(playcountry->unusedTech));
    connect(ui->populationSpinBox,&QSpinBox::valueChanged,this,[=](){
        playcountry->unusedTech--;
        ui->populationSpinBox->setRange(ui->populationSpinBox->value(), ui->populationSpinBox->value()+playcountry->unusedTech);
        ui->economySpinBox->setRange(ui->economySpinBox->value(), ui->economySpinBox->value()+playcountry->unusedTech);
        ui->admSpinBox->setRange(ui->admSpinBox->value(), ui->admSpinBox->value()+playcountry->unusedTech);
        ui->armySpinBox->setRange(ui->armySpinBox->value(), ui->armySpinBox->value()+playcountry->unusedTech);
        ui->techSpinBox->setRange(ui->techSpinBox->value(), ui->techSpinBox->value()+playcountry->unusedTech);

        ui->unusedtechLabel->setText(QString::number(playcountry->unusedTech));
        for(Region*region:playcountry->giveRegions())
        {
            region->population_percent=region->population_percent+ui->populationSpinBox->value()*0.00015;
        }
    });
    connect(ui->economySpinBox,&QSpinBox::valueChanged,this,[=](){
        playcountry->unusedTech--;
        ui->populationSpinBox->setRange(ui->populationSpinBox->value(), ui->populationSpinBox->value()+playcountry->unusedTech);
        ui->economySpinBox->setRange(ui->economySpinBox->value(), ui->economySpinBox->value()+playcountry->unusedTech);
        ui->admSpinBox->setRange(ui->admSpinBox->value(), ui->admSpinBox->value()+playcountry->unusedTech);
        ui->armySpinBox->setRange(ui->armySpinBox->value(), ui->armySpinBox->value()+playcountry->unusedTech);
        ui->techSpinBox->setRange(ui->techSpinBox->value(), ui->techSpinBox->value()+playcountry->unusedTech);

        ui->unusedtechLabel->setText(QString::number(playcountry->unusedTech));
        for(Region*region:playcountry->giveRegions())
        {
            region->economy_percent=region->economy_percent+ui->populationSpinBox->value()*0.0001;
        }
    });
    connect(ui->admSpinBox,&QSpinBox::valueChanged,this,[=](){
        playcountry->unusedTech--;
        ui->populationSpinBox->setRange(ui->populationSpinBox->value(), ui->populationSpinBox->value()+playcountry->unusedTech);
        ui->economySpinBox->setRange(ui->economySpinBox->value(), ui->economySpinBox->value()+playcountry->unusedTech);
        ui->admSpinBox->setRange(ui->admSpinBox->value(), ui->admSpinBox->value()+playcountry->unusedTech);
        ui->armySpinBox->setRange(ui->armySpinBox->value(), ui->armySpinBox->value()+playcountry->unusedTech);
        ui->techSpinBox->setRange(ui->techSpinBox->value(), ui->techSpinBox->value()+playcountry->unusedTech);

        ui->unusedtechLabel->setText(QString::number(playcountry->unusedTech));

        playcountry->add_adm=playcountry->add_adm+ui->populationSpinBox->value();
    });
    connect(ui->armySpinBox,&QSpinBox::valueChanged,this,[=](){
        playcountry->unusedTech--;
        ui->populationSpinBox->setRange(ui->populationSpinBox->value(), ui->populationSpinBox->value()+playcountry->unusedTech);
        ui->economySpinBox->setRange(ui->economySpinBox->value(), ui->economySpinBox->value()+playcountry->unusedTech);
        ui->admSpinBox->setRange(ui->admSpinBox->value(), ui->admSpinBox->value()+playcountry->unusedTech);
        ui->armySpinBox->setRange(ui->armySpinBox->value(), ui->armySpinBox->value()+playcountry->unusedTech);
        ui->techSpinBox->setRange(ui->techSpinBox->value(), ui->techSpinBox->value()+playcountry->unusedTech);

        ui->unusedtechLabel->setText(QString::number(playcountry->unusedTech));

        playcountry->armycost=playcountry->armycost-ui->populationSpinBox->value()*0.05;

    });
    connect(ui->techSpinBox,&QSpinBox::valueChanged,this,[=](){
        playcountry->unusedTech--;
        ui->populationSpinBox->setRange(ui->populationSpinBox->value(), ui->populationSpinBox->value()+playcountry->unusedTech);
        ui->economySpinBox->setRange(ui->economySpinBox->value(), ui->economySpinBox->value()+playcountry->unusedTech);
        ui->admSpinBox->setRange(ui->admSpinBox->value(), ui->admSpinBox->value()+playcountry->unusedTech);
        ui->armySpinBox->setRange(ui->armySpinBox->value(), ui->armySpinBox->value()+playcountry->unusedTech);
        ui->techSpinBox->setRange(ui->techSpinBox->value(), ui->techSpinBox->value()+playcountry->unusedTech);

        ui->unusedtechLabel->setText(QString::number(playcountry->unusedTech));

        playcountry->tech_percent=playcountry->tech_percent+ui->populationSpinBox->value()*0.0002;

    });
}

playerwidget::~playerwidget()
{
    delete ui;
}
