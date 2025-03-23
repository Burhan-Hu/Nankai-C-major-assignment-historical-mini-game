#ifndef UNISLIDER_H
#define UNISLIDER_H

#include <QWidget>
#include<QLabel>
namespace Ui {
class unislider;
}

class unislider : public QWidget
{
    Q_OBJECT

public:
    explicit unislider(QWidget *parent = nullptr);
    void setnum(int num);
    int getnum();
    void setMaxNum(int num);
    void populationvalueChange();
    void economyvalueChange();
    void techvalueChange();    

    ~unislider();
signals:
    void sliderValueChanged(double value);

private:
    Ui::unislider *ui;
};

#endif // UNISLIDER_H
