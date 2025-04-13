#ifndef GLOBAL_H
#define GLOBAL_H
#include <QList>
#include "Country.h"
#include<QGraphicsScene>
#include<QAudioOutput>
#include<QMediaPlayer>

extern QList<Country*> countries;  // 全局国家
extern QList<QMediaPlayer*> musicList; // 全局播放器列表
extern QList<QAudioOutput*> audioOutputs; // 全局音频输出列表

#endif // GLOBAL_H
