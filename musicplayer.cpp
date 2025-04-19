#include "musicplayer.h"
#include "ui_musicplayer.h"
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QMouseEvent>
#include <QEvent>
#include <global.h>
MusicPlayer::MusicPlayer(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MusicPlayer)
{
    ui->setupUi(this);
    for (QMediaPlayer * player : musicList) {
        connect(player, &QMediaPlayer::playbackStateChanged, this, &MusicPlayer::onStateChanged);
    }
    ui->label->setPixmap(QPixmap(":/IconBase/playmusic.png"));
    ui->label->installEventFilter(this);
    rotationTimer.setInterval(50); // 设置定时器间隔
    connect(&rotationTimer, &QTimer::timeout, this, &MusicPlayer::updateIconRotation);
    ui->label->installEventFilter(this);
    rotationAngle = 0;

}

MusicPlayer::~MusicPlayer()
{
    delete ui;
}
//处理QLabel的点击事件
bool MusicPlayer::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == ui->label && event->type() == QEvent::MouseButtonPress) {
        QMouseEvent *mouseEvent = static_cast<QMouseEvent *>(event);
        if (mouseEvent->button() == Qt::LeftButton) {

            for (int i = 0; i < musicList.size(); ++i) {
                if (musicList[i]->playbackState() == QMediaPlayer::PlayingState) {
                    musicList[i]->pause();
                    break;
                }
                if (musicList[i]->playbackState() == QMediaPlayer::PausedState) {
                    musicList[i]->play();
                    break;
                }
            }
            return true;
        }
    }
    return QWidget::eventFilter(obj, event);
}
void MusicPlayer::updateIconRotation()
{
    QPixmap pixmap(":/IconBase/playmusic.png");
    QTransform transform;
    transform.rotate(rotationAngle);
    QPixmap rotatedPixmap = pixmap.transformed(transform);
    //获取原始图像的大小
    QSize originalSize = pixmap.size();
    //保持原始大小
    rotatedPixmap = rotatedPixmap.scaled(originalSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    ui->label->setFixedSize(rotatedPixmap.size());
    ui->label->setAlignment(Qt::AlignCenter);
    ui->label->setPixmap(rotatedPixmap);
    //更新旋转角度
    rotationAngle += 5;
    if (rotationAngle >= 360) {
        rotationAngle = 0;
    }
}

void MusicPlayer::onStateChanged(QMediaPlayer::PlaybackState state)
{
    if (state == QMediaPlayer::PlayingState) {
        rotationTimer.start();
    }
    else if (state == QMediaPlayer::PausedState || state == QMediaPlayer::StoppedState) {
        rotationTimer.stop();
    }
}
