#ifndef CHOOSECOUNTRY_H
#define CHOOSECOUNTRY_H

#include "global.h"
#include <QWidget>
#include <QGraphicsScene>
#include<QPushButton>
#include "Country.h"
#include<QList>
#include "playerwidget.h"
namespace Ui {
class chooseCountry;
}

class chooseCountry : public QWidget
{
    Q_OBJECT

public:
    explicit chooseCountry(QWidget *parent = nullptr);
    ~chooseCountry();
    void loadMap();
    void addRegion();
    void addCountry();
    void mousePressEvent(QMouseEvent *event);

    // 声明事件过滤器方法
    bool eventFilter(QObject *obj, QEvent *event) override;




private:

    Ui::chooseCountry *ui;
    QGraphicsScene *scene;
    playerwidget *player=nullptr;
};

#endif // CHOOSECOUNTRY_H
