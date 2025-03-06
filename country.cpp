#include "Country.h"
#include "region.h"
#include<QMessageBox>
#include<QAction>
#include <QGraphicsView>
#include <QGraphicsScene>

#include <QApplication>

Country::Country(const QString &name, const QColor &color)
    : QObject(nullptr),name(name), color(color){

}

void Country::addRegion(Region *region) {
    regions.append(region);
    region->setColor(color);
    // 连接 Region 的点击信号到 Country 的槽函数
   connect(region, &Region::regionClicked, this, &Country::chooseToPlay);
}

void Country::removeRegion(Region *region) {
    regions.removeAll(region);
}

void Country::setColor(const QColor &newColor) {
    color = newColor;
    for (Region *region : regions) {
        region->setColor(newColor);
    }
}



QColor Country::getColor() const {
    return color;
}

void Country::chooseToPlay(Region *region)
{
    QMessageBox::StandardButton reply = QMessageBox::question(
        nullptr, "选择开始游戏？", QString("你要选择 %1 开始游戏吗").arg(name),
        QMessageBox::Yes | QMessageBox::No);
    if (reply == QMessageBox::Yes) {
        // 直接调用游戏开始的逻辑
        emit hideChooseCountryWindow();
    }

}
void Country::addRegionsToScene(QGraphicsScene* scene) {
    for (Region* region : regions) {
        if (!scene) {
            qDebug() << "scene为空";
            return;
        }

        for (Region* region : regions) {
            if (!region) {
                qDebug() << "region为空";
                continue;
            }
        scene->addItem(region);
        }
    }
}
void Country::updateRegions() {
    for (Region *region : regions) {
        region->updatePopulation();
        region->updateEconomy();
    }
}
