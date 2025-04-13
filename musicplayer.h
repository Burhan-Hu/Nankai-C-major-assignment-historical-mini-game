#ifndef MUSICPLAYER_H
#define MUSICPLAYER_H

#include <QWidget>
#include <QMediaPlayer>
#include <QLabel>
#include <QWidget>
#include <QTimer>

namespace Ui {
class MusicPlayer;
}

class MusicPlayer : public QWidget
{
    Q_OBJECT

public:
    void updateIconRotation(); // 更新图标旋转
    void onStateChanged(QMediaPlayer::PlaybackState state); // 播放器状态改变时的槽函数
    explicit MusicPlayer(QWidget *parent = nullptr);
    ~MusicPlayer();

private:
    QTimer rotationTimer; // 旋转定时器
    int rotationAngle; // 当前旋转角度
    bool eventFilter(QObject *obj, QEvent *event) override;
    Ui::MusicPlayer *ui;
};

#endif // MUSICPLAYER_H
