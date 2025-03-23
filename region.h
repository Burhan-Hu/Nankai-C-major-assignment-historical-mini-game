// Region.h
#ifndef REGION_H
#define REGION_H

#include <QGraphicsPolygonItem>
#include <QPolygonF>
#include <QWidget>
#include <QColor>
#include <QLabel>
class Region : public QObject,public QGraphicsPolygonItem {
    Q_OBJECT
public:
    Region(QPolygonF polygon, int population, int economy, QString regionname=nullptr,QGraphicsItem *parent = nullptr);
    void setColor(const QColor &color);
    void showInfoWidget();
    void updatePopulation();
    void updateEconomy();
    void updateRevenue();
    void updateRegioncost();
    void showArmy();
    void addArmy(int num);
    double economyPercent();
    double populationPercent();


    QString regionname;
    QColor color;
    QWidget *infoWidget;
    int population;
    int economy;
    int citynum=0;
    int schoolnum=0;
    int factorynum=0;
    int army=0;
    int revenue=0;
    int regioncost=0;
    int cattlenum=0;
    float population_percent=0.001;
    float economy_percent=0.004;
    bool added = false; //标志变量
    QPolygonF polygon;
    QGraphicsTextItem *armyLabel;
    QList<Region *> adjacentRegions;

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
signals:
    void leftClicked(Region *region);
    void rightClicked(Region *region);


};

#endif // REGION_H





