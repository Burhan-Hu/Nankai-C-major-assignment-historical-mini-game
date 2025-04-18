#ifndef ENDEVENT_H
#define ENDEVENT_H

#include <QWidget>
#include<QAudioOutput>
#include<QMediaPlayer>
namespace Ui {
class endEvent;
}

class endEvent : public QWidget
{
    Q_OBJECT

public:
    explicit endEvent(QWidget *parent = nullptr);
    ~endEvent();

private:
    QMediaPlayer * endMusic=nullptr;
    QAudioOutput * endMusicOutput=nullptr;

    Ui::endEvent *ui;
};

#endif // ENDEVENT_H
