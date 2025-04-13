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

    // 为QLabel安装事件过滤器
    ui->label->installEventFilter(this);

    rotationAngle = 0; // 初始化旋转角度

}

MusicPlayer::~MusicPlayer()
{
    delete ui;
}
// 事件过滤器，处理QLabel的点击事件
bool MusicPlayer::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == ui->label && event->type() == QEvent::MouseButtonPress) {
        QMouseEvent *mouseEvent = static_cast<QMouseEvent *>(event);
        if (mouseEvent->button() == Qt::LeftButton) {

            QMediaPlayer *currentPlayer = nullptr;
            for (int i = 0; i < musicList.size(); ++i) {
                if (musicList[i]->playbackState() == QMediaPlayer::PlayingState) {
                    currentPlayer = musicList[i];
                    currentPlayer->pause();
                    break;
                }
                if (musicList[i]->playbackState() == QMediaPlayer::PausedState) {
                    currentPlayer = musicList[i];
                    currentPlayer->play();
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

    // 获取原始图像的大小
    QSize originalSize = pixmap.size();
    // 调整旋转后的图像大小，使其保持原始大小
    rotatedPixmap = rotatedPixmap.scaled(originalSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    ui->label->setFixedSize(rotatedPixmap.size());
    // 设置居中
    ui->label->setAlignment(Qt::AlignCenter);
    ui->label->setPixmap(rotatedPixmap);
    // 更新旋转角度
    rotationAngle += 5;
    if (rotationAngle >= 360) {
        rotationAngle = 0;
    }
}

void MusicPlayer::onStateChanged(QMediaPlayer::PlaybackState state)
{
    if (state == QMediaPlayer::PlayingState) {
        // 如果播放器处于播放状态，启动定时器
        rotationTimer.start();
    }
    else if (state == QMediaPlayer::PausedState || state == QMediaPlayer::StoppedState) {
        // 如果播放器处于暂停或停止状态，停止定时器
        rotationTimer.stop();
    }
}
