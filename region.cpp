#include "region.h"
#include <QApplication>
#include <QColorDialog>
#include <QMessageBox>
#include<QVBoxLayout>
#include<QLabel>
#include<QPainter>
#include<QGraphicsSceneMouseEvent>

Region::Region(QPolygonF polygon,int population, int economy,QString regionname,QGraphicsItem *parent)
    : QObject(nullptr), QGraphicsPolygonItem(polygon, parent), population(population), economy(economy),regionname(regionname),polygon(polygon),
    citynum(0), schoolnum(0), factorynum(0), army(0),
    revenue(0), regioncost(0), cattlenum(0),
    population_percent(0.001), economy_percent(0.004){
    setBrush(color);
    setPen(QPen(Qt::black, 1));
    armyLabel = new QGraphicsTextItem(this);
}

void Region::setColor(const QColor &newColor) {
    color = newColor;
    setBrush(newColor);
}
void Region::updatePopulation() {
    population = (population * (1 +population_percent+citynum*0.0005));
}

void Region::updateEconomy() {
    economy = (economy * (1 +economy_percent+factorynum*0.0005));
}
void  Region::updateRevenue()
{
    revenue=(int)(this->economy/5);
}
void Region::updateRegioncost()
{
    regioncost=(int)(population/100000);
}

void Region::showArmy()
{
    if(army!=0)
    {

        int n = polygon.size();

        double area = 0;
        double centroidX = 0;
        double centroidY = 0;
        //计算质心，计算显示的位置
        for (int i = 0; i < n; ++i)
        {
            QPointF p1 = polygon[i];
            QPointF p2 = polygon[(i + 1) % n];

            double crossProduct = p1.x() * p2.y() - p2.x() * p1.y();
            area += crossProduct;

            centroidX += (p1.x() + p2.x()) * crossProduct;
            centroidY += (p1.y() + p2.y()) * crossProduct;
        }

        area *= 0.5;
        centroidX /= (6 * area);
        centroidY /= (6 * area);
        // 更新文本
        QFont font = QFont("Arial", 4); // 设置字体和字号
        armyLabel->setFont(font);
        armyLabel->setPlainText(QString::number(army));
        armyLabel->setPos(centroidX - armyLabel->boundingRect().width() / 2, centroidY - armyLabel->boundingRect().height() / 2-3);
        armyLabel->show();
    }
    if(army==0)armyLabel->hide();
}

void Region::addArmy(int num)
{
    army+=num;
}


double Region::economyPercent()
{
    return economy_percent+factorynum*0.0005;
}
double Region::populationPercent()
{
    return population_percent+citynum*0.0005;
}


void Region::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        emit leftClicked(this); // 发出信号，通知其他对象该 Region 被点击

    }
    if (event->button() == Qt::RightButton) {
        emit rightClicked(this); // 发出信号，通知其他对象该 Region 被点击
    }
    QGraphicsItem::mousePressEvent(event);
}
