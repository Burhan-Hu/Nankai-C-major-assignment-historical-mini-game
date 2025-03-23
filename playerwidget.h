#ifndef PLAYERWIDGET_H
#define PLAYERWIDGET_H

#include <QWidget>
#include <QGraphicsView>
#include <QGraphicsScene>
#include"country.h"
#include <QtCharts/QChartView>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>
#include <QTimer>
namespace Ui {
class playerwidget;
}

class playerwidget : public QWidget
{
    Q_OBJECT

public:
    explicit playerwidget(QWidget *parent = nullptr,QGraphicsScene *scene= nullptr,Country *playcountry=nullptr);
    bool eventFilter(QObject *obj, QEvent *event) override;

    void nextTurn();
    void populationView();
    void economyView();
    void regionView();
    Country *playcountry;
    int turnNum=1;
    bool isMovingArmy=false;
    Region * currentRegion;
    QList<Region *> sourceRegion;
    QList<Region *> targetRegion;
    QList<int > moveArmyNum;

    ~playerwidget();

    void comboIndexChanged(int index);

private:
    Ui::playerwidget *ui;
    QGraphicsScene *scene;
    QChartView* chartView; // 提升后的 QChartView
    QBarSeries* series;    // 柱状图系列


};

#endif // PLAYERWIDGET_H
