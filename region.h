// Region.h
#ifndef REGION_H
#define REGION_H

#include <QGraphicsPolygonItem>
#include <QPolygonF>
#include <QWidget>
#include <QColor>
#include <QObject>
class Region : public QObject,public QGraphicsPolygonItem {
    Q_OBJECT
public:
    Region(QPolygonF polygon, int population, int economy, QGraphicsItem *parent = nullptr);
    void setColor(const QColor &color);
    void showInfoWidget();
    void updatePopulation();
    void updateEconomy();

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
signals:
    void regionClicked(Region *region);
private:
    QColor color;
    QWidget *infoWidget;
    int population;
    int economy;
    int army;
    float population_percent=0.03;
    float economy_percent=0.05;
};

#endif // REGION_H





