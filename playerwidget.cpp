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
    ui->adm->setText(QString::number(playcountry->adm));


    connect(ui->comboBox, &QComboBox::currentIndexChanged, this,&playerwidget::comboIndexChanged);

    ui->InfoWidget->hide();
    ui->armyWidget->hide();
    ui->armySlider->hide();
    ui->InfoWidget->setStyleSheet("QWidget { background-color: rgba(255, 255, 255, 128); }");
    connect(ui->infoWidgetButton,&QPushButton::clicked,this,[=](){if(ui->InfoWidget->isHidden())ui->InfoWidget->show();else ui->InfoWidget->hide();});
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
        std::sort(sortedCountries.begin(), sortedCountries.end(), [](Country* a,Country* b) {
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
                if(isMovingArmy==true)
                {
                    ui->armySlider->show();
                    ui->armySlider->setMaxNum(currentRegion->army);
                    qDebug() << "currentRegion->army:" << currentRegion->army;

                        if(isMovingArmy==true&&this->playcountry->inWar.contains(country)&&!this->playcountry->occupiedRegion.contains(region))
                        {connect(ui->armySlider, &unislider::sliderValueChanged,currentRegion, [this,playcountry,country,region](int num){
                            this->playcountry->war(currentRegion,region,num);
                            sourceRegion.append(currentRegion);
                            targetRegion.append(region);
                            moveArmyNum.append(0);
                            currentRegion->addArmy(0);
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
                        else if(isMovingArmy==true&&country==this->playcountry||this->playcountry->occupiedRegion.contains(region))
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
                        isMovingArmy = false;


                }


                else if(country==this->playcountry||playcountry->occupiedRegion.contains(region))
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
                    if(region->added==true)ui->addarmyButton->hide();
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
                            region->showArmy();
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
                    ui->countryInfo->show();

                    ui->countryName->setText(country->name);
                    ui->regionNum->setText(QString::number(country->regionNum));
                    ui->dipRelation->setText(QString::number(region->economy));
                    ui->dipState->setText(QString::number(region->citynum));
                    connect(ui->warButton,&QPushButton::clicked, this,[=](){
                        playcountry->inWar.append(country);
                        country->inWar.append(playcountry);

                    });


                }


            });
        }
    }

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
    ui->populationSlider->populationvalueChange();
    ui->economySlider->economyvalueChange();
    ui->techSlider->techvalueChange();
    playcountry->money-=ui->populationSlider->getnum();
    playcountry->money-=ui->economySlider->getnum();
    playcountry->money-=ui->techSlider->getnum();
    playcountry->updateArmy();

    int size = std::min({sourceRegion.size(), targetRegion.size(), moveArmyNum.size()});
    for (int i = 0; i < size; ++i) {
        targetRegion[i]->addArmy(moveArmyNum[i]);
        sourceRegion[i]->showArmy();
        targetRegion[i]->showArmy();
    }

    sourceRegion.clear();
    targetRegion.clear();
    moveArmyNum.clear();

    for (Country* country : countries) {
        country->updateRegions();
        country->updateAllIncome();
        country->updateMoney();
        country->updateTech();
        QList<Region *> regions=country->giveRegions();
        for(Region *region:regions)
        {
            region->added=false;

        }

        ui->money->setText(QString::number(playcountry->money)+"+"+QString::number(playcountry->allincome-ui->populationSlider->getnum()-ui->economySlider->getnum()-ui->techSlider->getnum()));
        if(country!=playcountry)
        {
            country->AIplayer();
        }



        ui->adm->setText(QString::number(playcountry->adm));
        ui->populationpercentLabel->setText(QString::number(playcountry->populationPercent()));
        ui->economypercentLabel->setText(QString::number(playcountry->economyPercent()));
        ui->techLabel->setText(QString::number(playcountry->techPercent()));
        ui->populationSlider->setMaxNum(playcountry->allpopulation()/10000);
        ui->economySlider->setMaxNum(playcountry->alleconomy()/20);
        ui->techSlider->setMaxNum(playcountry->techPercent()*playcountry->alleconomy());

    }
    turnNum++;


}
void playerwidget::populationView()
{
    int maxpopulation=0;
    int minpopulation=0;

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

playerwidget::~playerwidget()
{
    delete ui;
}
