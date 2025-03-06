#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include<QPainter>
#include<QPixmap>
#include "choosecountry.h"
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , chooseScene(nullptr)  // 初始化 chooseScene 为 nullptr
{
    ui->setupUi(this);
    setWindowTitle("age of history");

    connect(ui->menuEndButton,&QPushButton::clicked,this,[=](){
        this->close();
    });

    //开始按钮跳转
    chooseScene = new chooseCountry;
    connect(ui->menuStartButton,&QPushButton::clicked,this,[=](){

        this->hide();
        chooseScene->show();

    });


}
void MainWindow::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    QPixmap menuBKmap;
    QPixmap menuGameTitle;
    menuBKmap.load(":/IconBase/Aisa_map.png");
    menuGameTitle.load(":/IconBase/menuGameTitle.png");
    painter.drawPixmap(0,0,menuBKmap);
    painter.drawPixmap(190,150,menuGameTitle);
}
MainWindow::~MainWindow()
{
    delete ui;
}
