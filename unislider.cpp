#include "unislider.h"
#include "ui_unislider.h"
#include <QGraphicsItem>

unislider::unislider(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::unislider)
{
    ui->setupUi(this);
    ui->OKButton->setStyleSheet(
        "QPushButton {"
        "  border: none;"
        "  background-image: url(:IconBase/unisliderOKbutton.png);"
        "  background-repeat: no-repeat;"
        "  background-position: center center;"
        "  background-attachment: fixed;"
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
        );
    QGraphicsScene *unisliderScene = new QGraphicsScene();
    QPixmap unisliderpip(":IconBase/unislider_bg.png");
    QGraphicsPixmapItem *item1 = new QGraphicsPixmapItem(unisliderpip);
    unisliderScene->addItem(item1);
    ui->unislider_bg->setScene(unisliderScene);

    //spinbox
    void(QSpinBox::* spsignal)(int)=&QSpinBox::valueChanged;
    connect(ui->spinBox,spsignal,ui->slider,&QSlider::setValue);
    //slider
    connect(ui->slider,&QSlider::valueChanged,ui->spinBox,&QSpinBox::setValue);
    ui->spinBox->setMinimum(0);
    ui->slider->setMinimum(0);

    //ok按钮获取当前值
    connect(ui->OKButton,&QPushButton::clicked,[=](){
        int num=getnum();
        emit sliderValueChanged(num);
    });
}
void unislider::setnum(int num)
{
    ui->slider->setValue(num);
}
void unislider::setMaxNum(int num)
{
    ui->spinBox->setMaximum(num);
    ui->slider->setMaximum(num);
}
void unislider::populationvalueChange()
{
    double add=ui->slider->value()*0.001/ui->slider->maximum();
    emit sliderValueChanged(add);
}
void unislider::economyvalueChange()
{
    double add=ui->slider->value()*0.01/ui->slider->maximum();
    emit sliderValueChanged(add);
}
void unislider::techvalueChange()
{
    double add=ui->slider->value()*0.05/ui->slider->maximum();
    emit sliderValueChanged(add);
}
int unislider::getnum()
{
    return ui->slider->value();
}

unislider::~unislider()
{
    delete ui;
}
