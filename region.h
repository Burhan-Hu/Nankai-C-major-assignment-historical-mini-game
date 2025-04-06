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
    void updateNeedPoint();
    void showArmy();
    void addArmy(int num);
    double economyPercent();
    double populationPercent();
    void setStripeColor(const QColor &newStripeColor);
    void setStripeVisibility(bool visible);
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;


    QString regionname;
    QColor color;
    QWidget *infoWidget;
    QPainter *painter;
    QColor stripeColor;
    long long population;
    long long economy;
    int citynum=0;
    int schoolnum=0;
    int factorynum=0;
    long long army=0;
    int revenue=0;
    int regioncost=0;
    int cattlenum=0;
    int needpoint=0;
    double population_percent=0.001;
    double economy_percent=0.004;
    bool added = false; //标志变量
    bool stripeVisible; // 条纹是否可见
    bool occupied=false;
    QPolygonF polygon;
    QGraphicsTextItem *armyLabel;
    QList<Region *> adjacentRegions;
    QList<QGraphicsLineItem*> stripeItems;

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
signals:
    void leftClicked(Region *region);
    void rightClicked(Region *region);


};

#endif // REGION_H





