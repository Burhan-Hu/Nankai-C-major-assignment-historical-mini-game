#include "Country.h"
#include "region.h"
#include<QMessageBox>
#include<QAction>
#include <QGraphicsView>
#include <QGraphicsScene>
#include"global.h"
#include <QApplication>

Country::Country(QString name, const QColor &color,int techpoint)
    : QObject(nullptr),name(name), color(color),tech(techpoint)
{

}

void Country::addRegion(Region *region) {
    regions.append(region);
    region->setColor(color);
    regionNum++;
    connect(region, &Region::leftClicked, this, &Country::chooseToPlay);
}

void Country::removeRegion(Region *region) {
    regions.removeAll(region);
}


void Country::setColor(const QColor &newColor) {
    color = newColor;
    for (Region *region : regions) {
        region->setColor(newColor);
    }
}
void Country::updateArmy()
{

    for (Region* region : regions) {
        region->showArmy();
    }
}



QColor Country::getColor() const {
    return color;
}

void Country::updateMoney()
{
    money+=allincome;

}

void Country::chooseToPlay(Region *region)
{
    QMessageBox::StandardButton reply = QMessageBox::question(
        nullptr, "选择开始游戏？", QString("你要选择 %1 开始游戏吗").arg(name),
        QMessageBox::Yes | QMessageBox::No);
    if (reply == QMessageBox::Yes) {
        // 直接调用游戏开始的逻辑
        emit hideChooseCountryWindow(this);
        for (Country* country :countries)
        {
            QList<Region *> regions=country->giveRegions();
            for(Region *region:regions)
            {
                disconnect(region, &Region::leftClicked, country, &Country::chooseToPlay);

            }
        }
    }

}
void Country::addRegionsToScene(QGraphicsScene* scene) {
    for (Region* region : regions) {
        if (!scene) {
            qDebug() << "scene为空";
            return;
        }
    }

    for (Region* region : regions) {
            if (!region) {
                qDebug() << "region为空";
                continue;
            }
        scene->addItem(region);

    }
}

void Country::updateAllIncome()
{
    for(Region *region:regions)
    {
        allincome=0;
        allincome+=region->revenue;
        allincome-=region->regioncost;

    }
}
double Country::techPercent()
{
    int schoolNum=0;
    for(Region *region:regions)
    {
        schoolNum+=region->schoolnum;
    }
    return tech_percent+schoolNum*0.01;
}

void Country::updateTech()
{
    tech_process+=tech_percent;
    if(tech_process>=1)
    {
        tech_process -=1;
        tech++;
    }
}
int Country::allpopulation()
{
    int allpopulation=0;
    for(Region *region:regions)
    {
        allpopulation+=region->population;
    }
    return allpopulation;
}
int Country::alleconomy()
{
    int alleconomy=0;
    for(Region *region:regions)
    {
        alleconomy+=region->economy;
    }
    return alleconomy;
}
double Country::economyPercent()
{
    double Addedeconomy=0;
    double economyPercent=0;
    for(Region *region:regions)
    {
        Addedeconomy+=region->economy*region->economyPercent();
    }
    economyPercent=Addedeconomy/this->alleconomy();
    return economyPercent;
}
double Country::populationPercent()
{
    double Addedpopulation=0;
    double populationPercent=0;
    for(Region *region:regions)
    {
        Addedpopulation+=region->population * region->populationPercent();
    }
    populationPercent=Addedpopulation/this->allpopulation();
    return populationPercent;
}
double Country::comprehension()
{
    double comprehension=0;
    for(Region *region:regions)
    {
        comprehension+=region->economy/5000.0;
        comprehension+=region->population/2000000.0;

    }
    comprehension+=this->tech;
    return comprehension;

}
void Country::populationSliderValueChanged(double value)
{
    qDebug() << "Received slider value:" << value;
    for(Region *region:regions)
    {
        region->population_percent=0.001+value;
    }

}
void Country::economySliderValueChanged(double value)
{
    qDebug() << "Received slider value:" << value;
    for(Region *region:regions)
    {
        region->economy_percent=0.004+value;
    }

}
void Country::techSliderValueChanged(double value)
{
    qDebug() << "Received slider value:" << value;
    tech_percent=0.02+value;
}
QList<Region *> Country::giveRegions()
{
    return this->regions;
}
void Country::updateRegions() {
    for (Region *region : regions) {
        region->updatePopulation();
        region->updateEconomy();
        region->updateRevenue();
        region->updateRegioncost();

    }
}


void Country::AIplayer()
{
    populationSliderValueChanged(double(allincome/5 *0.01 / (alleconomy()/20)));
    economySliderValueChanged(double(allincome/5 *0.01 / (allpopulation()/20)));
    techSliderValueChanged(double(allincome/5 *0.01 / (techPercent()*alleconomy())));
    money-=(allincome/5*3);

}
void Country::war(Region*currentRegion,Region*region,int num)
{
    if(region->army<num)
    {
        occupiedRegion.append(region);
        region->army=num-region->army;
        currentRegion->army=currentRegion->army-num;
        qDebug() << "currentRegion:" << currentRegion->army;
        qDebug() << "region:" <<region->army;
    }
    else
    {
        currentRegion->army-=num;
    }
}

