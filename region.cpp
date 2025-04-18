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
    setStripeVisibility(false);

}
QString Region::getName()
{
    return regionname;
}
void Region::setColor(const QColor &newColor) {
    color = newColor;
    setBrush(newColor);
}
void Region::updatePopulation() {
    population = (population * (1 +population_percent+citynum*0.0002));
}

void Region::updateEconomy() {
    economy = (economy * (1 +economy_percent+factorynum*0.0002));
}
void  Region::updateRevenue()
{
    revenue=(int)(this->economy/20);
}
void Region::updateRegioncost()
{
    regioncost=(int)(population/100000)+(int)(economy/5000);
}
void Region::updateNeedPoint()
{
    needpoint=population/100000+economy/200+citynum*5+schoolnum*5+factorynum*5+cattlenum*5;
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
    return economy_percent+factorynum*0.0002;
}
double Region::populationPercent()
{
    return population_percent+citynum*0.0002;
}
void Region::setStripeColor(const QColor &newStripeColor) {
    stripeColor = newStripeColor;
    update(); // 触发重绘
}

void Region::setStripeVisibility(bool visible) {
    stripeVisible = visible;
    update(); // 触发重绘
}



void Region::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    // 绘制多边形主体
    QBrush brush(color);
    painter->setBrush(brush);
    painter->setPen(QPen(Qt::black, 1));
    painter->drawPolygon(polygon);

    // 绘制条纹
    if (stripeVisible) {
        // 获取多边形的边界矩形
        QRectF boundingRect = polygon.boundingRect();

        // 计算条纹的间距和宽度
        qreal stripeWidth = 0.5; // 条纹的宽度
        qreal stripeSpacing = 3; // 条纹之间的间距

        // 绘制条纹
        for (qreal y = boundingRect.top(); y < boundingRect.bottom(); y += stripeSpacing) {
            // 计算当前水平线与多边形的交点
            QList<QPointF> intersections;
            for (int i = 0; i < polygon.size(); ++i) {
                QPointF p1 = polygon[i];
                QPointF p2 = polygon[(i + 1) % polygon.size()];
                if ((p1.y() <= y && p2.y() > y) || (p2.y() <= y && p1.y() > y)) {
                    // 计算交点
                    qreal x = p1.x() + (y - p1.y()) * (p2.x() - p1.x()) / (p2.y() - p1.y());
                    intersections.append(QPointF(x, y));
                }
            }

            // 对交点按 x 坐标排序
            std::sort(intersections.begin(), intersections.end(), [](const QPointF &a, const QPointF &b) {
                return a.x() < b.x();
            });

            // 绘制条纹线段
            QPen stripePen(stripeColor, stripeWidth);
            painter->setPen(stripePen);
            for (int i = 0; i < intersections.size() - 1; i += 2) {
                painter->drawLine(intersections[i], intersections[i + 1]);
            }
        }
    }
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
