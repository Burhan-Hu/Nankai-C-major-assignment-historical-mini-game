#ifndef COUNTRY_H
#define COUNTRY_H
#include <QObject>
#include <QString>
#include <QColor>
#include <QList>
#include <QGraphicsItem>
#include "region.h"


class Region;

class Country : public QObject{
    Q_OBJECT
public:
    Country(QString name, const QColor &color,int techpoint);
    void addRegion(Region *region);
    void removeRegion(Region *region);
    void setColor(const QColor &color);
    QColor getColor() const;
    void chooseToPlay(Region *region); //用于显示区域信息
    void updateRegions();  // 更新所有 Region 的状态
    void updateAllIncome();
    void updateTech();
    void updateArmy();
    void updateMoney();
    void updateInvest();
    void addRegionsToScene(QGraphicsScene* scene);  // 添加view
    int allpopulation();
    int alleconomy();
    double economyPercent();
    double populationPercent();
    double techPercent();
    double comprehension();
    void populationSliderValueChanged(double value);
    void economySliderValueChanged(double value);
    void techSliderValueChanged(double value);


    void AIplayer();
    void war(Region*currentRegion,Region*region,int num);


    QList<Region *> giveRegions();

    int allincome=0;
    int regionNum=0;
    QString name;
    QColor color;
    int  tech;
    int  money=10000;
    int  army;
    int  adm=100;
    float tech_percent=0.02;
    float tech_process=0;
    float army_percent;
    int  add_adm;
    QList<Country *>inWar;
    QList<Region *>occupiedRegion;
signals:
    void hideChooseCountryWindow(Country* country); // 定义信号

private:



    QList<Region *> regions;
};
#endif // COUNTRY_H
