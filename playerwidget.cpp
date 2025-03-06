#include "playerwidget.h"
#include "ui_playerwidget.h"
#include "global.h"
#include <QPixmap>
#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QPolygonF>
#include <QMouseEvent>
#include<QDebug>
#include <QGraphicsView>
#include<QGraphicsOpacityEffect>
#include<QWheelEvent>
#include"Region.h"
playerwidget::playerwidget(QWidget *parent,QGraphicsScene *scene)
    : QWidget(parent),
     ui(new Ui::playerwidget)
{
    ui->setupUi(this);
    this->setWindowTitle("游玩界面");
    // 设置 playerwidget 为独立窗口
    this->setWindowFlags(Qt::Window);

    ui->graphicsView->setScene(scene);

    // 禁用滚动条
    ui->graphicsView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->graphicsView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    // 设置变换锚点为鼠标指针位置
    ui->graphicsView->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    // 设置 viewport 的滚动策略
    ui->graphicsView->viewport()->setAutoFillBackground(true);
    ui->graphicsView->viewport()->setAttribute(Qt::WA_TransparentForMouseEvents, false);
    ui->graphicsView->viewport()->setFocusPolicy(Qt::StrongFocus);
    ui->graphicsView->installEventFilter(this);//安装事件过滤器



}
bool playerwidget::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == ui->graphicsView && event->type() == QEvent::Wheel)
    {
        QWheelEvent *wheelEvent = static_cast<QWheelEvent *>(event);

        // 定义最大和最小缩放比例
        const qreal maxScaleFactor = 4.0;  // 最大放大倍数
        const qreal minScaleFactor = 1.0;  // 最小缩小倍数

        // 获取当前的缩放比例（水平方向）
        qreal currentScaleFactor = ui->graphicsView->transform().m11();

        if (wheelEvent->angleDelta().y() > 0)
        {
            // 向上滚动，放大
            if (currentScaleFactor < maxScaleFactor)
            {
                ui->graphicsView->scale(1.1, 1.1);
            }
        }
        else
        {
            // 向下滚动，缩小
            if (currentScaleFactor > minScaleFactor)
            {
                ui->graphicsView->scale(0.9, 0.9);
            }
        }

        // 阻止事件进一步传递
        return true;
    }

    return QWidget::eventFilter(obj, event);  // 调用基类的事件过滤器
}

playerwidget::~playerwidget()
{
    delete ui;
}
