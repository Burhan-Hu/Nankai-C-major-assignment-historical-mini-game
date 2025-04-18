#include "endevent.h"
#include "ui_endevent.h"
#include <QDebug>

endEvent::endEvent(QWidget *parent)
    : QWidget(parent), ui(new Ui::endEvent), endMusic(new QMediaPlayer(this)), endMusicOutput(new QAudioOutput(this))
{
    ui->setupUi(this);
    endMusic->setAudioOutput(endMusicOutput);
    endMusicOutput->setVolume(1.0);
    endMusic->setSource(QUrl("qrc:/musicBase/closingSong_NewWorld.mp3"));
    endMusic->play();
    this->setStyleSheet(
        "QLabel { "
        "background-image: url(:/IconBase/endEvent_bg.png); "
        "background-repeat: no-repeat; "
        "background-position: center; } "
        );
    connect(ui->pushButton, &QPushButton::clicked, [this]() {
        QApplication::quit();
    });
}

endEvent::~endEvent()
{
    delete ui;
}
