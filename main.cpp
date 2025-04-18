#include "mainwindow.h"
#include "global.h"
#include <QApplication>
#include <QLocale>
#include <QTranslator>
#include <QCoreApplication>
#include "Country.h"
QList<Country*> countries;  // 全局国家变量
QList<QMediaPlayer*> musicList; // 全局播放器列表
QList<QAudioOutput*> audioOutputs; // 全局音频输出列表


void initializeCountries() {
    countries.append(new Country("黑龙江", QColor(136, 85, 17),12));
    countries.append(new Country("吉林", QColor(160, 0, 0),12));
    countries.append(new Country("辽宁", QColor(40, 190, 245),15));
    countries.append( new Country("天津", QColor(0, 221, 170),25));
    countries.append( new Country("北京", QColor(136, 136, 136),30));
    countries.append( new Country("河北",QColor(130,0,0),20));
    countries.append( new Country("山东",QColor(255, 119, 30),25));
    countries.append( new Country("山西", QColor(50,160,180),10));
    countries.append( new Country("陕西", QColor(225, 208, 120),15));
    countries.append( new Country("宁夏", QColor(167,234,255),10));
    countries.append( new Country("甘肃",QColor(51, 0,212),12));
    countries.append( new Country("内蒙古", QColor(169, 53, 255),10));
    countries.append( new Country("新疆", QColor(100,200,200),10));
    countries.append( new Country("青海", QColor(100, 180, 150),10));
    countries.append( new Country("西藏", QColor(229, 229, 229),10));
    countries.append( new Country("四川", QColor(17, 100, 0),20));
    countries.append( new Country("河南",QColor(199, 90, 0),20));
    countries.append( new Country("安徽", QColor(208,175,225),20));
    countries.append(new Country("江苏",QColor(68,129,171),30));
    countries.append(new Country("上海", QColor(180,64,255),30));
    countries.append(new Country("湖北", QColor(106,89, 214),20));
    countries.append(new Country("浙江", QColor(200, 0, 0),30));
    countries.append(new Country("重庆", QColor(194,140,24),25));
    countries.append(new Country("台湾", QColor(92,115,149),25));
    countries.append(new Country("海南", QColor(141, 177,193),12));
    countries.append(new Country("江西", QColor(49,187,176),12));
    countries.append(new Country("福建", QColor(255, 0,232),25));
    countries.append(new Country("湖南", QColor(70, 70, 150),20));
    countries.append(new Country("广东",QColor(232, 148,11),30));
    countries.append(new Country("香港",QColor(255,134,77),30));
    countries.append(new Country("澳门", QColor(28,135, 1),25));
    countries.append(new Country("贵州",QColor(211,162,100),10));
    countries.append(new Country("广西",QColor(255,100,120),12));
    countries.append(new Country("云南", QColor(255, 193, 0),10));
}

void initializeMusics() {
    // 初始化音乐列表和音频输出
    for (int i = 0; i < 4; ++i) {
        QMediaPlayer *player = new QMediaPlayer;
        QAudioOutput *audioOutput = new QAudioOutput;
        player->setAudioOutput(audioOutput);
        audioOutput->setVolume(1.0); // 设置音量为100%
        musicList.append(player);
        audioOutputs.append(audioOutput);
    }

    // 设置音乐文件路径
    musicList[0]->setSource(QUrl("qrc:/musicBase/hoi4mainthemeallies.ogg"));
    musicList[1]->setSource(QUrl("qrc:/musicBase/Silicon Dreams.ogg"));
    musicList[2]->setSource(QUrl("qrc:/musicBase/MD_maintheme.ogg"));
    musicList[3]->setSource(QUrl("qrc:/musicBase/TFR_mu_tfr_the_dragons_roar.ogg"));

    // 连接信号和槽，用于循环播放
    for (int i = 0; i < musicList.size(); ++i) {
        QObject::connect(musicList[i], &QMediaPlayer::mediaStatusChanged, [i]() {
            if (musicList[i]->mediaStatus() == QMediaPlayer::EndOfMedia) {
                // 播放下一首音乐
                int nextIndex = (i + 1) % musicList.size();
                musicList[nextIndex]->play();
            }
        });
    }

    // 开始播放第一首音乐
    musicList[0]->play();
}
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    initializeCountries();  // 初始化全局变量
    initializeMusics();
    QTranslator translator;
    const QStringList uiLanguages = QLocale::system().uiLanguages();
    for (const QString &locale : uiLanguages) {
        const QString baseName = "game1_" + QLocale(locale).name();
        if (translator.load(":/i18n/" + baseName)) {
            a.installTranslator(&translator);
            break;
        }
    }
    MainWindow w;
    w.show();

    return a.exec();
}
