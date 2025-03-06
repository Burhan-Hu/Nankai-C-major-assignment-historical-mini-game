#include "region.h"
#include <QApplication>
#include <QColorDialog>
#include <QMessageBox>
#include<QVBoxLayout>
#include<QLabel>
#include<QPainter>
#include<QGraphicsSceneMouseEvent>
Region::Region(QPolygonF polygon,int population, int economy, QGraphicsItem *parent)
    : QObject(nullptr), QGraphicsPolygonItem(polygon, parent), population(population), economy(economy) {
    setBrush(color);
    setPen(QPen(Qt::black, 1));
}

void Region::setColor(const QColor &newColor) {
    color = newColor;
    setBrush(newColor);
}
void Region::updatePopulation() {
    population = (population * (1 + population_percent));
}

void Region::updateEconomy() {
    economy = (economy * (1 + economy_percent));
}
// void Region::showInfoWidget() {
//     if (!infoWidget) {
//         infoWidget = new QWidget;
//         infoWidget->setWindowTitle("地区信息");
//         infoWidget->resize(200, 100);
//         QVBoxLayout *layout = new QVBoxLayout(infoWidget);
//         layout->addWidget(new QLabel(QString("人口: %1").arg(population)));
//         layout->addWidget(new QLabel(QString("经济总量: $%1").arg(economy)));
//         infoWidget->setLayout(layout);
//     }
//     infoWidget->show();
// }

void Region::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        emit regionClicked(this); // 发出信号，通知其他对象该 Region 被点击
    }
    QGraphicsItem::mousePressEvent(event);
}
