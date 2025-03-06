#ifndef PLAYERWIDGET_H
#define PLAYERWIDGET_H

#include <QWidget>
#include <QGraphicsView>
#include <QGraphicsScene>
namespace Ui {
class playerwidget;
}

class playerwidget : public QWidget
{
    Q_OBJECT

public:
    explicit playerwidget(QWidget *parent = nullptr,QGraphicsScene *scene= nullptr);
    bool eventFilter(QObject *obj, QEvent *event) override;
    ~playerwidget();

private:
    Ui::playerwidget *ui;

};

#endif // PLAYERWIDGET_H
