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
    Country(const QString &name, const QColor &color);
    void addRegion(Region *region);
    void removeRegion(Region *region);
    void setColor(const QColor &color);
    QColor getColor() const;
    void chooseToPlay(Region *region); //用于显示区域信息
    void updateRegions();  // 更新所有 Region 的状态
    void addRegionsToScene(QGraphicsScene* scene);  // 添加view
signals:
    void hideChooseCountryWindow(); // 定义信号
private:
    QString name;
    QColor color;
    int * tech;
    int * money;
    int * army;
    int * adm;
    float *tech_percent;
    float *revenue_percent;
    float *army_percent;
    int * add_adm;
    QList<Region *> regions;
};
#endif // COUNTRY_H
