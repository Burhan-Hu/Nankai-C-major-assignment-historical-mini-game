#include "unislider.h"
#include "ui_unislider.h"

unislider::unislider(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::unislider)
{
    ui->setupUi(this);
    //spinbox
    void(QSpinBox::* spsignal)(int)=&QSpinBox::valueChanged;
    connect(ui->spinBox,spsignal,ui->slider,&QSlider::setValue);
    //slider
    connect(ui->slider,&QSlider::valueChanged,ui->spinBox,&QSpinBox::setValue);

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
