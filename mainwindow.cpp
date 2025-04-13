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
    ui->menuEndButton->setStyleSheet(
        "QPushButton {"
         "  border: none;"          // 去掉边框
         "  background-image: url(IconBase/button1.png);"
         "  color: white;"
         "  background-repeat: no-repeat;"  // 图像不重复
         "  background-position: center center;"  // 图像居中
         "  background-attachment: fixed;"  // 图像固定
         "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
     );

    ui->menuStartButton->setStyleSheet(
        "QPushButton {"
         "  border: none;"          // 去掉边框
         "  background-image: url(IconBase/button1.png);"
         "  color: white;"
         "  background-repeat: no-repeat;"  // 图像不重复
         "  background-position: center center;"  // 图像居中
         "  background-attachment: fixed;"  // 图像固定
         "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
    );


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
