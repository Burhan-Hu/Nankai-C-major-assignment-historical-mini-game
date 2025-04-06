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

    ui->groupBox->setTitle(playcountry->name+"基本情况：");
    ui->money->setText(QString::number(playcountry->money)+"+"+QString::number(playcountry->allincome));
    ui->adm->setText(QString::number(playcountry->adm)+"+"+QString::number(playcountry->add_adm));


    connect(ui->comboBox, &QComboBox::currentIndexChanged, this,&playerwidget::comboIndexChanged);

    ui->peaceWidget->hide();
    ui->InfoWidget->hide();
    ui->armyWidget->hide();
    ui->armySlider->hide();
    ui->InfoWidget->setStyleSheet("QWidget { background-color: rgba(255, 255, 255, 128); }");
    connect(ui->infoWidgetButton,&QPushButton::clicked,this,[=](){if(ui->InfoWidget->isHidden())ui->InfoWidget->show();else {ui->InfoWidget->hide();  ui->techWidget->hide();}});
    connect(ui->quitButton,&QPushButton::clicked,this,[=](){QApplication::exit(0);});


    ui->populationpercentLabel->setText(QString::number(playcountry->populationPercent()));
    ui->economypercentLabel->setText(QString::number(playcountry->economyPercent()));
    ui->techLabel->setText(QString::number(playcountry->techPercent()));

    ui->populationSlider->setMaxNum(playcountry->allpopulation()/10000);
    ui->economySlider->setMaxNum(playcountry->alleconomy()/20);
    ui->techSlider->setMaxNum(playcountry->techPercent()*playcountry->alleconomy());

    connect(ui->populationSlider, &unislider::sliderValueChanged, playcountry, &Country::populationSliderValueChanged);
    connect(ui->economySlider, &unislider::sliderValueChanged, playcountry, &Country::economySliderValueChanged);
    connect(ui->techSlider, &unislider::sliderValueChanged, playcountry, &Country::techSliderValueChanged);



    playcountry->updateArmy();


    // 获取提升后的 QChartView
    chartView = ui->chart;

    // 创建 QChart 对象
    QChart* chart = new QChart();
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
    connect(ui->chartButton1, &QPushButton::clicked, [=](){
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
            axisX->append(country->name);           // 添加分类轴标签
        }
        axisY->setRange(0,sortedCountries[0]->allpopulation());

        // 添加人口总量排名数据
        populationSeries->append(populationSet);
        chart->addSeries(populationSeries);
        populationSeries->attachAxis(axisX);
        populationSeries->attachAxis(axisY);

    });
    connect(ui->chartButton2, &QPushButton::clicked, [=](){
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
            axisX->append(country->name);           // 添加分类轴标签
        }
        axisY->setRange(0,sortedCountries[0]->alleconomy());

        // 添加经济总量排名数据
        economySeries->append(economySet);
        chart->addSeries(economySeries);
        populationSeries->attachAxis(axisX);
        populationSeries->attachAxis(axisY);
    });

    connect(ui->chartButton3, &QPushButton::clicked, [=](){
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
            axisX->append(country->name);           // 添加分类轴标签
        }
        axisY->setRange(0,sortedCountries[0]->tech);

        // 添加经济总量排名数据
        techSeries->append(techSet);
        chart->addSeries(techSeries);
        populationSeries->attachAxis(axisX);
        populationSeries->attachAxis(axisY);

    });
    connect(ui->chartButton4, &QPushButton::clicked, [=](){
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
            axisX->append(country->name);           // 添加分类轴标签
        }
        axisY->setRange(0,sortedCountries[0]->comprehension());

        // 添加经济总量排名数据
        comprehensionSeries->append(comprehensionSet);
        chart->addSeries(comprehensionSeries);
        populationSeries->attachAxis(axisX);
        populationSeries->attachAxis(axisY);
 });

    //国家外交窗口
    ui->countryInfo->hide();
    //地块信息窗口
    ui->regionInfo->hide();
    for (Country* country : countries) {

        QList<Region *> regions=country->giveRegions();
        for(Region *region:regions)
        {
            connect(region,&Region::leftClicked,this,[=](){
                if(isMovingArmy==true&&region!=currentRegion&&currentRegion->adjacentRegions.contains(region))
                {
                    ui->armySlider->show();
                    ui->armySlider->setMaxNum(currentRegion->army);
                    if(isMovingArmy==true&&((this->playcountry->inWar.contains(country)&&region->occupied==false)||(country==this->playcountry&&region->occupied==true))&&!this->playcountry->occupiedRegion.contains(region))
                    {connect(ui->armySlider, &unislider::sliderValueChanged,currentRegion, [this,playcountry,country,region](int num){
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
                            }

                            ui->armyWidget->hide();
                        });
                    }
                    else if(isMovingArmy==true&&((country==this->playcountry&&region->occupied==false)||this->playcountry->occupiedRegion.contains(region)))
                    {connect(ui->armySlider, &unislider::sliderValueChanged,currentRegion, [this,playcountry,country,region](int num){
                            sourceRegion.append(currentRegion);
                            targetRegion.append(region);
                            moveArmyNum.append(num);
                            currentRegion->addArmy(-num);
                            ui->armySlider->hide();
                            if(ui->armySlider->isHidden())
                            {
                                disconnect(ui->armySlider, &unislider::sliderValueChanged, nullptr, nullptr);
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
                        ui->armySlider->setMaxNum(region->population*0.0002);
                        connect(ui->ESCButton,&QPushButton::clicked,[=](){
                            ui->armySlider->hide();
                            disconnect(ui->armySlider, &unislider::sliderValueChanged,region,nullptr);
                        });

                        connect(ui->armySlider, &unislider::sliderValueChanged,region , [=](int num){

                            region->addArmy(num);
                            region->population-=num*5/2;
                            region->economy-=(num/(2*region->population*0.0002))*region->economy*0.01;
                            region->showArmy();
                            playcountry->money-=num*2;
                            ui->money->setText(QString::number(playcountry->money)+"+"+QString::number(playcountry->allincome));
                            region->added=true;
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
                        connect(ui->ESCButton,&QPushButton::clicked,[=](){
                            ui->armySlider->hide();
                            disconnect(ui->armySlider, &unislider::sliderValueChanged,region,nullptr);
                        });
                        connect(ui->armySlider, &unislider::sliderValueChanged,region , [=](int num){

                            region->addArmy(-num);
                            region->showArmy();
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
                        isMovingArmy = true;
                        ui->armyWidget->hide();
                        disconnect(ui->addarmyButton, &QPushButton::clicked, currentRegion, nullptr);
                        disconnect(ui->reducearmyButton, &QPushButton::clicked, currentRegion, nullptr);
                        currentRegion=region;
                        // 可以在这里隐藏一些不必要的 UI 元素，或者显示提示信息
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

                            ui->regionName->setText(region->regionname);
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
                                region->schoolnum += 1;
                                int cost=7000 * (1 + 0.4 * region->schoolnum);
                                // 重新设置按钮文本
                                this->playcountry->money-=cost;
                                ui->addSchoolButton->setText(QString::number(cost));
                                ui->schoolNum->setText(QString::number(region->schoolnum));
                                ui->money->setText(QString::number(playcountry->money)+"+"+QString::number(playcountry->allincome));


                            });

                            connect(ui->addCityButton, &QPushButton::clicked, this, [=](){
                                region->citynum += 1;
                                int cost=7000 * (1 + 0.4 * region->citynum);
                                this->playcountry->money-=cost;
                                // 重新设置按钮文本
                                ui->addCityButton->setText(QString::number(cost));
                                ui->cityNum->setText(QString::number(region->citynum));
                                ui->money->setText(QString::number(playcountry->money)+"+"+QString::number(playcountry->allincome));

                            });

                            connect(ui->addFactoryButton, &QPushButton::clicked, this, [=](){
                                region->factorynum += 1;
                                int cost=7000 * (1 + 0.4 * region->factorynum);
                                this->playcountry->money-=cost;
                                // 重新设置按钮文本
                                ui->addFactoryButton->setText(QString::number(cost));
                                ui->factoryNum->setText(QString::number(region->factorynum));
                                ui->money->setText(QString::number(playcountry->money)+"+"+QString::number(playcountry->allincome));

                            });
                            connect(ui->addCattleButton, &QPushButton::clicked, this, [=](){
                                region->cattlenum += 1;
                                int cost=7000 * (1 + 0.4 * region->cattlenum);
                                this->playcountry->money-=cost;
                                // 重新设置按钮文本
                                ui->addCattleButton->setText(QString::number(cost));
                                ui->cattleNum->setText(QString::number(region->cattlenum));
                                ui->money->setText(QString::number(playcountry->money)+"+"+QString::number(playcountry->allincome));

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

                            ui->countryName->setText(country->name);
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
                                qDebug()<<country->name;

                            });

                            connect(ui->improveButton,&QPushButton::clicked, this,[=](){
                                tempTurn=turnNum+5;
                                currentCountry=country;

                            });
                            connect(ui->insultButton,&QPushButton::clicked, this,[=](){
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
                                    playcountry->ally.append(country);
                                }
                                playcountry->dipState[dipIndex]="同盟";

                            });
                            connect(ui->endAllyButton,&QPushButton::clicked, this,[=](){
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
                                }
                                for(Region *region:country->giveRegions())
                                {
                                    region->armyLabel->hide();

                                }
                                playcountry->dipState[dipIndex]="和平对等";

                            });
                            connect(ui->countryInfoQuitButton,&QPushButton::clicked, this,[=](){

                                ui->countryInfo->hide();
                                disconnect(ui->warButton,&QPushButton::clicked, nullptr,nullptr);
                                disconnect(ui->insultButton,&QPushButton::clicked, nullptr,nullptr);
                                disconnect(ui->improveButton,&QPushButton::clicked, nullptr,nullptr);
                                disconnect(ui->peaceButton,&QPushButton::clicked, nullptr,nullptr);
                                disconnect(ui->endAllyButton,&QPushButton::clicked, nullptr,nullptr);
                                disconnect(ui->allyButton,&QPushButton::clicked, nullptr,nullptr);


                            });


                        }


                    });
        }
    }

    ui->techWidget->hide();
    connect(ui->techWidgetQuitButton, &QPushButton::clicked, this,[=](){ui->techWidget->hide();});
    connect(ui->techWidgetLinkButton, &QCommandLinkButton::clicked, this,[=](){ui->techWidget->show();});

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
        ui->turnNumLabel->setText(QString("回合数：%1").arg(turnNum));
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
    }
    playcountry->add_adm=50+ui->admSpinBox->value();
    playcountry->armycost=2-ui->armySpinBox->value()*0.05;
    playcountry->tech_percent=0.02+ui->techSpinBox->value()*0.002;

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


    for (Country* country : countries) {
        country->updateRegions();
        country->updateAllIncome();
        country->updateMoney();
        country->updateTech();
        country->updateAdm();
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

    int size = std::min({sourceRegion.size(), targetRegion.size(), moveArmyNum.size()});
    for (int i = 0; i < size; ++i) {
        if(!playcountry->occupiedRegion.contains(targetRegion[i])&&!playcountry->giveRegions().contains(targetRegion[i])||(playcountry->giveRegions().contains(targetRegion[i])&&targetRegion[i]->occupied==true))
        {
            playcountry->war(sourceRegion[i],targetRegion[i],moveArmyNum[i]);
            sourceRegion[i]->showArmy();
            targetRegion[i]->showArmy();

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

    for(Country *country:countries)
    {
        for(Region *region : country->occupiedRegion)
        {
            if(playcountry!=country&&playcountry->giveRegions().contains(region))
            {
                region->armyLabel->setDefaultTextColor(Qt::red);
            }
            if(country->giveRegions().contains(region))
            {
                qDebug()<<country->occupiedRegion[0]->regionname;
                country->occupiedRegion.removeAll(region);
                region->occupied=false;
                qDebug()<<region->regionname<<"重载";
                region->setStripeVisibility(false);
            }

        }

        if(country!=nullptr&&playcountry->ally.contains(country))
        {
            for (Region* region : country->giveRegions()) {
                region->armyLabel->setDefaultTextColor(Qt::green);
            }
        }
        country->updateArmy();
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

    for (Country* country : countries)
    {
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
    for (Country* country : countries)
    {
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
}
void playerwidget::economyView()
{
    int maxeconomy=0;
    int mineconomy=0;

    for (Country* country : countries)
    {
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
    for (Country* country : countries)
    {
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
}
void playerwidget::regionView()
{
    for (Country* country : countries)
    {
        country->setColor(country->color);

    }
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
    for (Country* country : countries) {

        QList<Region *> regions=country->giveRegions();

        for(Region *region:regions)
        {
            disconnect(region,&Region::leftClicked,nullptr,nullptr);
            disconnect(ui->armySlider, &unislider::sliderValueChanged, nullptr, nullptr);
            disconnect(region,&Region::rightClicked, nullptr,nullptr);
        }
    }

    for (Country* country : countries) {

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
                            country->adm-=5;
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
                            }

                            ui->armyWidget->hide();
                        });
                    }
                    else if(isMovingArmy==true&&((country==this->playcountry&&region->occupied==false)||this->playcountry->occupiedRegion.contains(region)))
                    {connect(ui->armySlider, &unislider::sliderValueChanged,currentRegion, [this,country,region](int num){
                            country->adm-=5;
                            sourceRegion.append(currentRegion);
                            targetRegion.append(region);
                            moveArmyNum.append(num);
                            currentRegion->addArmy(-num);
                            ui->armySlider->hide();
                            if(ui->armySlider->isHidden())
                            {
                                disconnect(ui->armySlider, &unislider::sliderValueChanged, nullptr, nullptr);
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
                        country->adm-=5;
                        ui->armySlider->show();
                        ui->armySlider->setMaxNum(region->population*0.0002);
                        connect(ui->ESCButton,&QPushButton::clicked,[=](){
                            ui->armySlider->hide();
                            disconnect(ui->armySlider, &unislider::sliderValueChanged,region,nullptr);
                        });

                        connect(ui->armySlider, &unislider::sliderValueChanged,region , [=](int num){

                            region->addArmy(num);
                            region->population-=num*5/2;
                            region->economy-=(num/(2*region->population*0.0002))*region->economy*0.01;
                            region->showArmy();
                            playcountry->money-=num*2;
                            ui->money->setText(QString::number(playcountry->money)+"+"+QString::number(playcountry->allincome));
                            region->added=true;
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
                        connect(ui->ESCButton,&QPushButton::clicked,[=](){
                            ui->armySlider->hide();
                            disconnect(ui->armySlider, &unislider::sliderValueChanged,region,nullptr);
                        });
                        connect(ui->armySlider, &unislider::sliderValueChanged,region , [=](int num){

                            region->addArmy(-num);
                            region->showArmy();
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
                        isMovingArmy = true;
                        ui->armyWidget->hide();
                        disconnect(ui->addarmyButton, &QPushButton::clicked, currentRegion, nullptr);
                        disconnect(ui->reducearmyButton, &QPushButton::clicked, currentRegion, nullptr);
                        currentRegion=region;
                        // 可以在这里隐藏一些不必要的 UI 元素，或者显示提示信息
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

                    ui->regionName->setText(region->regionname);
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
                        region->schoolnum += 1;
                        int cost=7000 * (1 + 0.4 * region->schoolnum);
                        // 重新设置按钮文本
                        this->playcountry->money-=cost;
                        ui->addSchoolButton->setText(QString::number(cost));
                        ui->schoolNum->setText(QString::number(region->schoolnum));
                        ui->money->setText(QString::number(playcountry->money)+"+"+QString::number(playcountry->allincome));


                    });

                    connect(ui->addCityButton, &QPushButton::clicked, this, [=](){
                        region->citynum += 1;
                        int cost=7000 * (1 + 0.4 * region->citynum);
                        this->playcountry->money-=cost;
                        // 重新设置按钮文本
                        ui->addCityButton->setText(QString::number(cost));
                        ui->cityNum->setText(QString::number(region->citynum));
                        ui->money->setText(QString::number(playcountry->money)+"+"+QString::number(playcountry->allincome));

                    });

                    connect(ui->addFactoryButton, &QPushButton::clicked, this, [=](){
                        region->factorynum += 1;
                        int cost=7000 * (1 + 0.4 * region->factorynum);
                        this->playcountry->money-=cost;
                        // 重新设置按钮文本
                        ui->addFactoryButton->setText(QString::number(cost));
                        ui->factoryNum->setText(QString::number(region->factorynum));
                        ui->money->setText(QString::number(playcountry->money)+"+"+QString::number(playcountry->allincome));

                    });
                    connect(ui->addCattleButton, &QPushButton::clicked, this, [=](){
                        region->cattlenum += 1;
                        int cost=7000 * (1 + 0.4 * region->cattlenum);
                        this->playcountry->money-=cost;
                        // 重新设置按钮文本
                        ui->addCattleButton->setText(QString::number(cost));
                        ui->cattleNum->setText(QString::number(region->cattlenum));
                        ui->money->setText(QString::number(playcountry->money)+"+"+QString::number(playcountry->allincome));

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

                    ui->countryName->setText(country->name);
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
                        qDebug()<<country->name;

                    });

                    connect(ui->improveButton,&QPushButton::clicked, this,[=](){
                        tempTurn=turnNum+5;
                        currentCountry=country;

                    });
                    connect(ui->insultButton,&QPushButton::clicked, this,[=](){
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
                    connect(ui->peaceButton,&QPushButton::clicked, this,[=](){

                        for (QCheckBox* checkBox : checkBoxList) {
                            disconnect(checkBox, nullptr, nullptr, nullptr);
                            ui->peaceWidget->layout()->removeWidget(checkBox);
                            delete checkBox;
                        }
                        for (QLabel* label : labelList) {
                            ui->peaceWidget->layout()->removeWidget(label);
                            delete label;
                        }
                        QLayout *oldLayout = ui->peaceWidget->layout();
                        if (oldLayout) {
                            QLayoutItem *item;
                            while ((item = oldLayout->takeAt(0)) != nullptr) {
                                delete item;           // 删除布局项
                            }
                            delete oldLayout;          // 删除旧布局
                        }


                        // 清空和平小部件的布局
                        ui->peaceWidget->setLayout(nullptr);

                        // 清理 checkBoxList
                        checkBoxList.clear();
                        labelList.clear();

                        for(Region *region:playcountry->occupiedRegion)
                        {
                            warpoint+=region->needpoint;
                            if(region->army!=0)warpoint+=region->army/50;
                            else warpoint-=10;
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
                        QVBoxLayout *vLayout = new QVBoxLayout(ui->peaceWidget);

                        for (int i = 0; i < playcountry->occupiedRegion.size(); ++i) {

                            QHBoxLayout *hLayout = new QHBoxLayout();
                            // 创建QLabel
                            QLabel *label = new QLabel("占领 " + playcountry->occupiedRegion[i]->regionname, ui->peaceWidget);
                            hLayout->addWidget(label);

                            // 创建QRadioButton
                            QCheckBox *checkBox = new QCheckBox(QString::number(playcountry->occupiedRegion[i]->needpoint), ui->peaceWidget);
                            hLayout->addWidget(checkBox);
                            vLayout->addLayout(hLayout);

                            checkBoxList.append(checkBox); // 将QCheckBox添加到列表中
                            labelList.append(label);
                        }
                        for (int i = 0; i < country->occupiedRegion.size(); ++i) {

                            QHBoxLayout *hLayout = new QHBoxLayout();
                            // 创建QLabel
                            QLabel *label = new QLabel("割让 " + country->occupiedRegion[i]->regionname, ui->peaceWidget);
                            hLayout->addWidget(label);

                            // 创建QRadioButton
                            QCheckBox *checkBox = new QCheckBox(QString::number(playcountry->occupiedRegion[i]->needpoint), ui->peaceWidget);
                            hLayout->addWidget(checkBox);
                            vLayout->addLayout(hLayout);

                            checkBoxList.append(checkBox); // 将QCheckBox添加到列表中
                            labelList.append(label);
                        }
                        QHBoxLayout *hLayout = new QHBoxLayout();
                        QLabel *label = new QLabel("要求战争赔款", ui->peaceWidget);
                        QCheckBox *checkBox = new QCheckBox(QString::number(country->allincome/50), ui->peaceWidget);
                        hLayout->addWidget(label);
                        labelList.append(label);
                        checkBoxList.append(checkBox); // 将QCheckBox添加到列表中
                        hLayout->addWidget(checkBox);
                        vLayout->addLayout(hLayout);
                        QHBoxLayout *hLayout2 = new QHBoxLayout();
                        QLabel *label2 = new QLabel("要求成为附庸", ui->peaceWidget);
                        QCheckBox *checkBox2 = new QCheckBox(QString::number(country->allpopulation()/2000000+country->alleconomy()/500), ui->peaceWidget);
                        hLayout2->addWidget(label2);
                        labelList.append(label2);
                        checkBoxList.append(checkBox2); // 将QCheckBox添加到列表中
                        hLayout2->addWidget(checkBox2);
                        vLayout->addLayout(hLayout2);

                        // 设置和平小部件的布局
                        ui->peaceWidget->setLayout(vLayout);
                        ui->peaceWidget->show();


                        // 遍历存储的QCheckBox，获取勾选状态
                        for (int i = 0; i < checkBoxList.size(); ++i) {
                            connect(checkBoxList[i], &QCheckBox::checkStateChanged, this, [this, i,country](Qt::CheckState state){
                                if(i==checkBoxList.size()-2)
                                {
                                    if (state == Qt::Checked){
                                        warpoint-=country->allincome/50;
                                        ui->warPointLabel->setText(QString::number(warpoint));
                                    }
                                    else if (state == Qt::Unchecked) {
                                        warpoint+=country->allincome/50;
                                        ui->warPointLabel->setText(QString::number(warpoint));
                                    }
                                }
                                else if(i==checkBoxList.size()-1)
                                {
                                    if (state == Qt::Checked){
                                        warpoint-=country->allpopulation()/2000000+country->alleconomy()/500;
                                        ui->warPointLabel->setText(QString::number(warpoint));
                                    }
                                    else if (state == Qt::Unchecked) {
                                        warpoint-=country->allpopulation()/2000000+country->alleconomy()/500;
                                        ui->warPointLabel->setText(QString::number(warpoint));
                                    }
                                }
                                else if(i < playcountry->occupiedRegion.size())
                                {
                                    if (state == Qt::Checked){
                                        warpoint-=playcountry->occupiedRegion[i]->needpoint;
                                        ui->warPointLabel->setText(QString::number(warpoint));
                                    }
                                    else if (state == Qt::Unchecked) {
                                        warpoint+=playcountry->occupiedRegion[i]->needpoint;
                                        ui->warPointLabel->setText(QString::number(warpoint));
                                    }
                                }
                                else
                                {
                                    if (state == Qt::Checked){
                                        warpoint+=country->occupiedRegion[i-playcountry->occupiedRegion.size()]->needpoint;
                                        ui->warPointLabel->setText(QString::number(warpoint));
                                    }
                                    else if (state == Qt::Unchecked) {
                                        warpoint-=country->occupiedRegion[i-playcountry->occupiedRegion.size()]->needpoint;
                                        ui->warPointLabel->setText(QString::number(warpoint));
                                    }
                                }
                            });

                        }

                        if(warpoint<0)ui->requestButton->hide();
                        else ui->requestButton->show();

                        connect(ui->peaceWidgetQuitButton,&QPushButton::clicked, this,[=](){
                            ui->peaceWidget->hide();
                            warpoint=0;
                            disconnect(ui->peaceWidgetQuitButton,&QPushButton::clicked,nullptr,nullptr);

                        });
                        connect(ui->requestButton,&QPushButton::clicked, this,[=](){
                            playcountry->dipState[dipIndex]="和平对等";
                            ui->dipState->setText(playcountry->dipState[dipIndex]);
                            for (int i = 0; i < checkBoxList.size(); ++i) {
                                if(i==checkBoxList.size()-2)
                                {
                                    if (checkBoxList[i]->isChecked())
                                    {
                                        playcountry+=country->alleconomy()/20;
                                        playcountry-=country->alleconomy()/20;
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
                                else if(i < playcountry->occupiedRegion.size())
                                {
                                    if (checkBoxList[i]->isChecked())
                                    {
                                        playcountry->addNewRegion(playcountry->occupiedRegion[i]);
                                        country->removeRegion(playcountry->occupiedRegion[i]);
                                        country->regionNum--;

                                    }
                                }
                                else
                                {
                                    if (checkBoxList[i]->isChecked())
                                    {
                                        country->addNewRegion(country->occupiedRegion[i-playcountry->occupiedRegion.size()]);
                                        playcountry->removeRegion(country->occupiedRegion[i-playcountry->occupiedRegion.size()]);
                                        playcountry->regionNum--;

                                    }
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
                                    // 缩小数组大小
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
                                    // 缩小数组大小
                                    country->occupiedRegion.pop_back();
                                    i--;
                                }
                            }

                            // 重置 warpoint
                            warpoint = 0;

                            // 隐藏和平小部件
                            ui->peaceWidget->hide();
                            // 重置 warpoint
                            warpoint = 0;
                            playcountry->recorderNum[dipIndex]=turnNum+10;

                            disconnect(ui->peaceButton,&QPushButton::clicked,nullptr,nullptr);
                            disconnect(ui->peaceWidgetQuitButton,&QPushButton::clicked,nullptr,nullptr);
                            disconnect(ui->requestButton,&QPushButton::clicked,nullptr,nullptr);
                        });

                    });
                    connect(ui->allyButton,&QPushButton::clicked, this,[=](){
                        if(playcountry->dipRelation[dipIndex]>=20)
                        {
                            playcountry->ally.append(country);
                        }
                        playcountry->dipState[dipIndex]="同盟";

                    });
                    connect(ui->endAllyButton,&QPushButton::clicked, this,[=](){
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
                        }
                        for(Region *region:country->giveRegions())
                        {
                            region->armyLabel->hide();

                        }
                        playcountry->dipState[dipIndex]="和平对等";

                    });
                    connect(ui->countryInfoQuitButton,&QPushButton::clicked, this,[=](){

                        ui->countryInfo->hide();
                        disconnect(ui->warButton,&QPushButton::clicked, nullptr,nullptr);
                        disconnect(ui->insultButton,&QPushButton::clicked, nullptr,nullptr);
                        disconnect(ui->improveButton,&QPushButton::clicked, nullptr,nullptr);
                        disconnect(ui->peaceButton,&QPushButton::clicked, nullptr,nullptr);
                        disconnect(ui->endAllyButton,&QPushButton::clicked, nullptr,nullptr);
                        disconnect(ui->allyButton,&QPushButton::clicked, nullptr,nullptr);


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
