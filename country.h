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
    QString getName();
    QColor getColor() ;
    void addRegion(Region *region);
    void addNewRegion(Region *region);
    void removeRegion(Region *region);
    void setColor(const QColor &color);
    QColor getColor() const;
    void chooseToPlay(Region *region); //用于显示区域信息
    void updateRegions();  // 更新所有 Region 的状态
    void updateAllIncome();
    void updateTech();
    void updateArmy();
    void updateMoney();
    void updateAdm();
    void updateHateWarLevel(int turnNum);
    void updateDipRelation(int num,Country*country);
    void addRegionsToScene(QGraphicsScene* scene);  // 添加view
    long long allpopulation();
    long long alleconomy();
    double economyPercent();
    double populationPercent();
    double techPercent();
    double comprehension();
    void populationSliderValueChanged(double value);
    void economySliderValueChanged(double value);
    void techSliderValueChanged(double value);
    void paintOccupiedRegion(QGraphicsScene *scene);

    void AIplayer(int turnNum,Country*playcountry);
    void war(Region*currentRegion,Region*region,int num);


    QList<Region *> giveRegions();
    int allincome=0;
    int regionNum=0;
    int  tech;
    int  unusedTech;
    long long  money=10000;
    double  armycost=2;
    int  adm=100;
    float tech_percent=0.02;
    float tech_process=0;
    int  add_adm=50;
    int hateWar_level=0;
    QList<int> recorderNum;
    QList<Country *>inWar;
    QList<Country *>ally;
    QList<int> dipRelation;
    QList<QString> dipState;
    QList<Region *>occupiedRegion;
    QList<int>techDistribution;

signals:
    void hideChooseCountryWindow(Country* country); // 定义信号

private:
    QString name;
    QColor color;
    QList<Region *> regions;
    QPainter *painter;
    int tempdipIndex=0;
};
#endif // COUNTRY_H
