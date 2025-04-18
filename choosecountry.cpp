#include "choosecountry.h"
#include "ui_choosecountry.h"
#include <QPixmap>
#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QPolygonF>
#include <QMouseEvent>
#include<QDebug>
#include <QGraphicsView>
#include<QGraphicsOpacityEffect>
#include<QWheelEvent>
#include "Region.h"
#include "Country.h"
#include <QApplication>
#include "playerwidget.h"
#include <QShowEvent>
chooseCountry::chooseCountry(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::chooseCountry)
{
    scene = new QGraphicsScene(this);
    ui->setupUi(this);
    this->setWindowTitle("选择你的势力");
    ui->graphicsView->setScene(scene);

    // 禁用滚动条
    ui->graphicsView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->graphicsView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    // 设置变换锚点为鼠标指针位置
    ui->graphicsView->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    // 设置 viewport 的滚动策略
    ui->graphicsView->viewport()->setAutoFillBackground(true);
    ui->graphicsView->viewport()->setAttribute(Qt::WA_TransparentForMouseEvents, false);
    ui->graphicsView->viewport()->setFocusPolicy(Qt::StrongFocus);


    ui->graphicsView->installEventFilter(this);//安装事件过滤器

    loadMap();

    // 创建透明度效果
    ui->scrollArea->setStyleSheet("QScrollArea { background-color:  rgba(120, 120, 120, 70); }");
    ui->scrollAreaWidgetContents->setStyleSheet("QWidget { background-color:  rgba(120, 120, 120, 70); }");
    QGraphicsOpacityEffect *opacityEffect = new QGraphicsOpacityEffect(ui->scrollAreaWidgetContents);
    opacityEffect->setOpacity(0.5);  // 设置透明度为 50%
    //ui->scrollAreaWidgetContents->setGraphicsEffect(opacityEffect);

    //控制滚轮
    connect(ui->controlscroll,&QPushButton::clicked,this,[=](){
        if(!ui->scrollArea->isVisible())
        {
            ui->scrollArea->show();
        }
        else
        {
            ui->scrollArea->hide();
        }
    });
    ui->controlscroll->setStyleSheet(
        "QPushButton {"
         "  border: none;"          // 去掉边框
         "  background-image: url(IconBase/button2.png);"
         "  color: white;"
         "  background-repeat: no-repeat;"  // 图像不重复
         "  background-position: center center;"  // 图像居中
         "  background-attachment: fixed;"  // 图像固定
         "}"
        );


    //创建地块
    QPolygonF  A_heihe= QPolygonF({
        QPointF(629.547,13.304),QPointF(657.485,7.98242),QPointF(675.312,13.5701),QPointF(685.956,18.8917),QPointF(710.169,76.3651),
        QPointF(707.508,83.2832),QPointF(718.418,90.9996),QPointF(670.789,111.754),QPointF(669.459,108.561),QPointF(679.038,92.0639),
        QPointF(677.175,79.292),QPointF(687.286,61.1985),QPointF(679.957,47.6526),QPointF(672.458,53.6999),QPointF(659.88,52.4904),
        QPointF(651.897,54.9094),QPointF(645.366,41.1215),QPointF(644.641,33.381),QPointF(637.868,28.7851),QPointF(634.239,34.8324),
        QPointF(627.466,25.3986),QPointF(631.82,17.1743)
    });
    QPolygonF  A_qiqihaer= QPolygonF({
        QPointF(664.399,111.647),QPointF(651.191,124.606),QPointF(642.469,128.843),QPointF(648.2,135.571),QPointF(656.674,133.578),
        QPointF(658.169,136.07) ,QPointF(651.44,147.035),QPointF(659.415,145.291),QPointF(748.633,105.417),QPointF(735.425,93.4545),
        QPointF(718.418,90.9996),QPointF(670.789,111.754)
    });
    QPolygonF  A_haerbin= QPolygonF({
        QPointF(663.621,149.467),
        QPointF(663.621,156.998),
        QPointF(667.676,161.633),
        QPointF(675.208,160.474),
        QPointF(684.477,160.764),
        QPointF(687.953,165.398),
        QPointF(700.698,165.398),
        QPointF(715.471,159.605),
        QPointF(738.644,152.363),
        QPointF(755.734,125.135),
        QPointF(750.81,119.342),
        QPointF(751.679,111.231),
        QPointF(748.633,105.417),
        QPointF(735.425,93.4545),
        QPointF(659.415,145.291)

    });
    QPolygonF  A_shuangyashan= QPolygonF({
        QPointF(760.226,124.486),
        QPointF(774.71,126.052),
        QPointF(782.539,117.831),
        QPointF(795.849,113.525),
        QPointF(796.241,131.141),
        QPointF(784.105,166.373),
        QPointF(766.489,163.633),
        QPointF(763.357,171.07),
        QPointF(738.644,152.363),
        QPointF(755.734,125.135)
    });
    QPolygonF  A_mudanjiang= QPolygonF({
        QPointF(755.273,174.514),
        QPointF(759.207,187.388),
        QPointF(758.134,197.043),
        QPointF(746.69,195.97),
        QPointF(727.737,191.679),
        QPointF(720.227,181.308),
        QPointF(709.857,181.308),
        QPointF(700.698,165.398),
        QPointF(715.471,159.605),
        QPointF(738.644,152.363),
        QPointF(763.357,171.07)
    });
    QPolygonF  A_yanbian= QPolygonF({
        QPointF(756.925,208.524),
        QPointF(748.387,214.435),
        QPointF(743.462,209.837),
        QPointF(739.521,218.047),
        QPointF(730.655,221.003),
        QPointF(729.341,223.958),
        QPointF(717.519,224.286),
        QPointF(719.818,234.466),
        QPointF(706.026,234.466),
        QPointF(703.07,231.182),
        QPointF(698.473,231.182),
        QPointF(684.681,210.823),
        QPointF(703.727,211.151),
        QPointF(717.519,206.554),
        QPointF(727.737,191.679),
        QPointF(746.69,195.97),
        QPointF(758.134,197.043)

    });
    QPolygonF  A_liaoyuan= QPolygonF({
        QPointF(693.746,178.144),
        QPointF(679.263,197.551),
        QPointF(667.966,210.586),
        QPointF(673.47,208.848),
        QPointF(676.656,214.641),
        QPointF(684.681,210.823),
        QPointF(703.727,211.151),
        QPointF(717.519,206.554),
        QPointF(727.737,191.679),
        QPointF(720.227,181.308),
        QPointF(709.857,181.308),
        QPointF(700.698,165.398)
    });
    QPolygonF  A_jilin= QPolygonF({
        QPointF(660.004,200.132),
        QPointF(654.258,189.599),
        QPointF(652.104,181.699),
        QPointF(658.568,168.053),
        QPointF(663.621,156.998),
        QPointF(667.676,161.633),
        QPointF(675.208,160.474),
        QPointF(684.477,160.764),
        QPointF(687.953,165.398),
        QPointF(700.698,165.398),
        QPointF(693.746,178.144),
        QPointF(679.263,197.551),
        QPointF(667.966,210.586)
    });
    QPolygonF  A_dandong= QPolygonF({
        QPointF(695.231,238.227),
        QPointF(689.967,244.635),
        QPointF(679.44,249.212),
        QPointF(669.829,256.764),
        QPointF(665.252,259.968),
        QPointF(659.073,254.475),
        QPointF(663.65,240.745),
        QPointF(662.506,235.481),
        QPointF(670.744,222.666),
        QPointF(684.681,210.823),
        QPointF(698.473,231.182),
        QPointF(703.07,231.182),


    });
    QPolygonF  A_dalian= QPolygonF({
        QPointF(663.331,262.541),
        QPointF(646.478,267.281),
        QPointF(627.518,280.184),
        QPointF(624.358,279.131),
        QPointF(631.205,274.918),
        QPointF(628.308,267.808),
        QPointF(631.732,260.435),
        QPointF(648.058,255.431),
        QPointF(659.073,254.475),
        QPointF(665.252,259.968)

    });
    QPolygonF  A_shenyang= QPolygonF({
        QPointF(640.348,249.989),
        QPointF(635.883,245.028),
        QPointF(635.387,238.58),
        QPointF(645.804,222.212),
        QPointF(648.78,212.044),
        QPointF(660.004,200.132),
        QPointF(667.966,210.586),
        QPointF(673.47,208.848),
        QPointF(676.656,214.641),
        QPointF(684.681,210.823),
        QPointF(670.744,222.666),
        QPointF(662.506,235.481),
        QPointF(663.65,240.745),
        QPointF(659.073,254.475),
        QPointF(659.073,254.475),
        QPointF(648.058,255.431),
        QPointF(631.732,260.435),


    });
    QPolygonF  A_jinzhou= QPolygonF({
        QPointF(632.785,244.371),
        QPointF(623.305,242.528),
        QPointF(616.722,236.735),
        QPointF(615.405,226.202),
        QPointF(611.719,223.832),
        QPointF(629.625,216.458),
        QPointF(631.995,217.512),
        QPointF(644.108,209.612),
        QPointF(648.78,212.044),
        QPointF(645.804,222.212),
        QPointF(635.387,238.58),

    });
    QPolygonF  A_huludao= QPolygonF({
        QPointF(617.825,252.674),
        QPointF(608.585,258.41),
        QPointF(603.805,249.488),
        QPointF(595.521,242.159),
        QPointF(601.575,235.468),
        QPointF(612.408,232.919),
        QPointF(615.405,226.202),
        QPointF(616.722,236.735),
        QPointF(623.305,242.528)

    });
    QPolygonF  A_tianjin= QPolygonF({
        QPointF(583.764,270.306),
        QPointF(579.964,266.235),
        QPointF(580.507,259.993),
        QPointF(577.793,258.908),
        QPointF(573.451,263.25),
        QPointF(569.38,267.05),
        QPointF(571.551,274.106),
        QPointF(568.566,278.991),
        QPointF(570.194,282.248),
        QPointF(576.708,284.147),
        QPointF(579.964,277.362)

    });
    QPolygonF  A_beijing= QPolygonF({
        QPointF(565.923,267.64),
        QPointF(563.768,270.274),
        QPointF(559.459,267.88),
        QPointF(556.587,269.795),
        QPointF(550.123,262.613),
        QPointF(556.108,257.346),
        QPointF(555.15,252.08),
        QPointF(562.571,244.659),
        QPointF(565.923,240.589),
        QPointF(569.035,245.616),
        QPointF(575.977,247.292),
        QPointF(574.062,252.08),
        QPointF(576.935,255.91),
        QPointF(580.286,255.91),
        QPointF(580.507,259.993),
        QPointF(577.793,258.908),
        QPointF(573.451,263.25),
        QPointF(569.38,267.05)
    });
    QPolygonF  A_tangshan= QPolygonF({
        QPointF(590.101,272.907),
        QPointF(598.241,270.274),
        QPointF(608.585,258.41),
        QPointF(603.805,249.488),
        QPointF(595.521,242.159),
        QPointF(586.75,249.925),
        QPointF(580.286,255.91),
        QPointF(580.507,259.993),
        QPointF(579.964,266.235),
        QPointF(583.764,270.306),
    });
    QPolygonF  A_chengde= QPolygonF({
        QPointF(595.521,237.38),
        QPointF(592.653,238.017),
        QPointF(585.962,229.414),
        QPointF(582.457,216.988),
        QPointF(561.109,223.042),
        QPointF(560.472,234.831),
        QPointF(565.923,240.589),
        QPointF(569.035,245.616),
        QPointF(575.977,247.292),
        QPointF(574.062,252.08),
        QPointF(576.935,255.91),
        QPointF(580.286,255.91),
        QPointF(603.805,249.488),
        QPointF(595.521,242.159)

    });
    QPolygonF  A_zhangjiakou= QPolygonF({
        QPointF(536.669,256.221),
        QPointF(535.089,248.058),
        QPointF(532.456,236.471),
        QPointF(537.459,228.045),
        QPointF(547.729,227.255),
        QPointF(561.109,223.042),
        QPointF(560.472,234.831),
        QPointF(575.977,247.292),
        QPointF(562.571,244.659),
        QPointF(555.15,252.08),
        QPointF(556.108,257.346),
        QPointF(550.123,262.613),

    });
    QPolygonF  A_cangzhou= QPolygonF({
        QPointF(583.877,289.904),
        QPointF(578.85,295.649),
        QPointF(572.865,296.367),
        QPointF(568.796,298.761),
        QPointF(563.289,298.522),
        QPointF(553.474,292.537),
        QPointF(554.911,284.637),
        QPointF(562.093,276.498),
        QPointF(563.768,270.274),
        QPointF(565.923,267.64),
        QPointF(569.38,267.05),
        QPointF(571.551,274.106),
        QPointF(568.566,278.991),
        QPointF(570.194,282.248),
        QPointF(576.708,284.147),
    });
    QPolygonF  A_shijazhuang= QPolygonF({
        QPointF(530.972,260.698),
        QPointF(536.717,268.358),
        QPointF(526.423,276.977),
        QPointF(526.902,280.807),
        QPointF(524.987,286.552),
        QPointF(531.45,293.016),
        QPointF(540.787,294.213),
        QPointF(553.474,292.537),
        QPointF(554.911,284.637),
        QPointF(562.093,276.498),
        QPointF(563.768,270.274),
        QPointF(563.768,270.274),
        QPointF(559.459,267.88),
        QPointF(556.587,269.795),
        QPointF(550.123,262.613),
        QPointF(536.669,256.221),
    });
    QPolygonF  A_handan= QPolygonF({
        QPointF(554.576,304.411),
        QPointF(555.629,308.624),
        QPointF(549.309,321.791),
        QPointF(539.829,322.054),
        QPointF(530.612,323.371),
        QPointF(526.136,317.841),
        QPointF(529.559,314.418),
        QPointF(534.299,300.198),
        QPointF(531.45,293.016),
        QPointF(540.787,294.213),
        QPointF(553.474,292.537),
        QPointF(563.289,298.522),
    });
    QPolygonF  A_binzhou= QPolygonF({
        QPointF(571.464,304.718),
        QPointF(578.775,306.841),
        QPointF(582.785,305.19),
        QPointF(595.757,306.605),
        QPointF(595.757,300.473),
        QPointF(598.115,298.35),
        QPointF(595.521,289.859),
        QPointF(590.568,292.925),
        QPointF(583.877,289.904),
        QPointF(578.85,295.649),
        QPointF(572.865,296.367),
        QPointF(568.796,298.761)
    });
    QPolygonF  A_dezhou= QPolygonF({
        QPointF(551.08,329.643),
        QPointF(553.474,330.361),
        QPointF(559.459,327.967),
        QPointF(564.008,320.067),
        QPointF(571.464,304.718),
        QPointF(568.796,298.761),
        QPointF(563.289,298.522),
        QPointF(554.576,304.411),
        QPointF(555.629,308.624),
        QPointF(549.309,321.791),

    });
    QPolygonF  A_jinan= QPolygonF({
        QPointF(594.171,311.928),
        QPointF(589.862,317.913),
        QPointF(589.144,324.855),
        QPointF(582.441,327.967),
        QPointF(577.653,322.94),
        QPointF(571.668,329.164),
        QPointF(568.317,330.122),
        QPointF(553.474,330.361),
        QPointF(559.459,327.967),
        QPointF(564.008,320.067),
        QPointF(571.464,304.718),
        QPointF(578.775,306.841),
        QPointF(582.785,305.19),
        QPointF(595.757,306.605),

    });
    QPolygonF  A_heze= QPolygonF({
        QPointF(584.117,332.755),
        QPointF(585.792,337.064),
        QPointF(583.159,340.415),
        QPointF(575.02,338.74),
        QPointF(575.259,347.358),
        QPointF(571.668,349.512),
        QPointF(568.317,351.667),
        QPointF(564.008,350.231),
        QPointF(555.868,352.385),
        QPointF(547.25,343.767),
        QPointF(551.32,338.979),
        QPointF(559.938,336.106),
        QPointF(551.08,329.643),
        QPointF(553.474,330.361),
        QPointF(568.317,330.122),
        QPointF(571.668,329.164),
        QPointF(577.653,322.94),
        QPointF(582.441,327.967),

    });
    QPolygonF  A_rizhao= QPolygonF({
        QPointF(583.542,348.387),
        QPointF(586.965,353.127),
        QPointF(590.652,354.181),
        QPointF(594.865,348.651),
        QPointF(599.079,346.807),
        QPointF(603.819,335.484),
        QPointF(596.972,329.164),
        QPointF(589.144,324.855),
        QPointF(582.441,327.967),
        QPointF(584.117,332.755),
        QPointF(585.792,337.064),
        QPointF(583.159,340.415),
        QPointF(575.02,338.74),
        QPointF(575.259,347.358)
    });
    QPolygonF  A_yantai= QPolygonF({
        QPointF(607.363,306.782),
        QPointF(612.323,299.837),
        QPointF(619.763,295.621),
        QPointF(631.419,301.325),
        QPointF(636.875,300.333),
        QPointF(643.572,303.061),
        QPointF(643.324,307.03),
        QPointF(643.324,311.494),
        QPointF(635.635,312.486),
        QPointF(626.459,315.462),
        QPointF(617.283,310.006),
        QPointF(609.595,311.494),
        QPointF(594.171,311.928),
        QPointF(595.757,306.605),
    });
    QPolygonF  A_qindao= QPolygonF({
        QPointF(610.21,330.122),
        QPointF(611.168,326.052),
        QPointF(610.929,319.588),
        QPointF(615.238,324.376),
        QPointF(619.547,324.376),
        QPointF(620.281,316.672),
        QPointF(626.459,315.462),
        QPointF(617.283,310.006),
        QPointF(609.595,311.494),
        QPointF(594.171,311.928),
        QPointF(595.757,306.605),
        QPointF(594.171,311.928),
        QPointF(589.862,317.913),
        QPointF(589.144,324.855),
        QPointF(596.972,329.164),
        QPointF(603.819,335.484),
    });
    QPolygonF  A_datong= QPolygonF({
        QPointF(520.343,283.344),
        QPointF(513.759,277.288),
        QPointF(501.909,280.448),
        QPointF(495.589,295.984),
        QPointF(489.796,298.091),
        QPointF(487.163,295.721),
        QPointF(487.163,291.771),
        QPointF(492.429,286.504),
        QPointF(492.693,275.181),
        QPointF(499.013,269.388),
        QPointF(505.859,265.965),
        QPointF(510.336,256.221),
        QPointF(519.289,254.115),
        QPointF(527.979,253.061),
        QPointF(536.669,256.221),
        QPointF(530.972,260.698),
        QPointF(536.717,268.358),
        QPointF(526.423,276.977),
        QPointF(526.902,280.807),
    });
    QPolygonF  A_taiyuan= QPolygonF({
        QPointF(489.533,304.727),
        QPointF(485.767,310.231),
        QPointF(503.726,311.1),
        QPointF(522.265,305.886),
        QPointF(526.136,317.841),
        QPointF(529.559,314.418),
        QPointF(534.299,300.198),
        QPointF(531.45,293.016),
        QPointF(524.987,286.552),
        QPointF(526.902,280.807),
        QPointF(520.343,283.344),
        QPointF(513.759,277.288),
        QPointF(501.909,280.448),
        QPointF(495.589,295.984),
        QPointF(489.796,298.091),
    });
    QPolygonF  A_changye= QPolygonF({
        QPointF(527.143,334.371),
        QPointF(515.927,341.031),
        QPointF(508.216,339.629),
        QPointF(506.113,319.65),
        QPointF(503.726,311.1),
        QPointF(522.265,305.886),
        QPointF(526.136,317.841),
        QPointF(530.612,323.371),
    });
    QPolygonF  A_yuncheng= QPolygonF({
        QPointF(500.569,345.443),
        QPointF(490.514,351.188),
        QPointF(485.248,352.146),
        QPointF(487.642,332.037),
        QPointF(485.767,310.231),
        QPointF(503.726,311.1),
        QPointF(506.113,319.65),
        QPointF(508.216,339.629),
    });
    QPolygonF  A_yulin= QPolygonF({
        QPointF(491.711,270.513),
        QPointF(482.854,269.555),
        QPointF(472.56,279.61),
        QPointF(466.096,288.228),
        QPointF(462.984,299.24),
        QPointF(450.536,296.367),
        QPointF(443.354,300.198),
        QPointF(445.03,306.182),
        QPointF(446.945,310.013),
        QPointF(455.324,305.943),
        QPointF(460.59,307.858),
        QPointF(470.645,301.395),
        QPointF(480.699,306.422),
        QPointF(485.767,310.231),
        QPointF(489.533,304.727),
        QPointF(489.796,298.091),
        QPointF(487.163,295.721),
        QPointF(487.163,291.771),
        QPointF(492.429,286.504),
        QPointF(492.693,275.181)
    });
    QPolygonF  A_yanan= QPolygonF({
        QPointF(472.56,345.443),
        QPointF(462.745,342.57),
        QPointF(461.787,333.473),
        QPointF(463.463,322.222),
        QPointF(460.112,316.716),
        QPointF(449.099,312.407),
        QPointF(446.945,310.013),
        QPointF(455.324,305.943),
        QPointF(460.59,307.858),
        QPointF(470.645,301.395),
        QPointF(480.699,306.422),
        QPointF(485.767,310.231),
        QPointF(487.642,332.037),
        QPointF(485.248,352.146)
    });
    QPolygonF  A_xian= QPolygonF({
        QPointF(490.112,358.025),
        QPointF(489.243,363.529),
        QPointF(493.009,372.219),
        QPointF(490.402,375.115),
        QPointF(476.208,371.639),
        QPointF(472.153,374.536),
        QPointF(458.828,371.639),
        QPointF(453.614,364.977),
        QPointF(463.753,356.577),
        QPointF(472.56,345.443),
        QPointF(485.248,352.146),
    });
    QPolygonF  A_baoji= QPolygonF({
        QPointF(456.09,341.277),
        QPointF(451.086,341.804),
        QPointF(452.14,346.807),
        QPointF(443.976,348.387),
        QPointF(438.71,345.227),
        QPointF(435.023,345.754),
        QPointF(437.657,360.5),
        QPointF(435.55,367.874),
        QPointF(445.556,364.187),
        QPointF(453.614,364.977),
        QPointF(463.753,356.577),
        QPointF(472.56,345.443),
        QPointF(472.56,345.443),
        QPointF(462.745,342.57),
    });
    QPolygonF  A_hanzhong= QPolygonF({
        QPointF(427.921,368.337),
        QPointF(425.372,373.117),
        QPointF(427.603,379.489),
        QPointF(431.745,382.994),
        QPointF(441.941,382.676),
        QPointF(452.137,389.685),
        QPointF(458.51,388.411),
        QPointF(476.034,397.651),
        QPointF(473.804,383.95),
        QPointF(482.407,383.632),
        QPointF(472.153,374.536),
        QPointF(458.828,371.639),
        QPointF(453.614,364.977),
        QPointF(445.556,364.187),
        QPointF(435.55,367.874)
    });
    QPolygonF  A_yingchuan= QPolygonF({
        QPointF(440.29,309.072),
        QPointF(432.759,316.603),
        QPointF(419.144,313.127),
        QPointF(415.668,307.334),
        QPointF(410.454,305.017),
        QPointF(410.165,299.513),
        QPointF(423.2,296.906),
        QPointF(424.938,289.954),
        QPointF(428.124,279.236),
        QPointF(433.628,272.285),
        QPointF(439.711,274.891),
        QPointF(434.786,286.478),
        QPointF(437.104,289.085),
        QPointF(443.187,290.533),
        QPointF(450.536,296.367),
        QPointF(443.354,300.198),
        QPointF(445.03,306.182),
    });
    QPolygonF  A_guyuan= QPolygonF({
        QPointF(418.275,315.734),
        QPointF(421.172,325.003),
        QPointF(420.303,333.114),
        QPointF(432.469,340.066),
        QPointF(432.759,335.142),
        QPointF(437.393,333.693),
        QPointF(440,326.162),
        QPointF(434.786,324.714),
        QPointF(432.759,316.603),
        QPointF(419.144,313.127)

    });
    QPolygonF  A_qingyang= QPolygonF({
        QPointF(432.469,340.066),
        QPointF(432.759,335.142),
        QPointF(437.393,333.693),
        QPointF(440,326.162),
        QPointF(434.786,324.714),
        QPointF(432.759,316.603),
        QPointF(440.29,309.072),
        QPointF(445.03,306.182),
        QPointF(446.945,310.013),
        QPointF(449.099,312.407),
        QPointF(460.112,316.716),
        QPointF(463.463,322.222),
        QPointF(461.787,333.473),
        QPointF(462.745,342.57),
        QPointF(456.09,341.277),
        QPointF(451.086,341.804),
        QPointF(452.14,346.807),
        QPointF(443.976,348.387),
        QPointF(438.71,345.227),
        QPointF(435.023,345.754)
    });
    QPolygonF  A_tianshui= QPolygonF({
        QPointF(422.048,380.394),
        QPointF(418.457,384.703),
        QPointF(407.445,381.83),
        QPointF(404.094,369.861),
        QPointF(392.603,362.679),
        QPointF(405.77,357.891),
        QPointF(412.233,344.485),
        QPointF(420.303,333.114),
        QPointF(432.469,340.066),
        QPointF(435.023,345.754),
        QPointF(437.657,360.5),
        QPointF(435.55,367.874),
        QPointF(427.921,368.337),
        QPointF(425.372,373.117),
        QPointF(427.603,379.489),
    });
    QPolygonF  A_maqu= QPolygonF({
        QPointF(405.936,333.925),
        QPointF(388.411,329.783),
        QPointF(382.676,336.156),
        QPointF(378.852,342.209),
        QPointF(381.401,343.484),
        QPointF(373.754,346.033),
        QPointF(377.578,355.592),
        QPointF(371.524,356.548),
        QPointF(363.558,353.043),
        QPointF(358.778,357.185),
        QPointF(369.93,366.425),
        QPointF(377.259,371.842),
        QPointF(381.401,370.249),
        QPointF(378.852,363.876),
        QPointF(387.455,357.504),
        QPointF(392.603,362.679),
        QPointF(405.77,357.891),
        QPointF(412.233,344.485)
    });
    QPolygonF  A_lanzhou= QPolygonF({
        QPointF(384.703,315.04),
        QPointF(378.718,303.789),
        QPointF(382.309,296.367),
        QPointF(392.364,294.452),
        QPointF(403.854,301.873),
        QPointF(407.206,298.522),
        QPointF(410.165,299.513),
        QPointF(410.454,305.017),
        QPointF(415.668,307.334),
        QPointF(419.144,313.127),
        QPointF(418.275,315.734),
        QPointF(421.172,325.003),
        QPointF(420.303,333.114),
        QPointF(412.233,344.485),
        QPointF(405.936,333.925),
        QPointF(388.411,329.783)
    });
    QPolygonF  A_jiuquan= QPolygonF({
        QPointF(393.68,286.768),
        QPointF(403.95,276.234),
        QPointF(401.58,269.388),
        QPointF(398.157,268.861),
        QPointF(374.194,274.128),
        QPointF(373.14,281.764),
        QPointF(360.764,274.918),
        QPointF(359.974,270.705),
        QPointF(342.857,261.488),
        QPointF(316.849,266.105),
        QPointF(310.893,272.776),
        QPointF(324.949,280.399),
        QPointF(333.048,275.396),
        QPointF(344.722,286.831),
        QPointF(359.254,290.881),
        QPointF(378.718,303.789),
        QPointF(382.309,296.367),
        QPointF(392.364,294.452)
    });
    QPolygonF  A_dunhuang= QPolygonF({
        QPointF(309.63,256.522),
        QPointF(293.597,261.532),
        QPointF(267.294,246.501),
        QPointF(256.271,250.51),
        QPointF(250.009,273.306),
        QPointF(260.029,275.31),
        QPointF(260.279,278.817),
        QPointF(275.811,281.573),
        QPointF(276.312,287.585),
        QPointF(296.854,291.593),
        QPointF(306.373,289.84),
        QPointF(306.624,284.328),
        QPointF(310.632,284.328),
        QPointF(324.949,280.399),
        QPointF(310.893,272.776),
        QPointF(316.849,266.105),
    });
    QPolygonF  A_yumen= QPolygonF({
        QPointF(284.219,229.414),
        QPointF(297.283,225.909),
        QPointF(296.964,216.032),
        QPointF(300.469,210.615),
        QPointF(313.533,209.978),
        QPointF(320.861,228.14),
        QPointF(317.675,232.282),
        QPointF(326.278,243.434),
        QPointF(326.597,250.125),
        QPointF(346.033,242.159),
        QPointF(352.087,243.753),
        QPointF(352.087,252.674),
        QPointF(342.857,261.488),
        QPointF(316.849,266.105),
        QPointF(309.63,256.522),
        QPointF(293.597,261.532),
        QPointF(267.294,246.501),
    });
    QPolygonF  A_hulunbeier= QPolygonF({
        QPointF(620.879,13.5711),
        QPointF(610.701,25.4459),
        QPointF(611.549,28.4145),
        QPointF(618.334,27.5663),
        QPointF(620.879,39.8652),
        QPointF(615.454,42.595),
        QPointF(600.946,72.0966),
        QPointF(600.946,78.4581),
        QPointF(582.71,89.0605),
        QPointF(567.019,84.3954),
        QPointF(551.751,116.203),
        QPointF(558.537,123.412),
        QPointF(575.5,123.412),
        QPointF(588.223,117.899),
        QPointF(596.281,108.145),
        QPointF(609.852,111.962),
        QPointF(623.423,106.873),
        QPointF(628.937,82.2749),
        QPointF(651.897,54.9094),
        QPointF(645.366,41.1215),
        QPointF(644.641,33.381),
        QPointF(637.868,28.7851),
        QPointF(634.239,34.8324),
        QPointF(627.466,25.3986),
        QPointF(631.82,17.1743)
    });
    QPolygonF  A_arongqi= QPolygonF({
        QPointF(628.937,82.2749),
        QPointF(623.423,106.873),
        QPointF(642.469,128.843),QPointF(651.191,124.606),QPointF(664.399,111.647),
         QPointF(670.789,111.754),QPointF(669.459,108.561),QPointF(679.038,92.0639),
         QPointF(677.175,79.292),QPointF(687.286,61.1985),QPointF(679.957,47.6526),QPointF(672.458,53.6999),QPointF(659.88,52.4904),
         QPointF(651.897,54.9094)

    });
    QPolygonF  A_xinganmeng= QPolygonF({
        QPointF(631.995,146.149),
        QPointF(610.139,138.776),
        QPointF(609.085,131.929),
        QPointF(597.762,126.399),
        QPointF(588.223,117.899),
        QPointF(596.281,108.145),
        QPointF(609.852,111.962),
        QPointF(623.423,106.873),
        QPointF(642.469,128.843),QPointF(648.2,135.571),QPointF(656.674,133.578),
        QPointF(658.169,136.07) ,QPointF(651.44,147.035),QPointF(659.415,145.291),

    });
    QPolygonF  A_wulanhaote= QPolygonF({

        QPointF(597.762,136.453),
        QPointF(607.098,140.523),
        QPointF(603.507,156.562),
        QPointF(589.623,173.32),
        QPointF(591.059,192.232),
        QPointF(610.689,192.471),
        QPointF(625.771,186.247),
        QPointF(652.104,181.699),
        QPointF(658.568,168.053),
        QPointF(663.621,156.998),
        QPointF(663.621,149.467),
        QPointF(659.415,145.291),
        QPointF(631.995,146.149),
        QPointF(610.139,138.776),
    });
    QPolygonF  A_tongliao= QPolygonF({
        QPointF(612.821,211.201),
        QPointF(612.397,197.205),
        QPointF(610.689,192.471),
        QPointF(625.771,186.247),
        QPointF(652.104,181.699),
        QPointF(654.258,189.599),
        QPointF(660.004,200.132),
        QPointF(648.78,212.044),
        QPointF(631.995,217.512),
        QPointF(629.625,216.458),
        QPointF(611.719,223.832),
        QPointF(615.405,226.202),
    });
    QPolygonF  A_chifeng= QPolygonF({
        QPointF(561.746,216.35),
        QPointF(570.031,207.747),
        QPointF(570.031,187.355),
        QPointF(582.776,179.708),
        QPointF(589.623,173.32),
        QPointF(591.059,192.232),
        QPointF(610.689,192.471),
        QPointF(612.397,197.205),
        QPointF(612.821,211.201),
        QPointF(615.405,226.202),
        QPointF(612.408,232.919),
        QPointF(601.575,235.468),
        QPointF(595.521,242.159),
        QPointF(595.521,237.38),
        QPointF(592.653,238.017),
        QPointF(585.962,229.414),
        QPointF(582.457,216.988),
        QPointF(561.109,223.042),
    });
    QPolygonF  A_duolun= QPolygonF({
        QPointF(563.521,205.017),
        QPointF(550.57,202.261),
        QPointF(532.658,209.702),
        QPointF(526.872,225.96),
        QPointF(537.459,228.045),
        QPointF(547.729,227.255),
        QPointF(561.109,223.042),
        QPointF(561.746,216.35),
        QPointF(570.031,207.747),

    });
    QPolygonF  A_xilinguole= QPolygonF({
        QPointF(518.21,218.697),
        QPointF(505.464,206.82),
        QPointF(507.492,192.337),
        QPointF(498.512,181.62),
        QPointF(506.623,168.295),
        QPointF(512.706,168.295),
        QPointF(525.741,174.088),
        QPointF(537.038,167.136),
        QPointF(540.514,161.922),
        QPointF(553.549,161.343),
        QPointF(562.528,156.129),
        QPointF(562.239,150.336),
        QPointF(568.901,142.225),
        QPointF(587.729,136.142),
        QPointF(597.762,136.453),
        QPointF(607.098,140.523),
        QPointF(603.507,156.562),
        QPointF(589.623,173.32),
        QPointF(582.776,179.708),
        QPointF(570.031,187.355),
        QPointF(570.031,207.747),
        QPointF(563.521,205.017),
        QPointF(550.57,202.261),
        QPointF(532.658,209.702),
        QPointF(526.872,225.96),
    });
    QPolygonF  A_huhehaote= QPolygonF({
        QPointF(494.702,200.909),
        QPointF(481.599,213.429),
        QPointF(465.585,217.215),
        QPointF(443.456,217.797),
        QPointF(417.25,229.735),
        QPointF(407.933,231.482),
        QPointF(408.515,238.47),
        QPointF(443.456,251.282),
        QPointF(454.52,244.294),
        QPointF(464.42,243.129),
        QPointF(476.941,254.194),
        QPointF(510.336,256.221),
        QPointF(519.289,254.115),
        QPointF(527.979,253.061),
        QPointF(536.669,256.221),
        QPointF(535.089,248.058),
        QPointF(532.456,236.471),
        QPointF(537.459,228.045),
        QPointF(526.872,225.96),
        QPointF(518.21,218.697),
        QPointF(505.464,206.82),
        QPointF(507.492,192.337),
    });
    QPolygonF  A_wuhai= QPolygonF({
        QPointF(442.157,263.571),
        QPointF(441.2,257.586),
        QPointF(443.456,251.282),
        QPointF(454.52,244.294),
        QPointF(464.42,243.129),
        QPointF(476.941,254.194),
        QPointF(510.336,256.221),
        QPointF(505.859,265.965),
        QPointF(499.013,269.388),
        QPointF(492.693,275.181),
        QPointF(491.711,270.513),
        QPointF(482.854,269.555),
        QPointF(472.56,279.61),
        QPointF(466.096,288.228),
        QPointF(462.984,299.24),
        QPointF(450.536,296.367),
        QPointF(443.187,290.533),
        QPointF(437.104,289.085),
        QPointF(434.786,286.478),
        QPointF(439.711,274.891),

    });
    QPolygonF  A_alashan= QPolygonF({
        QPointF(407.924,227.183),
        QPointF(394.039,228.141),
        QPointF(378.479,221.916),
        QPointF(374.17,214.974),
        QPointF(363.876,210.665),
        QPointF(348.315,210.904),
        QPointF(331.797,211.383),
        QPointF(313.533,209.978),
        QPointF(320.861,228.14),
        QPointF(317.675,232.282),
        QPointF(326.278,243.434),
        QPointF(326.597,250.125),
        QPointF(346.033,242.159),
        QPointF(352.087,243.753),
        QPointF(352.087,252.674),
        QPointF(342.857,261.488),
        QPointF(359.974,270.705),
        QPointF(360.764,274.918),
        QPointF(373.14,281.764),
        QPointF(374.194,274.128),
        QPointF(398.157,268.861),
        QPointF(401.58,269.388),
        QPointF(403.95,276.234),
        QPointF(393.68,286.768),
        QPointF(392.364,294.452),
        QPointF(403.854,301.873),
        QPointF(407.206,298.522),
        QPointF(410.165,299.513),
        QPointF(423.2,296.906),
        QPointF(424.938,289.954),
        QPointF(428.124,279.236),
        QPointF(433.628,272.285),
        QPointF(439.711,274.891),
        QPointF(442.157,263.571),
        QPointF(441.2,257.586),
        QPointF(443.456,251.282),
        QPointF(408.515,238.47),
        QPointF(407.933,231.482)
    });

    QPolygonF  A_hami= QPolygonF({
        QPointF(285.962,185.537),
        QPointF(267.444,175.922),
        QPointF(238.598,172.717),
        QPointF(233.613,181.62),
        QPointF(236.818,189.81),
        QPointF(235.393,216.875),
        QPointF(240.379,223.997),
        QPointF(240.023,232.544),
        QPointF(247.857,238.242),
        QPointF(267.294,246.501),
        QPointF(284.219,229.414),
        QPointF(297.283,225.909),
        QPointF(296.964,216.032),
        QPointF(300.469,210.615),

    });
    QPolygonF  A_tulufan= QPolygonF({
        QPointF(222.723,225.272),
        QPointF(215.076,219.537),
        QPointF(202.331,227.821),
        QPointF(196.595,217.625),
        QPointF(189.585,206.791),
        QPointF(185.125,195.002),
        QPointF(190.541,183.531),
        QPointF(188.629,173.017),
        QPointF(219.537,169.512),
        QPointF(226.865,162.82),
        QPointF(238.598,172.717),
        QPointF(233.613,181.62),
        QPointF(236.818,189.81),
        QPointF(235.393,216.875)
    });
    QPolygonF  A_kumutage= QPolygonF({
        QPointF(228.777,281.67),
        QPointF(222.086,288.042),
        QPointF(236.743,313.214),
        QPointF(229.096,316.4),
        QPointF(233.238,325.003),
        QPointF(230.37,328.827),
        QPointF(223.36,323.729),
        QPointF(216.35,326.278),
        QPointF(200.1,319.587),
        QPointF(170.467,323.092),
        QPointF(152.057,324.407),
        QPointF(142.699,311.694),
        QPointF(154.62,303.63),
        QPointF(149.361,278.386),
        QPointF(163.736,265.764),
        QPointF(178.111,257.7),
        QPointF(183.37,242.623),
        QPointF(188.98,236.312),
        QPointF(202.331,227.821),
        QPointF(215.076,219.537),
        QPointF(222.723,225.272),
        QPointF(235.393,216.875),
        QPointF(240.379,223.997),
        QPointF(240.023,232.544),
        QPointF(247.857,238.242),
        QPointF(267.294,246.501),
        QPointF(256.271,250.51),
        QPointF(250.009,273.306)
    });
    QPolygonF  A_aletai= QPolygonF({
        QPointF(232.056,155.144),
        QPointF(232.716,140.62),
        QPointF(220.503,119.824),
        QPointF(203.998,113.882),
        QPointF(191.124,101.339),
        QPointF(190.794,91.1059),
        QPointF(177.591,95.0671),
        QPointF(174.29,105.96),
        QPointF(164.387,108.271),
        QPointF(160.426,115.863),
        QPointF(162.736,130.717),
        QPointF(179.901,132.038),
        QPointF(185.843,138.309),
        QPointF(184.523,154.814),
        QPointF(188.629,173.017),
        QPointF(219.537,169.512),
        QPointF(226.865,162.82),
    });
    QPolygonF  A_wulumuqi= QPolygonF({
        QPointF(144.617,169.215),
        QPointF(137.832,184.907),
        QPointF(142.073,204.839),
        QPointF(149.282,216.714),
        QPointF(143.769,225.196),
        QPointF(148.434,237.071),
        QPointF(183.37,242.623),
        QPointF(188.98,236.312),
        QPointF(202.331,227.821),
        QPointF(196.595,217.625),
        QPointF(189.585,206.791),
        QPointF(185.125,195.002),
        QPointF(190.541,183.531),
        QPointF(188.629,173.017),
        QPointF(184.523,154.814),
    });
    QPolygonF  A_hetian= QPolygonF({
        QPointF(120.474,234.809),
        QPointF(86.3269,247.087),
        QPointF(76.3514,258.213),
        QPointF(72.5146,277.781),
        QPointF(65.2248,281.234),
        QPointF(79.0371,298.883),
        QPointF(92.082,321.903),
        QPointF(83.6412,320.752),
        QPointF(74.433,325.357),
        QPointF(90.931,335.716),
        QPointF(108.58,339.553),
        QPointF(117.405,334.565),
        QPointF(131.984,326.891),
        QPointF(142.727,331.879),
        QPointF(152.057,324.407),
        QPointF(142.699,311.694),
        QPointF(154.62,303.63),
        QPointF(149.361,278.386),
        QPointF(163.736,265.764),
        QPointF(178.111,257.7),
        QPointF(183.37,242.623),
        QPointF(148.434,237.071),
});
    QPolygonF  A_kelamayi= QPolygonF({
        QPointF(118.847,209.375),
        QPointF(99.3489,201.947),
        QPointF(87.7427,175.95),
        QPointF(111.419,166.665),
        QPointF(122.561,169.914),
        QPointF(122.561,164.808),
        QPointF(118.847,162.022),
        QPointF(129.525,131.382),
        QPointF(136.489,136.489),
        QPointF(157.844,134.167),
        QPointF(162.736,130.717),
        QPointF(179.901,132.038),
        QPointF(185.843,138.309),
        QPointF(184.523,154.814),
        QPointF(144.617,169.215),
        QPointF(137.832,184.907),
        QPointF(142.073,204.839),

    });
    QPolygonF  A_akesu= QPolygonF({
        QPointF(65.1745,260.698),
        QPointF(43.4497,252.008),
        QPointF(48.374,241.001),
        QPointF(58.8019,241.29),
        QPointF(85.451,223.911),
        QPointF(90.665,224.49),
        QPointF(90.3753,210.876),
        QPointF(99.3489,201.947),
        QPointF(118.847,209.375),
        QPointF(142.073,204.839),
        QPointF(149.282,216.714),
        QPointF(143.769,225.196),
        QPointF(148.434,237.071),
        QPointF(120.474,234.809),
        QPointF(86.3269,247.087),
        QPointF(76.3514,258.213),
        QPointF(72.5146,277.781),
    });
    QPolygonF  A_kashi= QPolygonF({
        QPointF(63.1227,336.046),
        QPointF(38.3115,329.844),
        QPointF(36.4871,319.627),
        QPointF(24.8112,311.6),
        QPointF(17.8787,312.695),
        QPointF(17.5138,306.857),
        QPointF(25.1761,302.478),
        QPointF(17.8787,285.694),
        QPointF(8.39204,282.775),
        QPointF(5.1082,268.18),
        QPointF(9.12178,257.964),
        QPointF(20.7977,250.667),
        QPointF(31.0141,247.748),
        QPointF(33.933,254.315),
        QPointF(43.4497,252.008),
        QPointF(65.1745,260.698),
        QPointF(72.5146,277.781),
        QPointF(65.2248,281.234),
        QPointF(79.0371,298.883),
        QPointF(92.082,321.903),
        QPointF(83.6412,320.752),
        QPointF(74.433,325.357),
    });
    QPolygonF  A_xining= QPolygonF({
        QPointF(336.708,332.852),
        QPointF(335.851,322.143),
        QPointF(336.279,306.293),
        QPointF(319.144,299.867),
        QPointF(306.624,284.328),
        QPointF(310.632,284.328),
        QPointF(324.949,280.399),
        QPointF(333.048,275.396),
        QPointF(344.722,286.831),
        QPointF(359.254,290.881),
        QPointF(378.718,303.789),
        QPointF(384.703,315.04),
        QPointF(388.411,329.783),
        QPointF(382.676,336.156),
        QPointF(378.852,342.209),
        QPointF(381.401,343.484),
        QPointF(373.754,346.033),
        QPointF(377.578,355.592),
        QPointF(371.524,356.548),
    });
    QPolygonF  A_dulan= QPolygonF({
        QPointF(315.592,336.632),
        QPointF(310.461,332.526),
        QPointF(295.066,339.198),
        QPointF(258.119,326.882),
        QPointF(233.238,325.003),
        QPointF(229.096,316.4),
        QPointF(236.743,313.214),
        QPointF(222.086,288.042),
        QPointF(228.777,281.67),
        QPointF(250.009,273.306),
        QPointF(260.029,275.31),
        QPointF(260.279,278.817),
        QPointF(275.811,281.573),
        QPointF(276.312,287.585),
        QPointF(296.854,291.593),
        QPointF(306.373,289.84),
        QPointF(306.624,284.328),
        QPointF(319.144,299.867),
        QPointF(336.279,306.293),
        QPointF(335.851,322.143),
    });
    QPolygonF  A_guoluo= QPolygonF({
        QPointF(364.514,371.874),
        QPointF(365.215,381.688),
        QPointF(352.246,378.884),
        QPointF(347.69,377.131),
        QPointF(346.989,379.585),
        QPointF(335.072,371.874),
        QPointF(327.361,357.854),
        QPointF(315.592,336.632),
        QPointF(335.851,322.143),
        QPointF(336.708,332.852),
        QPointF(371.524,356.548),
        QPointF(363.558,353.043),
        QPointF(358.778,357.185),
        QPointF(369.93,366.425),
    });
    QPolygonF  A_yushu= QPolygonF({
        QPointF(216.571,335.064),
        QPointF(211.689,338.17),
        QPointF(216.571,362.135),
        QPointF(221.453,371.899),
        QPointF(269.382,385.212),
        QPointF(280.477,380.774),
        QPointF(291.128,391.869),
        QPointF(300.448,398.97),
        QPointF(312.874,391.869),
        QPointF(316.868,382.993),
        QPointF(314.649,364.798),
        QPointF(320.862,357.253),


        QPointF(327.361,357.854),
        QPointF(315.592,336.632),
        QPointF(310.461,332.526),
        QPointF(295.066,339.198),
        QPointF(258.119,326.882),
        QPointF(233.238,325.003),
        QPointF(230.37,328.827),
        QPointF(223.36,323.729),
        QPointF(216.35,326.278),

    });
    QPolygonF  A_duomula= QPolygonF({
        QPointF(142.752,339.24),
        QPointF(134.882,343.039),
        QPointF(141.395,367.193),
        QPointF(136.781,376.963),
        QPointF(144.109,384.562),
        QPointF(188.346,387.819),
        QPointF(221.453,371.899),
        QPointF(216.571,362.135),
        QPointF(211.689,338.17),
        QPointF(216.571,335.064),
        QPointF(216.35,326.278),
        QPointF(200.1,319.587),
        QPointF(170.467,323.092),
        QPointF(152.057,324.407),
        QPointF(142.727,331.879),
    });
    QPolygonF  A_dila= QPolygonF({
        QPointF(119.436,377.686),
        QPointF(104.639,368.878),
        QPointF(95.1261,363.945),
        QPointF(87.7274,354.08),
        QPointF(75.3962,358.308),
        QPointF(67.9975,353.376),
        QPointF(63.0651,344.215),
        QPointF(63.1227,336.046),
        QPointF(74.433,325.357),
        QPointF(90.931,335.716),
        QPointF(108.58,339.553),
        QPointF(117.405,334.565),
        QPointF(131.984,326.891),
        QPointF(142.727,331.879),
        QPointF(142.752,339.24),
        QPointF(134.882,343.039),
        QPointF(141.395,367.193),
        QPointF(136.781,376.963),
    });
    QPolygonF  A_ali= QPolygonF({
        QPointF(71.0298,360.467),
        QPointF(76.3475,375.28),
        QPointF(81.2854,382.877),
        QPointF(74.4483,384.776),
        QPointF(72.1693,382.117),
        QPointF(66.0919,384.776),
        QPointF(72.5491,403.009),
        QPointF(86.2233,409.846),
        QPointF(103.316,422),
        QPointF(112.432,416.683),
        QPointF(116.231,408.326),
        QPointF(120.789,395.412),
        QPointF(132.564,391.613),
        QPointF(140.54,392.753),
        QPointF(144.109,384.562),
        QPointF(136.781,376.963),
        QPointF(119.436,377.686),
        QPointF(104.639,368.878),
        QPointF(95.1261,363.945),
        QPointF(87.7274,354.08),
        QPointF(75.3962,358.308),
        QPointF(67.9975,353.376),
    });
    QPolygonF  A_renduo= QPolygonF({
        QPointF(144.616,406.347),
        QPointF(153.998,413.789),
        QPointF(155.616,424.141),
        QPointF(178.586,430.612),
        QPointF(170.821,444.847),
        QPointF(163.057,449.7),
        QPointF(155.939,449.053),
        QPointF(143.645,440.318),
        QPointF(142.351,435.788),
        QPointF(137.175,436.435),
        QPointF(125.851,428.024),
        QPointF(112.432,416.683),
        QPointF(116.231,408.326),
        QPointF(120.789,395.412),
        QPointF(132.564,391.613),
        QPointF(140.54,392.753),
    });
    QPolygonF  A_bange= QPolygonF({
        QPointF(176.159,419.9),
        QPointF(196.017,413.814),
        QPointF(234.452,409.01),
        QPointF(233.812,395.878),
        QPointF(240.217,392.675),
        QPointF(230.609,374.099),
        QPointF(221.453,371.899),
        QPointF(188.346,387.819),
        QPointF(144.109,384.562),
        QPointF(140.54,392.753),
        QPointF(144.616,406.347),
        QPointF(153.998,413.789),
        QPointF(155.616,424.141),
    });
    QPolygonF  A_rikaze= QPolygonF({
        QPointF(230.158,414.751),
        QPointF(223.537,423.319),
        QPointF(233.663,438.896),
        QPointF(255.082,450.19),
        QPointF(253.524,456.032),
        QPointF(241.451,457.589),
        QPointF(234.441,455.253),
        QPointF(214.97,452.137),
        QPointF(208.349,462.263),
        QPointF(204.455,463.041),
        QPointF(202.897,452.137),
        QPointF(184.593,457.589),
        QPointF(167.069,454.474),
        QPointF(163.057,449.7),
        QPointF(170.821,444.847),
        QPointF(178.586,430.612),
        QPointF(155.616,424.141),
        QPointF(176.159,419.9),
        QPointF(196.017,413.814),
        QPointF(234.452,409.01),

    });
    QPolygonF  A_naqu= QPolygonF({
        QPointF(285.464,401.727),
        QPointF(264.356,403.067),
        QPointF(248.608,411.443),
        QPointF(234.452,409.01),
        QPointF(233.812,395.878),
        QPointF(240.217,392.675),
        QPointF(230.609,374.099),
        QPointF(269.382,385.212),
        QPointF(280.477,380.774),
        QPointF(291.128,391.869),
        QPointF(300.448,398.97),
    });
    QPolygonF  A_lasa= QPolygonF({
        QPointF(262.805,423.7),
        QPointF(269.125,441.343),
        QPointF(260.171,450.033),
        QPointF(255.082,450.19),
        QPointF(233.663,438.896),
        QPointF(223.537,423.319),
        QPointF(230.158,414.751),
        QPointF(234.452,409.01),
        QPointF(248.608,411.443),
        QPointF(264.356,403.067),
    });
    QPolygonF  A_linzhi= QPolygonF({
        QPointF(276.189,441.973),
        QPointF(275.839,436.365),
        QPointF(280.395,434.262),
        QPointF(288.807,437.767),
        QPointF(297.569,432.159),
        QPointF(303.177,418.139),
        QPointF(300.448,398.97),
        QPointF(285.464,401.727),
        QPointF(264.356,403.067),
        QPointF(262.805,423.7),
        QPointF(269.125,441.343),
    });
    QPolygonF  A_zangnan= QPolygonF({
        QPointF(251.193,459.343),
        QPointF(253.47,460.71),
        QPointF(260.985,459.343),
        QPointF(262.352,461.165),
        QPointF(261.213,462.304),
        QPointF(262.124,464.126),
        QPointF(264.213,468.204),
        QPointF(270.998,466.507),
        QPointF(285.745,453.188),
        QPointF(285.809,450.234),
        QPointF(298.562,450.006),
        QPointF(307.899,453.195),
        QPointF(314.604,454.393),
        QPointF(316.497,448.397),
        QPointF(311.543,445.907),
        QPointF(304.938,442.719),
        QPointF(297.651,432.243),
        QPointF(289.225,437.481),
        QPointF(280.343,434.52),
        QPointF(275.788,436.342),
        QPointF(276.471,441.808),
        QPointF(269.639,441.352),
        QPointF(260.074,450.234),
        QPointF(255.52,450.234),
        QPointF(253.47,455.927)
    });
    QPolygonF  A_changdu= QPolygonF({
        QPointF(322.357,381.603),
        QPointF(329.354,394.665),
        QPointF(334.952,401.196),
        QPointF(335.419,410.993),
        QPointF(337.751,435.251),
        QPointF(331.22,444.115),
        QPointF(332.62,450.646),
        QPointF(324.689,452.046),
        QPointF(317.225,449.247),
        QPointF(304.629,442.716),
        QPointF(297.569,432.159),
        QPointF(303.177,418.139),
        QPointF(300.448,398.97),
        QPointF(312.874,391.869),
        QPointF(316.868,382.993),
    });
    QPolygonF  A_aba= QPolygonF({
        QPointF(401.475,391.337),
        QPointF(394.813,410.454),
        QPointF(375.405,416.248),
        QPointF(351.653,410.744),
        QPointF(351.073,405.24),
        QPointF(334.952,401.196),
        QPointF(329.354,394.665),
        QPointF(322.357,381.603),
        QPointF(316.868,382.993),
        QPointF(314.649,364.798),
        QPointF(320.862,357.253),
        QPointF(327.361,357.854),
        QPointF(335.072,371.874),
        QPointF(346.989,379.585),
        QPointF(347.69,377.131),
        QPointF(352.246,378.884),
        QPointF(365.215,381.688),
        QPointF(364.514,371.874),
        QPointF(369.93,366.425),
        QPointF(377.259,371.842),
        QPointF(381.401,370.249),
        QPointF(378.852,363.876),
        QPointF(387.455,357.504),
        QPointF(392.603,362.679),
        QPointF(404.094,369.861),
        QPointF(407.445,381.83),
    });
    QPolygonF  A_kangding= QPolygonF({
        QPointF(387.857,430.062),
        QPointF(378.994,438.924),
        QPointF(347.341,444.411),
        QPointF(337.751,435.251),
        QPointF(335.419,410.993),
        QPointF(334.952,401.196),
        QPointF(351.073,405.24),
        QPointF(351.653,410.744),
        QPointF(375.405,416.248),

    });
    QPolygonF  A_guangyuan= QPolygonF({
        QPointF(402.897,413.957),
        QPointF(413.957,415.01),
        QPointF(426.86,394.734),
        QPointF(426.86,388.414),
        QPointF(422.048,380.394),
        QPointF(418.457,384.703),
        QPointF(407.445,381.83),
        QPointF(401.475,391.337),
        QPointF(394.813,410.454),

    });
    QPolygonF  A_dazhou= QPolygonF({
        QPointF(458.797,398.512),
        QPointF(453.189,410.078),
        QPointF(448.282,411.129),
        QPointF(442.323,423.046),
        QPointF(437.416,422.696),
        QPointF(426.902,418.139),
        QPointF(421.995,420.943),
        QPointF(413.957,415.01),
        QPointF(426.86,394.734),
        QPointF(426.86,388.414),
        QPointF(422.048,380.394),
        QPointF(427.603,379.489),
        QPointF(431.745,382.994),
        QPointF(441.941,382.676),
        QPointF(452.137,389.685),
        QPointF(458.51,388.411),
    });
    QPolygonF  A_chengdu= QPolygonF({
        QPointF(398.607,435.25),
        QPointF(406.254,438.436),
        QPointF(418.681,434.612),
        QPointF(421.995,420.943),
        QPointF(413.957,415.01),
        QPointF(402.897,413.957),
        QPointF(394.813,410.454),
        QPointF(375.405,416.248),
        QPointF(387.857,430.062),
    });
    QPolygonF  A_panzhihua= QPolygonF({
        QPointF(349.857,454.049),
        QPointF(352.724,459.147),
        QPointF(358.778,457.235),
        QPointF(367.381,478.583),
        QPointF(370.249,483.044),
        QPointF(375.666,484.956),
        QPointF(388.73,480.814),
        QPointF(387.455,469.662),
        QPointF(393.19,459.784),
        QPointF(395.102,453.412),
        QPointF(404.661,446.083),
        QPointF(406.254,438.436),
        QPointF(398.607,435.25),
        QPointF(387.857,430.062),
        QPointF(378.994,438.924),
        QPointF(347.341,444.411),
        QPointF(337.751,435.251),
        QPointF(331.22,444.115),


    });
    QPolygonF  A_luzhou= QPolygonF({
        QPointF(405.872,454.24),
        QPointF(410.428,457.044),
        QPointF(415.686,454.24),
        QPointF(418.139,460.549),
        QPointF(431.107,458.096),
        QPointF(430.407,453.89),
        QPointF(425.85,452.838),
        QPointF(422.345,449.684),
        QPointF(430.757,442.674),
        QPointF(418.681,434.612),
        QPointF(406.254,438.436),
        QPointF(404.661,446.083),

    });
    QPolygonF  A_anyang= QPolygonF({
        QPointF(527.596,333.492),
        QPointF(531.134,345.048),
        QPointF(547.407,343.633),
        QPointF(551.888,338.916),
        QPointF(560.143,335.85),
        QPointF(551.888,329.954),
        QPointF(549.294,321.935),
        QPointF(530.662,323.35),
    });
    QPolygonF  A_luoyang= QPolygonF({
        QPointF(521.156,353.343),
        QPointF(512.299,363.876),
        QPointF(502.245,363.158),
        QPointF(489.317,363.637),
        QPointF(490.275,358.131),
        QPointF(485.726,352.146),
        QPointF(490.514,350.47),
        QPointF(500.09,345.443),
        QPointF(508.469,339.937),
        QPointF(516.369,341.134),
        QPointF(527.596,333.492),
        QPointF(531.134,345.048),
    });
    QPolygonF  A_nanyang= QPolygonF({
        QPointF(523.79,371.058),
        QPointF(528.099,379.197),
        QPointF(528.578,387.097),
        QPointF(523.79,388.055),
        QPointF(510.863,388.773),
        QPointF(500.808,383.267),
        QPointF(493.387,372.255),
        QPointF(489.317,363.637),
        QPointF(502.245,363.158),
        QPointF(512.299,363.876),
    });
    QPolygonF  A_zhengzhou= QPolygonF({
        QPointF(538.405,365.289),
        QPointF(540.787,356.819),
        QPointF(555.875,352.054),
        QPointF(547.407,343.633),
        QPointF(531.134,345.048),
        QPointF(521.156,353.343),
        QPointF(512.299,363.876),
        QPointF(523.79,371.058),
    });
    QPolygonF  A_zhoukou= QPolygonF({

        QPointF(560.417,350.709),
        QPointF(563.529,356.455),
        QPointF(567.359,357.412),
        QPointF(567.359,363.158),
        QPointF(561.374,366.03),
        QPointF(558.502,364.115),
        QPointF(558.262,361.721),
        QPointF(553.714,362.2),
        QPointF(554.432,367.946),
        QPointF(550.841,369.861),
        QPointF(538.405,365.289),
        QPointF(540.787,356.819),
        QPointF(555.875,352.054),
    });
    QPolygonF  A_xinyang= QPolygonF({

        QPointF(531.734,397.133),
        QPointF(536.975,396.895),
        QPointF(541.025,400.945),
        QPointF(546.743,399.039),
        QPointF(552.222,401.898),
        QPointF(554.128,399.039),
        QPointF(556.748,398.086),
        QPointF(557.463,384.745),
        QPointF(552.937,385.46),
        QPointF(545.313,375.93),
        QPointF(550.078,375.216),
        QPointF(550.841,369.861),
        QPointF(538.405,365.289),
        QPointF(523.79,371.058),
        QPointF(528.099,379.197),
        QPointF(528.578,387.097),
    });
    QPolygonF  A_fuyang= QPolygonF({

        QPointF(565.444,399.545),
        QPointF(572.865,392.842),
        QPointF(566.162,372.015),
        QPointF(561.374,366.03),
        QPointF(558.502,364.115),
        QPointF(558.262,361.721),
        QPointF(553.714,362.2),
        QPointF(554.432,367.946),
        QPointF(550.841,369.861),
        QPointF(550.078,375.216),
        QPointF(545.313,375.93),
        QPointF(552.937,385.46),
        QPointF(557.463,384.745),
        QPointF(556.748,398.086),
    });
    QPolygonF  A_hefei= QPolygonF({

        QPointF(578.371,398.109),
        QPointF(589.144,393.561),
        QPointF(589.383,391.885),
        QPointF(593.932,384.942),
        QPointF(599.677,385.421),
        QPointF(602.789,381.591),
        QPointF(596.804,378),
        QPointF(591.059,382.07),
        QPointF(585.074,372.973),
        QPointF(587.229,365.312),
        QPointF(578.132,360.046),
        QPointF(573.823,360.046),
        QPointF(568.556,351.428),
        QPointF(564.247,349.991),
        QPointF(560.417,350.709),
        QPointF(563.529,356.455),
        QPointF(567.359,357.412),
        QPointF(567.359,363.158),
        QPointF(561.374,366.03),
        QPointF(566.162,372.015),
        QPointF(572.865,392.842),

    });
    QPolygonF  A_anqing= QPolygonF({

        QPointF(583.488,403.823),
        QPointF(578.168,418.815),
        QPointF(574.541,426.311),
        QPointF(568.979,430.18),
        QPointF(568.737,424.377),
        QPointF(561,427.52),
        QPointF(556.405,413.254),
        QPointF(559.549,408.901),
        QPointF(552.294,405.032),
        QPointF(552.222,401.898),
        QPointF(554.128,399.039),
        QPointF(556.748,398.086),
        QPointF(565.444,399.545),
        QPointF(572.865,392.842),
        QPointF(578.371,398.109),
    });
    QPolygonF  A_xuancheng= QPolygonF({

        QPointF(588.426,433.06),
        QPointF(605.183,408.642),
        QPointF(603.029,404.812),
        QPointF(596.086,406.009),
        QPointF(593.453,404.573),
        QPointF(596.086,400.742),
        QPointF(589.144,393.561),
        QPointF(578.371,398.109),
        QPointF(583.488,403.823),
        QPointF(578.168,418.815),
        QPointF(574.541,426.311),
    });
    QPolygonF  A_xuzhou= QPolygonF({

        QPointF(575.259,347.118),
        QPointF(583.877,348.555),
        QPointF(586.989,352.624),
        QPointF(590.82,354.061),
        QPointF(598.72,362.679),
        QPointF(593.692,366.03),
        QPointF(587.229,365.312),
        QPointF(578.132,360.046),
        QPointF(573.823,360.046),
        QPointF(568.556,351.428),


    });
    QPolygonF  A_lianyungang= QPolygonF({

        QPointF(607.098,367.706),
        QPointF(618.35,365.791),
        QPointF(613.801,354.061),
        QPointF(599.916,345.922),
        QPointF(595.129,348.555),
        QPointF(590.82,354.061),
        QPointF(598.72,362.679),

    });
    QPolygonF  A_yangzhou= QPolygonF({

        QPointF(610.929,376.803),
        QPointF(617.392,389.491),
        QPointF(611.168,390.448),
        QPointF(606.619,383.985),
        QPointF(599.677,385.421),
        QPointF(602.789,381.591),
        QPointF(596.804,378),
        QPointF(591.059,382.07),
        QPointF(585.074,372.973),
        QPointF(587.229,365.312),
        QPointF(593.692,366.03),
        QPointF(598.72,362.679),
        QPointF(607.098,367.706),
    });
    QPolygonF  A_nanjing= QPolygonF({

        QPointF(608.822,397.894),
        QPointF(603.029,404.812),
        QPointF(596.086,406.009),
        QPointF(593.453,404.573),
        QPointF(596.086,400.742),
        QPointF(589.144,393.561),
        QPointF(589.383,391.885),
        QPointF(593.932,384.942),
        QPointF(599.677,385.421),
        QPointF(606.619,383.985),
        QPointF(611.168,390.448),
    });
    QPolygonF  A_nantong= QPolygonF({

        QPointF(624.574,377.042),
        QPointF(624.095,380.155),
        QPointF(636.783,393.8),
        QPointF(637.74,397.87),
        QPointF(635.346,399.306),
        QPointF(625.053,394.279),
        QPointF(621.701,389.251),
        QPointF(617.392,389.491),
        QPointF(610.929,376.803),
        QPointF(607.098,367.706),
        QPointF(618.35,365.791),
    });
    QPolygonF  A_suzhou= QPolygonF({

        QPointF(629.122,398.348),
        QPointF(625.531,399.067),
        QPointF(626.728,403.376),
        QPointF(622.659,405.53),
        QPointF(622.419,408.642),
        QPointF(616.435,410.557),
        QPointF(609.971,406.966),
        QPointF(605.183,408.642),
        QPointF(603.029,404.812),
        QPointF(608.822,397.894),
        QPointF(611.168,390.448),
        QPointF(617.392,389.491),
        QPointF(621.701,389.251),
        QPointF(625.053,394.279),
    });
    QPolygonF  A_shanghai= QPolygonF({

        QPointF(626.544,412.772),
        QPointF(632.048,410.454),
        QPointF(637.841,408.427),
        QPointF(636.682,404.371),
        QPointF(629.122,398.348),
        QPointF(625.531,399.067),
        QPointF(626.728,403.376),
        QPointF(622.659,405.53),
        QPointF(622.419,408.642),
    });
    QPolygonF  A_shennongjia= QPolygonF({

        QPointF(490.514,374.888),
        QPointF(476.39,371.536),
        QPointF(472.799,374.409),
        QPointF(482.614,383.267),
        QPointF(474.236,384.224),
        QPointF(476.151,397.151),
        QPointF(475.911,400.264),
        QPointF(494.823,403.854),
        QPointF(500.329,407.924),
        QPointF(507.032,400.742),
        QPointF(505.117,394.518),
        QPointF(510.863,388.773),
        QPointF(500.808,383.267),
        QPointF(493.387,372.255),
    });
    QPolygonF  A_xiangyang= QPolygonF({

        QPointF(530.349,415.8),
        QPointF(514.549,411.85),
        QPointF(500.329,407.924),
        QPointF(507.032,400.742),
        QPointF(505.117,394.518),
        QPointF(510.863,388.773),
        QPointF(523.79,388.055),
        QPointF(528.578,387.097),
        QPointF(531.734,397.133),
        QPointF(536.975,396.895),
        QPointF(541.025,400.945),
    });
    QPolygonF  A_wuhan= QPolygonF({

        QPointF(527.381,427.315),
        QPointF(529.056,430.906),
        QPointF(527.381,434.497),
        QPointF(527.62,439.045),
        QPointF(533.126,439.524),
        QPointF(535.999,433.778),
        QPointF(544.856,433.06),
        QPointF(551.559,427.794),
        QPointF(561,427.52),
        QPointF(556.405,413.254),
        QPointF(559.549,408.901),
        QPointF(552.294,405.032),
        QPointF(552.222,401.898),
        QPointF(546.743,399.039),
        QPointF(541.025,400.945),
        QPointF(530.349,415.8),
    });
    QPolygonF  A_jingzhou= QPolygonF({

        QPointF(490.691,422.717),
        QPointF(503.437,425.903),
        QPointF(509.455,429.798),
        QPointF(520.43,431.568),
        QPointF(527.381,427.315),
        QPointF(530.349,415.8),
        QPointF(514.549,411.85),
        QPointF(500.329,407.924),

    });
    QPolygonF  A_yichang= QPolygonF({

        QPointF(482.002,406.689),
        QPointF(481.422,412.192),
        QPointF(472.153,416.827),
        QPointF(462.594,415.958),
        QPointF(461.146,420.593),
        QPointF(460.566,428.703),
        QPointF(470.415,436.524),
        QPointF(481.422,427.545),
        QPointF(487.795,429.862),
        QPointF(486.926,424.938),
        QPointF(490.691,422.717),
        QPointF(500.329,407.924),
        QPointF(494.823,403.854),
        QPointF(475.911,400.264),
    });
    QPolygonF  A_hangzhou= QPolygonF({

        QPointF(603.029,435.933),
        QPointF(614.28,432.342),
        QPointF(620.983,419.175),
        QPointF(619.068,416.303),
        QPointF(621.222,414.866),
        QPointF(624.813,415.106),
        QPointF(626.544,412.772),
        QPointF(622.419,408.642),
        QPointF(616.435,410.557),
        QPointF(609.971,406.966),
        QPointF(605.183,408.642),
        QPointF(588.426,433.06),
    });
    QPolygonF  A_ningbo= QPolygonF({

        QPointF(625.154,419.318),
        QPointF(628.34,416.45),
        QPointF(641.404,424.098),
        QPointF(636.624,427.921),
        QPointF(638.536,435.25),
        QPointF(631.208,435.25),
        QPointF(634.713,439.073),
        QPointF(625.472,438.117),
        QPointF(614.28,432.342),
        QPointF(620.983,419.175),
    });
    QPolygonF  A_jinghua= QPolygonF({

        QPointF(585.701,437.683),
        QPointF(590.336,451.587),
        QPointF(593.812,453.035),
        QPointF(596.129,462.304),
        QPointF(603.081,463.463),
        QPointF(605.688,460.566),
        QPointF(615.826,443.476),
        QPointF(614.28,432.342),
        QPointF(614.28,432.342),
        QPointF(603.029,435.933),
        QPointF(588.426,433.06),
    });
    QPolygonF  A_wenzhou= QPolygonF({

        QPointF(632.288,448.248),
        QPointF(621.754,461.122),
        QPointF(617.073,465.511),
        QPointF(614.44,463.756),
        QPointF(610.051,464.926),
        QPointF(605.688,460.566),
        QPointF(615.826,443.476),
        QPointF(614.28,432.342),
        QPointF(625.472,438.117),
        QPointF(634.713,439.073),
    });
    QPolygonF  A_wanzhou= QPolygonF({

        QPointF(450.863,423.779),
        QPointF(442.323,423.046),
        QPointF(448.282,411.129),
        QPointF(453.189,410.078),
        QPointF(458.797,398.512),
        QPointF(459.147,389.048),
        QPointF(476.151,397.151),
        QPointF(475.911,400.264),
        QPointF(482.002,406.689),
        QPointF(481.422,412.192),
        QPointF(472.153,416.827),
        QPointF(462.594,415.958),
        QPointF(461.146,420.593),
        QPointF(460.566,428.703),
    });
    QPolygonF  A_chongqing= QPolygonF({

        QPointF(434.294,446.083),
        QPointF(438.436,446.083),
        QPointF(447.995,437.48),
        QPointF(457.235,439.711),
        QPointF(458.828,444.809),
        QPointF(461.377,445.765),
        QPointF(463.608,452.137),
        QPointF(469.025,450.225),
        QPointF(470.936,447.039),
        QPointF(470.415,436.524),
        QPointF(460.566,428.703),
        QPointF(450.863,423.779),
        QPointF(442.323,423.046),
        QPointF(437.416,422.696),
        QPointF(426.902,418.139),
        QPointF(421.995,420.943),
        QPointF(418.681,434.612),
        QPointF(430.757,442.674),
    });
    QPolygonF  A_taibei= QPolygonF({

        QPointF(630.713,496.26),
        QPointF(623.771,500.09),
        QPointF(618.983,509.187),
        QPointF(625.531,510.863),
        QPointF(628.883,506.554),
        QPointF(635.586,505.357),
        QPointF(637.022,500.569),
    });
    QPolygonF  A_taizhong= QPolygonF({

        QPointF(619.369,509.223),
        QPointF(614.661,515.038),
        QPointF(611.338,524.453),
        QPointF(620.261,525.837),
        QPointF(624.415,520.022),
        QPointF(625.245,510.608),
    });
    QPolygonF  A_gaoxiong= QPolygonF({

        QPointF(611.707,524.635),
        QPointF(611.554,526.941),
        QPointF(617.166,535.877),
        QPointF(618.608,536.165),
        QPointF(620.337,543.083),
        QPointF(623.796,543.948),
        QPointF(624.661,536.165),
        QPointF(628.697,529.535),
        QPointF(620.337,525.5),
    });
    QPolygonF  A_hualian= QPolygonF({

        QPointF(635.423,505.712),
        QPointF(636.408,508.01),
        QPointF(633.453,512.608),
        QPointF(632.468,520.161),
        QPointF(629.512,529.027),
        QPointF(620.974,525.743),
        QPointF(624.587,520.817),
        QPointF(625.9,511.294),
        QPointF(629.184,506.368),
    });
    QPolygonF  A_haikou= QPolygonF({

        QPointF(490.391,572.376),
        QPointF(477.739,572.629),
        QPointF(479.764,582.751),
        QPointF(487.861,590.595),
        QPointF(489.885,585.534),
        QPointF(495.958,577.184),
        QPointF(492.669,571.364),
    });
    QPolygonF  A_sanya= QPolygonF({

        QPointF(478.407,573.551),
        QPointF(473.032,574.895),
        QPointF(464.163,583.496),
        QPointF(463.356,586.184),
        QPointF(466.582,593.978),
        QPointF(474.107,596.397),
        QPointF(480.826,595.322),
        QPointF(488.083,590.753),
        QPointF(480.02,582.69),
    });
    QPolygonF  A_nanchang= QPolygonF({

        QPointF(588.361,454.325),
        QPointF(581.864,457.935),
        QPointF(578.014,456.972),
        QPointF(571.516,462.026),
        QPointF(562.613,447.588),
        QPointF(565.741,432.187),
        QPointF(568.979,430.18),
        QPointF(574.541,426.311),
        QPointF(588.426,433.06),
        QPointF(585.701,437.683),
        QPointF(590.336,451.587),
    });
    QPolygonF  A_jiujiang= QPolygonF({

        QPointF(548.447,451.015),
        QPointF(535.041,450.296),
        QPointF(533.126,439.524),
        QPointF(535.999,433.778),
        QPointF(544.856,433.06),
        QPointF(551.559,427.794),
        QPointF(561,427.52),
        QPointF(568.737,424.377),
        QPointF(568.979,430.18),
        QPointF(565.741,432.187),
        QPointF(562.613,447.588),
    });
    QPolygonF  A_jian= QPolygonF({

        QPointF(528.338,462.505),
        QPointF(532.169,475.193),
        QPointF(534.562,482.614),
        QPointF(548.687,480.22),
        QPointF(552.277,473.039),
        QPointF(566.641,477.827),
        QPointF(565.444,473.039),
        QPointF(574.062,465.857),
        QPointF(571.516,462.026),
        QPointF(562.613,447.588),
        QPointF(548.447,451.015),
        QPointF(535.041,450.296),
    });
    QPolygonF  A_ganzhou= QPolygonF({
        QPointF(563.05,481.417),
        QPointF(564.726,485.248),
        QPointF(559.459,490.993),
        QPointF(556.587,506.793),
        QPointF(554.432,507.032),
        QPointF(550.362,504.16),
        QPointF(538.393,508.229),
        QPointF(535.281,505.596),
        QPointF(542.702,498.175),
        QPointF(539.35,494.345),
        QPointF(533.844,495.781),
        QPointF(532.169,492.19),
        QPointF(532.169,475.193),
        QPointF(534.562,482.614),
        QPointF(548.687,480.22),
        QPointF(552.277,473.039),
        QPointF(566.641,477.827),
    });
    QPolygonF  A_nanping= QPolygonF({
        QPointF(596.565,469.208),
        QPointF(587.947,482.614),
        QPointF(575.738,482.614),
        QPointF(566.641,477.827),
        QPointF(565.444,473.039),
        QPointF(574.062,465.857),
        QPointF(571.516,462.026),
        QPointF(578.014,456.972),
        QPointF(581.864,457.935),
        QPointF(588.361,454.325),
        QPointF(590.336,451.587),
        QPointF(593.812,453.035),
        QPointF(596.129,462.304),
        QPointF(603.081,463.463),
    });
    QPolygonF  A_longyan= QPolygonF({
        QPointF(557.065,503.202),
        QPointF(563.529,503.92),
        QPointF(568.796,506.314),
        QPointF(586.75,492.429),
        QPointF(587.947,482.614),
        QPointF(575.738,482.614),
        QPointF(566.641,477.827),
        QPointF(563.05,481.417),
        QPointF(564.726,485.248),
        QPointF(559.459,490.993),
        QPointF(556.587,506.793),
    });
    QPolygonF  A_fuzhou= QPolygonF({
        QPointF(597.044,496.499),
        QPointF(603.029,492.429),
        QPointF(605.901,487.881),
        QPointF(607.098,479.263),
        QPointF(609.732,473.996),
        QPointF(617.073,465.511),
        QPointF(614.44,463.756),
        QPointF(610.051,464.926),
        QPointF(605.688,460.566),
        QPointF(603.081,463.463),
        QPointF(596.565,469.208),
        QPointF(587.947,482.614),
        QPointF(586.75,492.429),
    });
    QPolygonF  A_xaimen= QPolygonF({
        QPointF(597.762,499.611),
        QPointF(592.017,506.075),
        QPointF(578.371,514.214),
        QPointF(579.808,519.72),
        QPointF(572.037,519.333),
        QPointF(570.922,515.542),
        QPointF(568.796,506.314),
        QPointF(586.75,492.429),
        QPointF(597.044,496.499),
    });
    QPolygonF  A_yueyang= QPolygonF({
        QPointF(522.832,439.284),
        QPointF(509.905,444.072),
        QPointF(500.329,450.775),
        QPointF(488.839,447.424),
        QPointF(470.415,436.524),
        QPointF(481.422,427.545),
        QPointF(487.795,429.862),
        QPointF(486.926,424.938),
        QPointF(490.691,422.717),
        QPointF(503.437,425.903),
        QPointF(509.455,429.798),
        QPointF(520.43,431.568),
        QPointF(527.381,427.315),
        QPointF(529.056,430.906),
        QPointF(527.381,434.497),
    });
    QPolygonF  A_changsha= QPolygonF({
        QPointF(502.245,466.336),
        QPointF(520.678,465.139),
        QPointF(528.338,462.505),
        QPointF(535.041,450.296),
        QPointF(533.126,439.524),
        QPointF(527.62,439.045),
        QPointF(527.381,434.497),
        QPointF(522.832,439.284),
        QPointF(509.905,444.072),
        QPointF(500.329,450.775),
    });
    QPolygonF  A_zhangjiajie= QPolygonF({
        QPointF(471.842,461.069),
        QPointF(464.899,466.575),
        QPointF(466.814,468.73),
        QPointF(473.039,468.49),
        QPointF(471.363,475.193),
        QPointF(472.799,484.53),
        QPointF(493.626,479.263),
        QPointF(502.245,466.336),
        QPointF(500.329,450.775),
        QPointF(488.839,447.424),
        QPointF(470.415,436.524),
        QPointF(469.025,450.225),
        QPointF(463.608,452.137),
    });
    QPolygonF  A_hengyang= QPolygonF({
        QPointF(526.853,496.81),
        QPointF(522.945,492.658),
        QPointF(519.77,494.123),
        QPointF(520.747,500.718),
        QPointF(510.732,498.031),
        QPointF(510.244,500.962),
        QPointF(505.847,503.649),
        QPointF(500.229,503.405),
        QPointF(499.252,498.275),
        QPointF(497.298,498.275),
        QPointF(493.879,499.985),
        QPointF(493.39,497.543),
        QPointF(497.543,492.902),
        QPointF(498.764,487.04),
        QPointF(493.626,479.263),
        QPointF(502.245,466.336),
        QPointF(520.678,465.139),
        QPointF(528.338,462.505),
        QPointF(532.169,475.193),
        QPointF(532.169,492.19),
    });
    QPolygonF  A_shantou= QPolygonF({
        QPointF(566.402,525.705),
        QPointF(552.996,528.099),
        QPointF(537.914,520.438),
        QPointF(538.393,508.229),
        QPointF(550.362,504.16),
        QPointF(554.432,507.032),
        QPointF(556.587,506.793),
        QPointF(557.065,503.202),
        QPointF(563.529,503.92),
        QPointF(568.796,506.314),
        QPointF(572.037,519.333),
        QPointF(570.922,515.542),
    });
    QPolygonF  A_shaoguan= QPolygonF({
        QPointF(507.578,510.324),
        QPointF(504.832,512.612),
        QPointF(506.434,516.045),
        QPointF(514.443,523.597),
        QPointF(519.478,516.274),
        QPointF(525.428,516.045),
        QPointF(535.281,505.596),
        QPointF(542.702,498.175),
        QPointF(539.35,494.345),
        QPointF(533.844,495.781),
        QPointF(532.169,492.19),
        QPointF(526.853,496.81),
        QPointF(522.945,492.658),
        QPointF(519.77,494.123),
        QPointF(520.747,500.718),
        QPointF(510.732,498.031),
        QPointF(510.244,500.962),
        QPointF(505.847,503.649),
    });
    QPolygonF  A_shenzhen= QPolygonF({
        QPointF(528.099,524.987),
        QPointF(531.69,534.323),
        QPointF(536.478,532.647),
        QPointF(541.026,533.605),
        QPointF(547.729,529.296),
        QPointF(551.559,529.775),
        QPointF(552.996,528.099),
        QPointF(537.914,520.438),
        QPointF(538.393,508.229),
        QPointF(535.281,505.596),
        QPointF(525.428,516.045),
    });
    QPolygonF  A_guangzhou= QPolygonF({
        QPointF(528.578,534.802),
        QPointF(525.944,535.759),
        QPointF(527.141,540.547),
        QPointF(520.199,539.59),
        QPointF(514.443,523.597),
        QPointF(519.478,516.274),
        QPointF(525.428,516.045),
        QPointF(528.099,524.987),
    });
    QPolygonF  A_maoming= QPolygonF({
        QPointF(519.96,543.181),
        QPointF(513.735,544.856),
        QPointF(500.808,547.968),
        QPointF(489.317,541.265),
        QPointF(490.036,536.238),
        QPointF(498.175,531.929),
        QPointF(498.893,522.832),
        QPointF(500.569,518.044),
        QPointF(506.434,516.045),
        QPointF(514.443,523.597),
        QPointF(520.199,539.59),
    });
    QPolygonF  A_zhanjiang= QPolygonF({
        QPointF(485.168,541.824),
        QPointF(484.104,545.548),
        QPointF(480.114,545.548),
        QPointF(480.38,550.07),
        QPointF(476.124,556.72),
        QPointF(482.242,568.157),
        QPointF(484.902,568.955),
        QPointF(488.36,564.167),
        QPointF(488.12,554.671),
        QPointF(488.892,551.932),
        QPointF(500.808,547.968),
        QPointF(489.317,541.265),
        QPointF(490.036,536.238),
    });
    QPolygonF  A_xianggang= QPolygonF({
        QPointF(538.872,535.999),
        QPointF(533.365,539.59),
        QPointF(530.732,536.717),
        QPointF(531.69,534.323),
        QPointF(536.478,532.647),
    });
    QPolygonF  A_aomen= QPolygonF({
        QPointF(528.578,534.802),
        QPointF(525.944,535.759),
        QPointF(527.141,540.547),
        QPointF(529.535,538.393)
    });
    QPolygonF  A_zunyi= QPolygonF({
        QPointF(450.775,469.208),
        QPointF(437.369,466.575),
        QPointF(431.624,463.463),
        QPointF(431.107,458.096),
        QPointF(430.407,453.89),
        QPointF(425.85,452.838),
        QPointF(422.345,449.684),
        QPointF(430.757,442.674),
        QPointF(434.294,446.083),
        QPointF(438.436,446.083),
        QPointF(447.995,437.48),
        QPointF(457.235,439.711),
        QPointF(458.828,444.809),
        QPointF(461.377,445.765),
        QPointF(463.608,452.137),
        QPointF(469.025,450.225),
        QPointF(471.842,461.069),
        QPointF(464.899,466.575),
        QPointF(466.814,468.73),
        QPointF(473.039,468.49),

    });
    QPolygonF  A_bijie= QPolygonF({
        QPointF(417.26,463.942),
        QPointF(409.121,466.336),
        QPointF(405.051,463.463),
        QPointF(400.024,464.181),
        QPointF(396.194,469.687),
        QPointF(399.067,478.545),
        QPointF(408.163,475.193),
        QPointF(410.557,483.572),
        QPointF(407.685,484.29),
        QPointF(404.333,490.993),
        QPointF(410.797,496.739),
        QPointF(409.36,504.399),
        QPointF(412.712,503.441),
        QPointF(416.782,500.329),
        QPointF(427.554,505.835),
        QPointF(429.948,499.611),
        QPointF(430.666,479.742),
        QPointF(437.369,466.575),
        QPointF(431.624,463.463),
        QPointF(431.107,458.096),
        QPointF(418.139,460.549),

    });
    QPolygonF  A_guiyang= QPolygonF({
        QPointF(439.284,497.457),
        QPointF(440.96,491.232),
        QPointF(445.748,491.711),
        QPointF(445.748,494.823),
        QPointF(454.127,496.499),
        QPointF(456.999,490.754),
        QPointF(465.857,492.908),
        QPointF(471.602,488.12),
        QPointF(472.799,484.53),
        QPointF(471.363,475.193),
        QPointF(473.039,468.49),
        QPointF(466.814,468.73),
        QPointF(464.899,466.575),
        QPointF(450.775,469.208),
        QPointF(437.369,466.575),
        QPointF(430.666,479.742),
        QPointF(429.948,499.611),
    });
    QPolygonF  A_guilin= QPolygonF({
        QPointF(472.211,497.383),
        QPointF(465.201,512.996),
        QPointF(478.583,520.005),
        QPointF(488.142,513.314),
        QPointF(500.569,518.044),
        QPointF(506.434,516.045),
        QPointF(504.832,512.612),
        QPointF(507.578,510.324),
        QPointF(505.847,503.649),
        QPointF(500.229,503.405),
        QPointF(499.252,498.275),
        QPointF(497.298,498.275),
        QPointF(493.879,499.985),
        QPointF(493.39,497.543),
        QPointF(497.543,492.902),
        QPointF(498.764,487.04),
        QPointF(493.626,479.263),
        QPointF(472.799,484.53),
        QPointF(471.602,488.12),
        QPointF(465.857,492.908),
    });
    QPolygonF  A_qinzhou= QPolygonF({
        QPointF(476.124,546.76),
        QPointF(471.691,549.42),
        QPointF(463.12,543.804),
        QPointF(459.574,539.371),
        QPointF(466.667,532.278),
        QPointF(475.238,529.914),
        QPointF(478.583,520.005),
        QPointF(488.142,513.314),
        QPointF(500.569,518.044),
        QPointF(498.893,522.832),
        QPointF(498.175,531.929),
        QPointF(490.036,536.238),
        QPointF(485.168,541.824),
        QPointF(484.104,545.548),
        QPointF(480.114,545.548),
        QPointF(480.38,550.07),
    });
    QPolygonF  A_nanning= QPolygonF({
        QPointF(455.324,516.847),
        QPointF(448.86,530.732),
        QPointF(459.574,539.371),
        QPointF(466.667,532.278),
        QPointF(475.238,529.914),
        QPointF(478.583,520.005),
        QPointF(465.201,512.996),
    });
    QPolygonF  A_chongzuo= QPolygonF({
        QPointF(441.02,524.429),
        QPointF(430.512,528.698),
        QPointF(431.497,531.326),
        QPointF(435.109,530.012),
        QPointF(439.05,533.953),
        QPointF(434.124,536.58),
        QPointF(437.736,545.118),
        QPointF(448.244,552.014),
        QPointF(456.126,547.416),
        QPointF(463.022,546.103),
        QPointF(463.12,543.804),
        QPointF(459.574,539.371),
        QPointF(448.86,530.732),
    });
    QPolygonF  A_baise= QPolygonF({
        QPointF(425.4,531.45),
        QPointF(423.006,526.902),
        QPointF(424.203,522.593),
        QPointF(429.709,521.156),
        QPointF(427.315,513.257),
        QPointF(419.175,513.975),
        QPointF(417.021,512.06),
        QPointF(414.627,508.947),
        QPointF(410.557,510.144),
        QPointF(406.727,507.032),
        QPointF(406.727,504.399),
        QPointF(409.36,504.399),
        QPointF(412.712,503.441),
        QPointF(416.782,500.329),
        QPointF(427.554,505.835),
        QPointF(429.948,499.611),
        QPointF(439.284,497.457),
        QPointF(440.96,491.232),
        QPointF(445.748,491.711),
        QPointF(445.748,494.823),
        QPointF(454.127,496.499),
        QPointF(456.999,490.754),
        QPointF(465.857,492.908),
        QPointF(472.211,497.383),
        QPointF(465.201,512.996),
        QPointF(455.324,516.847),
        QPointF(448.86,530.732),
        QPointF(441.02,524.429),
        QPointF(430.512,528.698),
    });
    QPolygonF  A_zhaotong= QPolygonF({
        QPointF(396.085,485.555),
        QPointF(389.073,480.477),
        QPointF(387.863,469.595),
        QPointF(393.183,459.923),
        QPointF(395.118,453.636),
        QPointF(404.307,446.382),
        QPointF(405.999,453.636),
        QPointF(415.345,454.366),
        QPointF(418.697,460.04),
        QPointF(418.697,459.872),
        QPointF(417.26,463.942),
        QPointF(409.121,466.336),
        QPointF(405.051,463.463),
        QPointF(400.024,464.181),
        QPointF(396.194,469.687),
        QPointF(399.067,478.545),
        QPointF(408.163,475.193),
        QPointF(410.557,483.572),
        QPointF(407.685,484.29),
        QPointF(404.333,490.993),

    });
    QPolygonF  A_kunming= QPolygonF({
        QPointF(388.94,480.316),
        QPointF(375.51,484.793),
        QPointF(370.507,482.686),
        QPointF(358.92,489.006),
        QPointF(361.027,506.913),
        QPointF(371.56,517.973),
        QPointF(388.414,511.653),
        QPointF(394.734,513.759),
        QPointF(402.107,507.703),
        QPointF(406.727,507.032),
        QPointF(406.727,504.399),
        QPointF(409.36,504.399),
        QPointF(410.797,496.739),
        QPointF(404.333,490.993),


    });
    QPolygonF  A_lijiang= QPolygonF({
        QPointF(358.849,457.478),
        QPointF(352.864,458.196),
        QPointF(349.991,453.887),
        QPointF(331.079,444.072),
        QPointF(332.516,449.818),
        QPointF(325.334,451.972),
        QPointF(326.531,459.154),
        QPointF(331.319,458.436),
        QPointF(332.994,476.151),
        QPointF(331.079,483.811),
        QPointF(345.682,483.093),
        QPointF(358.92,489.006),
        QPointF(370.507,482.686),


    });
    QPolygonF  A_dali= QPolygonF({
        QPointF(355.388,523.189),
        QPointF(342.198,526.365),
        QPointF(335.847,526.12),
        QPointF(332.672,517.083),
        QPointF(333.405,510.977),
        QPointF(324.612,511.954),
        QPointF(321.192,514.64),
        QPointF(317.284,514.885),
        QPointF(316.796,513.663),
        QPointF(319.971,511.221),
        QPointF(317.04,504.382),
        QPointF(318.994,500.474),
        QPointF(320.704,496.077),
        QPointF(325.1,494.123),
        QPointF(328.52,487.04),
        QPointF(331.079,483.811),
        QPointF(345.682,483.093),
        QPointF(358.92,489.006),
        QPointF(361.027,506.913),
        QPointF(371.56,517.973),
    });
    QPolygonF  A_puer= QPolygonF({
        QPointF(344.006,528.817),
        QPointF(339.697,530.493),
        QPointF(340.655,534.562),
        QPointF(338.022,537.675),
        QPointF(338.979,540.547),
        QPointF(348.315,542.223),
        QPointF(348.714,547.144),
        QPointF(351.374,549.804),
        QPointF(358.024,549.538),
        QPointF(363.61,545.814),
        QPointF(366.27,555.124),
        QPointF(372.654,554.06),
        QPointF(372.92,546.612),
        QPointF(369.994,541.292),
        QPointF(371.324,536.77),
        QPointF(378.771,537.302),
        QPointF(381.697,532.78),
        QPointF(371.56,517.973),
        QPointF(355.388,523.189),
        QPointF(342.198,526.365),
    });
    QPolygonF  A_honghe= QPolygonF({
        QPointF(387.815,537.675),
        QPointF(397.87,533.844),
        QPointF(401.221,536.717),
        QPointF(402.418,533.365),
        QPointF(405.291,533.844),
        QPointF(412.473,530.972),
        QPointF(412.712,527.141),
        QPointF(418.936,523.072),
        QPointF(420.372,526.184),
        QPointF(423.006,526.902),
        QPointF(424.203,522.593),
        QPointF(429.709,521.156),
        QPointF(427.315,513.257),
        QPointF(419.175,513.975),
        QPointF(417.021,512.06),
        QPointF(414.627,508.947),
        QPointF(410.557,510.144),
        QPointF(406.727,507.032),
        QPointF(402.107,507.703),
        QPointF(394.734,513.759),
        QPointF(388.414,511.653),
        QPointF(371.56,517.973),
        QPointF(381.697,532.78),
    });









    Region *R_heihe = new Region( A_heihe,1230000,711,"黑河");
    Region *R_qiqihaer = new Region( A_qiqihaer, 6500000,4353,"齐齐哈尔");
    Region *R_haerbin = new Region( A_haerbin, 14000000,7200,"哈尔滨");
    Region *R_shuangyashan = new Region( A_shuangyashan,5000000,1500,"双鸭山");
    Region *R_midanjiang = new Region( A_mudanjiang,3000000,1350,"牡丹江");
    Region *R_yanbian = new Region( A_yanbian,3500000,1400,"延边");
    Region *R_liaoyuan = new Region( A_liaoyuan,7000000,2800,"辽源");
    Region *R_jilin = new Region( A_jilin, 12500000,8500,"长春");
    Region *R_dandong = new Region( A_dandong, 4000000,4000,"丹东");
    Region *R_dalian = new Region( A_dalian,8500000,11000,"大连");
    Region *R_shenyang= new Region( A_shenyang, 14000000,13500,"沈阳");
    Region *R_jinzhou= new Region( A_jinzhou,4500000,2000,"锦州");
    Region *R_huludao= new Region( A_huludao,5000000,2000,"葫芦岛");
    Region *R_tianjin= new Region( A_tianjin,14000000,17400,"天津");
    Region *R_beijing= new Region( A_beijing,22500000,48500,"北京");
    Region *R_tangshan= new Region( A_tangshan,10000000,11000,"唐山");
    Region *R_chengde= new Region( A_chengde, 3500000,2000,"承德");
    Region *R_zhangjiakou= new Region( A_zhangjiakou,4000000,1850,"张家口");
    Region *R_cangzhou= new Region( A_cangzhou,9500000,7000,"沧州");
    Region *R_shijazhuang= new Region( A_shijazhuang,19000000,14000,"石家庄");
    Region *R_handan= new Region( A_handan,12000000,4500,"邯郸");
    Region *R_binzhou= new Region( A_binzhou, 6500000,7000,"滨州");
    Region *R_dezhou= new Region( A_dezhou,12500000,6500,"德州");
    Region *R_jinan= new Region( A_jinan,17000000,14500,"济南");
    Region *R_heze= new Region( A_heze, 15000000,9500,"菏泽");
    Region *R_rizhao= new Region( A_rizhao,14000000,12000,"日照");
    Region *R_yantai= new Region( A_yantai,16000000,17000,"烟台");
    Region *R_qindao= new Region( A_qindao,16500000,18000,"青岛");
    Region *R_datong= new Region( A_datong,7000000,4300,"大同");
    Region *R_taiyuan= new Region( A_taiyuan, 12000000,11000,"太原");
    Region *R_changye= new Region( A_changye,5500000,5100,"长冶");
    Region *R_yuncheng= new Region( A_yuncheng,8500000,4700,"运城");
    Region *R_yulin= new Region( A_yulin,4000000,7500,"榆林");
    Region *R_yanan= new Region( A_yanan,3200000,3000,"延安");
    Region *R_xian =new Region( A_xian, 19000000,18000,"西安");
    Region *R_baoji =new Region( A_baoji,3800000,3000,"宝鸡");
    Region *R_hanzhong =new Region( A_hanzhong,6000000,3000,"汉中");
    Region *R_yingchuan =new Region( A_yingchuan,4000000,4000,"银川");
    Region *R_guyuan =new Region( A_guyuan, 2000000,1200,"固原");
    Region *R_qingyang =new Region( A_qingyang,4000000,2000,"庆阳");
    Region *R_tianshui =new Region( A_tianshui,4000000,2000,"天水");
    Region *R_maqu =new Region( A_maqu, 2500000,650,"甘南州");
    Region *R_lanzhou =new Region( A_lanzhou,7500000,5300,"兰州");
    Region *R_jiuquan =new Region( A_jiuquan, 5000000,2000,"酒泉");
    Region *R_dunhuang =new Region( A_dunhuang,500000,700,"敦煌");
    Region *R_yumen =new Region( A_yumen, 500000,700,"玉门");
    Region *R_hulunbeier =new Region( A_hulunbeier,1300000,1400,"呼伦贝尔");
    Region *R_arongqi =new Region( A_arongqi,700000,500,"阿荣旗");
    Region *R_xinganmeng =new Region( A_xinganmeng,1000000,600,"兴安盟");
    Region *R_wulanhaote =new Region( A_wulanhaote, 500000,700,"乌兰浩特");
    Region *R_chifeng =new Region( A_chifeng,4000000,3500,"赤峰");
    Region *R_tongliao =new Region( A_tongliao,2800000,2000,"通辽");
    Region *R_duolun =new Region( A_duolun,120000,400,"多伦");
    Region *R_xilinguole =new Region( A_xilinguole,1000000,1200,"锡林郭勒");
    Region *R_huhehaote =new Region( A_huhehaote,8800000,12000,"呼和浩特");
    Region *R_wuhai =new Region( A_wuhai,3000000,7500,"鄂尔多斯");
    Region *R_alashan=new Region( A_alashan,500000,500,"阿拉善");
    Region *R_hami=new Region( A_hami, 800000,1000,"哈密");
    Region *R_tulufan=new Region( A_tulufan, 1000000,800,"吐鲁番");
    Region *R_kumutage=new Region( A_kumutage, 600000,600,"库木塔格");
    Region *R_aletai=new Region( A_aletai, 800000,500,"阿勒泰");
    Region *R_wulumuqi=new Region( A_wulumuqi,8000000,7000,"乌鲁木齐");
    Region *R_hetian=new Region( A_hetian,3500000,600,"和田");
    Region *R_kelamayi=new Region( A_kelamayi,600000,2300,"克拉玛依");
    Region *R_akesu=new Region( A_akesu,4000000,2000,"阿克苏");
    Region *R_kashi=new Region( A_kashi,5500000,1800,"喀什");
    Region *R_xining=new Region( A_xining,4300000,3100,"西宁");
    Region *R_dulan=new Region( A_dulan,500000,1000,"都兰");
    Region *R_guoluo=new Region( A_guoluo,210000,70,"果洛");
    Region *R_yushu=new Region( A_yushu,500000,100,"玉树");
    Region *R_duomula=new Region( A_duomula,200000,60,"改则");
    Region *R_dila=new Region( A_dila,200000,60,"日土");
    Region *R_ali=new Region( A_ali,150000,60,"阿里");
    Region *R_renduo=new Region( A_renduo,250000,100,"仁多");
    Region *R_bange=new Region( A_bange,250000,100,"班戈");
    Region *R_rikaze=new Region( A_rikaze,800000,800,"日喀则");
    Region *R_naqu=new Region( A_naqu,500000,600,"那曲");
    Region *R_lasa=new Region( A_lasa, 900000,1500,"拉萨");
    Region *R_linzhi=new Region( A_linzhi,300000,200,"林芝");
    Region *R_zangnan=new Region( A_zangnan,80000,60,"墨脱");
    Region *R_changdu=new Region( A_changdu,750000,1000,"昌都");
    Region *R_aba=new Region( A_aba,1000000,600,"阿坝");
    Region *R_kangding=new Region( A_kangding, 2000000,1500,"康定");
    Region *R_guangyuan=new Region( A_guangyuan,8500000,8000,"广元");
    Region *R_dazhou=new Region( A_dazhou, 13000000,8700,"达州");
    Region *R_chengdu=new Region( A_chengdu,26500000,28000,"成都");
    Region *R_panzhihua=new Region( A_panzhihua,4500000,4000,"攀枝花");
    Region *R_luzhou=new Region( A_luzhou, 11000000,9000,"泸州");
    Region *R_anyang=new Region( A_anyang,19000000,12000,"安阳");
    Region *R_luoyang=new Region( A_luoyang,10000000,7000,"洛阳");
    Region *R_nanyang=new Region( A_nanyang,10000000,5000,"南阳");
    Region *R_zhengzhou=new Region( A_zhengzhou,24000000,24000,"郑州");
    Region *R_zhoukou=new Region( A_zhoukou,18000000,9500,"周口");
    Region *R_xinyang=new Region( A_xinyang,12000000,6000,"信阳");
    Region *R_fuyang=new Region( A_fuyang,13000000,8000,"阜阳");
    Region *R_hefei=new Region( A_hefei, 19000000,19500,"合肥");
    Region *R_anqing=new Region( A_anqing, 9000000,5000,"安庆");
    Region *R_xuancheng=new Region( A_xuancheng,10000000,12000,"宣城");
    Region *R_xuzhou=new Region( A_xuzhou,14500000,12000,"徐州");
    Region *R_lianyungang=new Region( A_lianyungang,5000000,4500,"连云港");
    Region *R_yangzhou=new Region( A_yangzhou,15000000,17000,"扬州");
    Region *R_nanjing=new Region( A_nanjing,21000000,21000,"南京");
    Region *R_nantong=new Region( A_nantong,14000000,15000,"南通");
    Region *R_suzhou=new Region( A_suzhou,22000000,35000,"苏州");
    Region *R_shanghai=new Region( A_shanghai,25000000,50500,"上海");
    Region *R_shennongjia=new Region( A_shennongjia,500000,2500,"神农架");
    Region *R_xiangyang=new Region( A_xiangyang,6500000,7500,"襄阳");
    Region *R_wuhan=new Region( A_wuhan, 28000000,27500,"武汉");
    Region *R_jingzhou=new Region( A_jingzhou,6000000,6000,"荆州");
    Region *R_yichang=new Region( A_yichang,4500000,7100,"宜昌");
    Region *R_hangzhou=new Region( A_hangzhou,21000000,35000,"杭州");
    Region *R_ningbo=new Region( A_ningbo, 12000000,22000,"宁波");
    Region *R_jinghua=new Region( A_jinghua,10500000,9500,"金华");
    Region *R_wenzhou=new Region( A_wenzhou, 14000000,15000,"温州");
    Region *R_wanzhou=new Region( A_wanzhou,6000000,4000,"万州");
    Region *R_chongqing=new Region( A_chongqing, 26000000,28000,"重庆");
    Region *R_taibei=new Region( A_taibei,15000000,23000,"台北");
    Region *R_taizhong=new Region( A_taizhong,4000000,10000,"台中");
    Region *R_gaoxiong=new Region( A_gaoxiong,5000000,10000,"高雄");
    Region *R_hualina=new Region( A_hualian, 600000,5000,"花莲");
    Region *R_haikou=new Region( A_haikou,6500000,5500,"海口");
    Region *R_sanya=new Region( A_sanya,2100000,2200,"三亚");
    Region *R_nanchang=new Region( A_nanchang,16000000,13500,"南昌");
    Region *R_jiujiang=new Region( A_jiujiang,10000000,8500,"九江");
    Region *R_jian=new Region( A_jian, 8000000,6000,"吉安");
    Region *R_ganzhou=new Region( A_ganzhou,10000000,5000,"赣州");
    Region *R_nanping=new Region( A_nanping,4000000,3000,"南平");
    Region *R_longyan=new Region( A_longyan,4000000,4000,"龙岩");
    Region *R_fuzhou=new Region( A_fuzhou, 15000000,19500,"福州");
    Region *R_xaimen=new Region( A_xaimen, 17000000,24000,"厦门");
    Region *R_yueyang=new Region( A_yueyang,11000000,13000,"岳阳");
    Region *R_changsha=new Region( A_changsha,16500000,18000,"长沙");
    Region *R_zhangjiajie=new Region( A_zhangjiajie,8500000,3500,"张家界");
    Region *R_hengyang=new Region( A_hengyang,16000000,9500,"衡阳");
    Region *R_shantou=new Region( A_shantou,20000000,10000,"汕头");
    Region *R_shaoguan=new Region( A_shaoguan,8000000,4000,"韶关");
    Region *R_shenzhen=new Region( A_shenzhen,32000000,48500,"深圳");
    Region *R_guangzhou=new Region( A_guangzhou,33000000,50000,"广州");
    Region *R_maoming=new Region( A_maoming,10000000,8000,"茂名");
    Region *R_zhanjiang=new Region( A_zhanjiang,7500000,6000,"湛江");
    Region *R_xianggang=new Region( A_xianggang,7500000,29000,"香港");
    Region *R_aomen=new Region( A_aomen,700000,4000,"澳门");
    Region *R_zunyi=new Region( A_zunyi,10000000,6000,"遵义");
    Region *R_bijie=new Region( A_bijie,12000000,5500,"毕节");
    Region *R_guiyang=new Region( A_guiyang,13000000,8000,"贵阳");
    Region *R_guilin=new Region( A_guilin,9000000,5500,"桂林");
    Region *R_qinzhou=new Region( A_qinzhou,12000000,7000,"钦州");
    Region *R_nanning=new Region( A_nanning,13000000,7200,"南宁");
    Region *R_chongzuo=new Region( A_chongzuo,3500000,2000,"崇左");
    Region *R_baise=new Region( A_baise,7000000,4000,"百色");
    Region *R_zhaotong=new Region( A_zhaotong,7000000,4000,"昭通");
    Region *R_kunming=new Region( A_kunming,13500000,12000,"昆明");
    Region *R_lijiang=new Region( A_lijiang,3000000,1200,"丽江");
    Region *R_dali=new Region( A_dali,9000000,4500,"大理");
    Region *R_puer=new Region( A_puer,4000000,1700,"普洱");
    Region *R_honghe=new Region( A_honghe,7500000,4000,"红河");

    R_heihe ->adjacentRegions<<R_qiqihaer<<R_arongqi<<R_hulunbeier;
    R_qiqihaer ->adjacentRegions<<R_heihe<<R_haerbin<<R_arongqi<<R_xinganmeng<<R_wulanhaote;
    R_haerbin ->adjacentRegions<<R_jilin<<R_shuangyashan<<R_midanjiang<<R_wulanhaote<<R_qiqihaer;
    R_shuangyashan ->adjacentRegions<<R_haerbin<<R_midanjiang;
    R_midanjiang ->adjacentRegions<<R_haerbin<<R_shuangyashan<<R_liaoyuan<<R_yanbian;
    R_yanbian ->adjacentRegions<<R_midanjiang<<R_liaoyuan<<R_dandong;
    R_liaoyuan ->adjacentRegions<<R_midanjiang<<R_shenyang<<R_dandong<<R_jilin<<R_yanbian;
    R_jilin ->adjacentRegions<<R_liaoyuan<<R_haerbin<<R_shenyang<<R_tongliao<<R_wulanhaote;
    R_dandong ->adjacentRegions<<R_shenyang<<R_yanbian<<R_dalian<<R_liaoyuan;
    R_dalian ->adjacentRegions<<R_shenyang<<R_dandong<<R_yantai;
    R_shenyang->adjacentRegions<<R_dandong<<R_dalian<<R_jinzhou<<R_liaoyuan<<R_jilin<<R_tongliao;
    R_jinzhou->adjacentRegions<<R_shenyang<<R_huludao<<R_tongliao<<R_chifeng;
    R_huludao->adjacentRegions<<R_jinzhou<<R_chifeng<<R_chengde<<R_tangshan;
    R_tianjin->adjacentRegions<<R_beijing<<R_tangshan<<R_cangzhou;
    R_beijing->adjacentRegions<<R_tianjin<<R_tangshan<<R_chengde<<R_zhangjiakou<<R_shijazhuang<<R_cangzhou;
    R_tangshan->adjacentRegions<<R_chengde<<R_huludao<<R_tianjin<<R_beijing;
    R_chengde->adjacentRegions<<R_beijing<<R_tangshan<<R_huludao<<R_chifeng<<R_zhangjiakou;
    R_zhangjiakou->adjacentRegions<<R_huhehaote<<R_duolun<<R_chengde<<R_shijazhuang<<R_beijing;
    R_cangzhou->adjacentRegions<<R_tianjin<<R_beijing<<R_shijazhuang<<R_handan<<R_dezhou<<R_binzhou;
    R_shijazhuang->adjacentRegions<<R_beijing<<R_zhangjiakou<<R_handan<<R_cangzhou<<R_datong<<R_taiyuan;
    R_handan->adjacentRegions<<R_shijazhuang<<R_taiyuan<<R_changye<<R_anyang<<R_dezhou<<R_cangzhou;
    R_binzhou->adjacentRegions<<R_cangzhou<<R_dezhou<<R_jinan;
    R_dezhou->adjacentRegions<<R_cangzhou<<R_handan<<R_anyang<<R_jinan<<R_binzhou;
    R_jinan->adjacentRegions<<R_binzhou<<R_dezhou<<R_heze<<R_rizhao<<R_qindao<<R_yantai;
    R_heze->adjacentRegions<<R_anyang<<R_zhengzhou<<R_zhoukou<<R_hefei<<R_xuzhou<<R_rizhao<<R_jinan;
    R_rizhao->adjacentRegions<<R_qindao<<R_jinan<<R_heze<<R_lianyungang<<R_xuzhou;
    R_yantai->adjacentRegions<<R_jinan<<R_qindao<<R_dalian;
    R_qindao->adjacentRegions<<R_yantai<<R_rizhao<<R_jinan;
    R_datong->adjacentRegions<<R_taiyuan<<R_yulin<<R_shijazhuang<<R_huhehaote<<R_wuhai;
    R_taiyuan->adjacentRegions<<R_datong<<R_shijazhuang<<R_handan<<R_changye<<R_yuncheng<<R_yulin;
    R_changye->adjacentRegions<<R_taiyuan<<R_yuncheng<<R_shijazhuang<<R_handan<<R_anyang<<R_luoyang;
    R_yuncheng->adjacentRegions<<R_taiyuan<<R_changye<<R_yanan<<R_luoyang;
    R_yulin->adjacentRegions<<R_wuhai<<R_datong<<R_taiyuan<<R_yanan<<R_yingchuan<<R_qingyang;
    R_yanan->adjacentRegions<<R_yulin<<R_qingyang<<R_xian<<R_yuncheng<<R_baoji;
    R_xian ->adjacentRegions<<R_yanan<<R_baoji<<R_hanzhong<<R_luoyang<<R_anyang;
    R_baoji ->adjacentRegions<<R_yanan<<R_xian<<R_hanzhong<<R_tianshui<<R_qingyang;
    R_hanzhong->adjacentRegions<<R_tianshui<<R_dazhou<<R_xian<<R_baoji<<R_wanzhou<<R_shennongjia;
    R_yingchuan->adjacentRegions<<R_wuhai<<R_alashan<<R_lanzhou<<R_guyuan<<R_qingyang<<R_yulin;
    R_guyuan ->adjacentRegions<<R_yingchuan<<R_tianshui<<R_qingyang<<R_lanzhou;
    R_qingyang ->adjacentRegions<<R_yulin<<R_yingchuan<<R_guyuan<<R_tianshui<<R_baoji<<R_yanan;
    R_tianshui ->adjacentRegions<<R_hanzhong<<R_baoji<<R_qingyang<<R_guyuan<<R_lanzhou<<R_maqu<<R_aba<<R_guangyuan<<R_dazhou;
    R_maqu ->adjacentRegions<<R_tianshui<<R_lanzhou<<R_aba<<R_xining<<R_guoluo;
    R_lanzhou ->adjacentRegions<<R_tianshui<<R_maqu<<R_xining<<R_jiuquan<<R_alashan<<R_yingchuan<<R_guyuan;
    R_jiuquan ->adjacentRegions<<R_lanzhou<<R_xining<<R_dunhuang<<R_yumen<<R_alashan;
    R_dunhuang ->adjacentRegions<<R_xining<<R_dulan<<R_kumutage<<R_yumen<<R_jiuquan;
    R_yumen ->adjacentRegions<<R_hami<<R_dunhuang<<R_jiuquan<<R_alashan;
    R_hulunbeier ->adjacentRegions<<R_heihe<<R_arongqi<<R_xinganmeng;
    R_arongqi ->adjacentRegions<<R_hulunbeier<<R_heihe<<R_qiqihaer<<R_xinganmeng;
    R_xinganmeng->adjacentRegions<<R_hulunbeier<<R_arongqi<<R_qiqihaer<<R_wulanhaote;
    R_wulanhaote ->adjacentRegions<<R_xinganmeng<<R_xilinguole<<R_tongliao<<R_chifeng<<R_jilin<<R_haerbin<<R_qiqihaer;
    R_chifeng ->adjacentRegions<<R_wulanhaote<<R_xilinguole<<R_tongliao<<R_duolun<<R_chengde<<R_huludao;
    R_tongliao ->adjacentRegions<<R_chifeng<<R_wulanhaote<<R_jilin<<R_shenyang<<R_jinzhou;
    R_duolun->adjacentRegions<<R_chifeng<<R_xilinguole<<R_zhangjiakou<<R_huhehaote;
    R_xilinguole->adjacentRegions<<R_duolun<<R_huhehaote<<R_chifeng<<R_wulanhaote;;
    R_huhehaote ->adjacentRegions<<R_xilinguole<<R_wuhai<<R_datong<<R_zhangjiakou<<R_alashan<<R_duolun;
    R_wuhai ->adjacentRegions<<R_huhehaote<<R_alashan<<R_datong<<R_yingchuan<<R_yulin;
    R_alashan->adjacentRegions<<R_yumen<<R_jiuquan<<R_lanzhou<<R_yingchuan<<R_wuhai<<R_huhehaote;
    R_hami->adjacentRegions<<R_tulufan<<R_kumutage<<R_yumen;
    R_tulufan->adjacentRegions<<R_hami<<R_kumutage<<R_wulumuqi<<R_aletai;
    R_kumutage->adjacentRegions<<R_dunhuang<<R_hami<<R_tulufan<<R_wulumuqi<<R_hetian<<R_dulan<<R_yushu<<R_duomula;
    R_aletai->adjacentRegions<<R_hami<<R_kelamayi<<R_wulumuqi;
    R_wulumuqi->adjacentRegions<<R_tulufan<<R_kumutage<<R_hetian<<R_kelamayi<<R_akesu<<R_aletai;
    R_hetian->adjacentRegions<<R_kumutage<<R_wulumuqi<<R_akesu<<R_kashi<<R_duomula<<R_dila;
    R_kelamayi->adjacentRegions<<R_aletai<<R_wulumuqi<<R_akesu;
    R_akesu->adjacentRegions<<R_kashi<<R_hetian<<R_wulumuqi<<R_kelamayi;
    R_kashi->adjacentRegions<<R_akesu<<R_hetian<<R_dila;
    R_xining->adjacentRegions<<R_dunhuang<<R_jiuquan<<R_lanzhou<<R_maqu<<R_guoluo<<R_dulan;
    R_dulan->adjacentRegions<<R_xining<<R_yushu<<R_duomula<<R_kumutage<<R_dunhuang;
    R_guoluo->adjacentRegions<<R_xining<<R_yushu<<R_dulan<<R_aba<<R_maqu;
    R_yushu->adjacentRegions<<R_kumutage<<R_dulan<<R_guoluo<<R_aba<<R_naqu<<R_changdu<<R_duomula;
    R_duomula->adjacentRegions<<R_kumutage<<R_hetian<<R_dila<<R_ali<<R_bange<<R_yushu;
    R_dila->adjacentRegions<<R_kashi<<R_hetian<<R_duomula<<R_ali;
    R_ali->adjacentRegions<<R_dila<<R_duomula<<R_bange<<R_renduo;
    R_renduo->adjacentRegions<<R_bange<<R_ali<<R_rikaze;
    R_bange->adjacentRegions<<R_duomula<<R_naqu<<R_ali<<R_renduo<<R_rikaze<<R_yushu;
    R_rikaze->adjacentRegions<<R_renduo<<R_bange<<R_lasa<<R_zangnan;
    R_naqu->adjacentRegions<<R_yushu<<R_bange<<R_lasa<<R_linzhi;
    R_lasa->adjacentRegions<<R_naqu<<R_rikaze<<R_zangnan<<R_linzhi;
    R_linzhi->adjacentRegions<<R_lasa<<R_zangnan<<R_changdu<<R_naqu;
    R_zangnan->adjacentRegions<<R_lasa<<R_rikaze<<R_linzhi;
    R_changdu->adjacentRegions<<R_yushu<<R_linzhi<<R_zangnan<<R_lijiang<<R_panzhihua<<R_kangding<<R_aba;
    R_aba->adjacentRegions<<R_guoluo<<R_yushu<<R_changdu<<R_chengdu<<R_kangding<<R_guangyuan<<R_tianshui<<R_maqu;
    R_kangding->adjacentRegions<<R_aba<<R_changdu<<R_panzhihua<<R_chengdu;
    R_guangyuan->adjacentRegions<<R_tianshui<<R_aba<<R_dazhou<<R_chengdu;
    R_dazhou->adjacentRegions<<R_hanzhong<<R_guangyuan<<R_chengdu<<R_chongqing<<R_wanzhou<<R_tianshui;
    R_chengdu->adjacentRegions<<R_dazhou<<R_guangyuan<<R_kangding<<R_aba<<R_panzhihua<<R_chongqing<<R_luzhou;
    R_panzhihua->adjacentRegions<<R_chengdu<<R_kangding<<R_changdu<<R_lijiang<<R_kunming<<R_zhaotong<<R_luzhou;
    R_luzhou->adjacentRegions<<R_chengdu<<R_chongqing<<R_panzhihua<<R_zhaotong<<R_bijie<<R_zunyi;
    R_anyang->adjacentRegions<<R_handan<<R_changye<<R_luoyang<<R_zhengzhou<<R_heze<<R_dezhou;
    R_luoyang->adjacentRegions<<R_changye<<R_yuncheng<<R_xian<<R_anyang<<R_zhengzhou<<R_nanyang;
    R_nanyang->adjacentRegions<<R_luoyang<<R_xian<<R_shennongjia<<R_xiangyang<<R_xinyang<<R_zhengzhou;
    R_zhengzhou->adjacentRegions<<R_anyang<<R_luoyang<<R_nanyang<<R_xinyang<<R_zhoukou<<R_heze;
    R_zhoukou->adjacentRegions<<R_heze<<R_zhengzhou<<R_xinyang<<R_fuyang<<R_hefei;
    R_xinyang->adjacentRegions<<R_nanyang<<R_zhengzhou<<R_zhoukou<<R_fuyang<<R_wuhan<<R_xiangyang<<R_anqing;
    R_fuyang->adjacentRegions<<R_zhoukou<<R_xinyang<<R_anqing<<R_hefei;
    R_hefei->adjacentRegions<<R_fuyang<<R_anqing<<R_xuancheng<<R_nanjing<<R_yangzhou<<R_xuzhou<<R_heze;
    R_anqing->adjacentRegions<<R_fuyang<<R_hefei<<R_xuancheng<<R_wuhan<<R_nanchang<<R_jiujiang;
    R_xuancheng->adjacentRegions<<R_nanjing<<R_suzhou<<R_hangzhou<<R_anqing<<R_hefei<<R_nanchang;
    R_xuzhou->adjacentRegions<<R_heze<<R_rizhao<<R_lianyungang<<R_yangzhou<<R_hefei;
    R_lianyungang->adjacentRegions<<R_rizhao<<R_xuzhou<<R_nantong<<R_yangzhou;
    R_yangzhou->adjacentRegions<<R_xuzhou<<R_lianyungang<<R_nantong<<R_suzhou<<R_nanjing<<R_hefei;
    R_nanjing->adjacentRegions<<R_yangzhou<<R_suzhou<<R_xuancheng<<R_hefei;
    R_nantong->adjacentRegions<<R_lianyungang<<R_yangzhou<<R_suzhou<<R_shanghai;
    R_suzhou->adjacentRegions<<R_xuancheng<<R_hangzhou<<R_shanghai<<R_nantong<<R_yangzhou<<R_nanjing;
    R_shanghai->adjacentRegions<<R_nantong<<R_suzhou<<R_hangzhou;
    R_shennongjia->adjacentRegions<<R_nanyang<<R_xian<<R_wanzhou<<R_wanzhou<<R_xiangyang<<R_yichang;
    R_xiangyang->adjacentRegions<<R_nanyang<<R_xinyang<<R_wuhan<<R_shennongjia<<R_jingzhou;
    R_wuhan->adjacentRegions<<R_xinyang<<R_xiangyang<<R_jiujiang<<R_anqing<<R_yueyang<<R_changsha<<R_jingzhou;
    R_jingzhou->adjacentRegions<<R_yueyang<<R_wuhan<<R_xiangyang<<R_yichang;
    R_yichang->adjacentRegions<<R_wanzhou<<R_chongqing<<R_yueyang<<R_shennongjia<<R_jingzhou;
    R_hangzhou->adjacentRegions<<R_shanghai<<R_suzhou<<R_xuancheng<<R_ningbo<<R_jinghua;
    R_ningbo->adjacentRegions<<R_hangzhou<<R_wenzhou;
    R_jinghua->adjacentRegions<<R_hangzhou<<R_wenzhou<<R_nanping<<R_nanchang<<R_fuzhou;
    R_wenzhou->adjacentRegions<<R_fuzhou<<R_jinghua<<R_ningbo;
    R_wanzhou->adjacentRegions<<R_chongqing<<R_dazhou<<R_hanzhong<<R_shennongjia<<R_yichang;
    R_chongqing->adjacentRegions<<R_chengdu<<R_dazhou<<R_wanzhou<<R_yichang<<R_zunyi<<R_luzhou<<R_zhangjiajie;
    R_taibei->adjacentRegions<<R_fuzhou<<R_hualina<<R_taizhong;
    R_taizhong->adjacentRegions<<R_taibei<<R_hualina<<R_gaoxiong;
    R_gaoxiong->adjacentRegions<<R_taizhong<<R_xaimen<<R_hualina;
    R_hualina->adjacentRegions<<R_taibei<<R_taizhong<<R_gaoxiong;
    R_haikou->adjacentRegions<<R_sanya<<R_zhanjiang;
    R_sanya->adjacentRegions<<R_haikou;
    R_nanchang->adjacentRegions<<R_anqing<<R_xuancheng<<R_jinghua<<R_nanping<<R_jiujiang<<R_jian;
    R_jiujiang->adjacentRegions<<R_wuhan<<R_nanchang<<R_jian<<R_changsha<<R_anqing;
    R_jian->adjacentRegions<<R_jiujiang<<R_nanchang<<R_nanping<<R_changsha<<R_hengyang<<R_ganzhou;
    R_ganzhou->adjacentRegions<<R_hengyang<<R_jian<<R_longyan<<R_shaoguan<<R_shenzhen<<R_shantou;
    R_nanping->adjacentRegions<<R_jinghua<<R_nanchang<<R_jian<<R_longyan<<R_fuzhou;
    R_longyan->adjacentRegions<<R_ganzhou<<R_shantou<<R_xaimen<<R_fuzhou<<R_nanping;
    R_fuzhou->adjacentRegions<<R_jinghua<<R_wenzhou<<R_nanping<<R_longyan<<R_xaimen<<R_taibei;
    R_xaimen->adjacentRegions<<R_gaoxiong<<R_shantou<<R_longyan<<R_fuzhou;
    R_yueyang->adjacentRegions<<R_wuhan<<R_jingzhou<<R_yichang<<R_zhangjiajie<<R_changsha;
    R_changsha->adjacentRegions<<R_wuhan<<R_jiujiang<<R_jian<<R_hengyang<<R_zhangjiajie<<R_yueyang;
    R_zhangjiajie->adjacentRegions<<R_yueyang<<R_changsha<<R_hengyang<<R_chongqing<<R_zunyi<<R_guiyang<<R_guilin;
    R_hengyang->adjacentRegions<<R_zhangjiajie<<R_changsha<<R_shaoguan<<R_guilin<<R_jian<<R_ganzhou;
    R_shantou->adjacentRegions<<R_xaimen<<R_ganzhou<<R_longyan<<R_shenzhen;
    R_shaoguan->adjacentRegions<<R_hengyang<<R_shenzhen<<R_guangzhou<<R_ganzhou<<R_guilin<<R_maoming;
    R_shenzhen->adjacentRegions<<R_ganzhou<<R_guangzhou<<R_shaoguan<<R_shantou<<R_xianggang;
    R_guangzhou->adjacentRegions<<R_shenzhen<<R_shaoguan<<R_maoming<<R_aomen;
    R_maoming->adjacentRegions<<R_zhanjiang<<R_guangzhou<<R_shaoguan<<R_qinzhou<<R_guilin;
    R_zhanjiang->adjacentRegions<<R_maoming<<R_haikou<<R_qinzhou;
    R_xianggang->adjacentRegions<<R_shenzhen;
    R_aomen->adjacentRegions<<R_guangzhou;
    R_zunyi->adjacentRegions<<R_bijie<<R_guiyang<<R_chongqing<<R_luzhou<<R_zhangjiajie;
    R_bijie->adjacentRegions<<R_luzhou<<R_zhaotong<<R_kunming<<R_baise<<R_guiyang<<R_zunyi;
    R_guiyang->adjacentRegions<<R_zunyi<<R_bijie<<R_baise<<R_guilin<<R_zhangjiajie;
    R_guilin->adjacentRegions<<R_guiyang<<R_baise<<R_nanning<<R_qinzhou<<R_maoming<<R_shaoguan<<R_zhangjiajie<<R_hengyang;
    R_qinzhou->adjacentRegions<<R_guilin<<R_nanning<<R_zhanjiang<<R_maoming<<R_chongzuo;
    R_nanning->adjacentRegions<<R_baise<<R_guilin<<R_qinzhou<<R_chongzuo;
    R_chongzuo->adjacentRegions<<R_honghe<<R_baise<<R_nanning<<R_qinzhou;
    R_baise->adjacentRegions<<R_bijie<<R_guiyang<<R_guilin<<R_nanning<<R_chongzuo<<R_honghe<<R_kunming;
    R_zhaotong->adjacentRegions<<R_bijie<<R_kunming<<R_luzhou<<R_panzhihua;
    R_kunming->adjacentRegions<<R_zhaotong<<R_panzhihua<<R_dali<<R_lijiang<<R_honghe<<R_bijie<<R_baise;
    R_lijiang->adjacentRegions<<R_changdu<<R_panzhihua<<R_kunming<<R_dali;
    R_dali->adjacentRegions<<R_lijiang<<R_kunming<<R_puer;
    R_puer->adjacentRegions<<R_honghe<<R_dali;
    R_honghe->adjacentRegions<<R_puer<<R_kunming<<R_baise;

    countries[0]->addRegion(R_heihe);countries[0]->addRegion(R_qiqihaer);countries[0]->addRegion(R_haerbin);countries[0]->addRegion(R_shuangyashan);countries[0]->addRegion(R_midanjiang);
    countries[1]->addRegion(R_yanbian);countries[1]->addRegion(R_liaoyuan);countries[1]->addRegion(R_jilin);
    countries[2]->addRegion(R_dandong);countries[2]->addRegion(R_dalian);countries[2]->addRegion(R_shenyang);countries[2]->addRegion(R_jinzhou);countries[2]->addRegion(R_huludao);
    countries[3]->addRegion(R_tianjin);
    countries[4]->addRegion(R_beijing);
    countries[5]->addRegion(R_tangshan);countries[5]->addRegion(R_chengde);countries[5]->addRegion(R_zhangjiakou);countries[5]->addRegion(R_cangzhou);countries[5]->addRegion(R_shijazhuang);countries[5]->addRegion(R_handan);
    countries[6]->addRegion(R_binzhou); countries[6]->addRegion(R_dezhou); countries[6]->addRegion(R_jinan); countries[6]->addRegion(R_heze); countries[6]->addRegion(R_rizhao); countries[6]->addRegion(R_yantai); countries[6]->addRegion(R_qindao);
    countries[7]->addRegion(R_datong);countries[7]->addRegion(R_taiyuan);countries[7]->addRegion(R_changye);countries[7]->addRegion(R_yuncheng);
    countries[8]->addRegion(R_yulin);countries[8]->addRegion(R_yanan);countries[8]->addRegion(R_xian);countries[8]->addRegion(R_baoji);countries[8]->addRegion(R_hanzhong);
    countries[9]->addRegion(R_yingchuan);countries[9]->addRegion(R_guyuan);
    countries[10]->addRegion(R_qingyang);countries[10]->addRegion(R_tianshui);countries[10]->addRegion(R_maqu);countries[10]->addRegion(R_lanzhou); countries[10]->addRegion(R_jiuquan);countries[10]->addRegion(R_dunhuang);countries[10]->addRegion(R_yumen);
    countries[11]->addRegion(R_hulunbeier);countries[11]->addRegion(R_arongqi);countries[11]->addRegion(R_xinganmeng);countries[11]->addRegion(R_wulanhaote);countries[11]->addRegion(R_chifeng);countries[11]->addRegion(R_tongliao);countries[11]->addRegion(R_duolun);countries[11]->addRegion(R_xilinguole);countries[11]->addRegion(R_huhehaote);countries[11]->addRegion(R_wuhai);countries[11]->addRegion(R_alashan);
    countries[12]->addRegion(R_hami);countries[12]->addRegion(R_tulufan);countries[12]->addRegion(R_kumutage);countries[12]->addRegion(R_aletai);countries[12]->addRegion(R_wulumuqi);countries[12]->addRegion(R_hetian);countries[12]->addRegion(R_kelamayi);countries[12]->addRegion(R_akesu);countries[12]->addRegion(R_kashi);
    countries[13]->addRegion(R_xining);countries[13]->addRegion(R_dulan);countries[13]->addRegion(R_guoluo);countries[13]->addRegion(R_yushu);
    countries[14]->addRegion(R_duomula);countries[14]->addRegion(R_dila);countries[14]->addRegion(R_ali);countries[14]->addRegion(R_renduo);countries[14]->addRegion(R_bange);countries[14]->addRegion(R_rikaze);countries[14]->addRegion(R_naqu);countries[14]->addRegion(R_lasa);countries[14]->addRegion(R_linzhi);countries[14]->addRegion(R_changdu);countries[14]->addRegion(R_zangnan);
    countries[15]->addRegion(R_aba);countries[15]->addRegion(R_kangding);countries[15]->addRegion(R_guangyuan);countries[15]->addRegion(R_dazhou);countries[15]->addRegion(R_chengdu);countries[15]->addRegion(R_panzhihua);countries[15]->addRegion(R_luzhou);
    countries[16]->addRegion(R_anyang);countries[16]->addRegion(R_luoyang);countries[16]->addRegion(R_nanyang);countries[16]->addRegion(R_zhengzhou);countries[16]->addRegion(R_zhoukou);countries[16]->addRegion(R_xinyang);
    countries[17]->addRegion(R_hefei);countries[17]->addRegion(R_fuyang);countries[17]->addRegion(R_anqing);countries[17]->addRegion(R_xuancheng);
    countries[18]->addRegion(R_xuzhou);countries[18]->addRegion(R_lianyungang);countries[18]->addRegion(R_yangzhou);countries[18]->addRegion(R_nanjing);countries[18]->addRegion(R_nantong);countries[18]->addRegion(R_suzhou);
    countries[19]->addRegion(R_shanghai);
    countries[20]->addRegion(R_shennongjia);countries[20]->addRegion(R_xiangyang);countries[20]->addRegion(R_wuhan);countries[20]->addRegion(R_jingzhou);countries[20]->addRegion(R_yichang);
    countries[21]->addRegion(R_hangzhou);countries[21]->addRegion(R_ningbo);countries[21]->addRegion(R_jinghua);countries[21]->addRegion(R_wenzhou);
    countries[22]->addRegion(R_wanzhou);countries[22]->addRegion(R_chongqing);
    countries[23]->addRegion(R_taibei);countries[23]->addRegion(R_taizhong);countries[23]->addRegion(R_gaoxiong);countries[23]->addRegion(R_hualina);
    countries[24]->addRegion(R_haikou);countries[24]->addRegion(R_sanya);
    countries[25]->addRegion(R_nanchang);countries[25]->addRegion(R_jiujiang);countries[25]->addRegion(R_jian);countries[25]->addRegion(R_ganzhou);
    countries[26]->addRegion(R_nanping);countries[26]->addRegion(R_longyan);countries[26]->addRegion(R_fuzhou);countries[26]->addRegion(R_xaimen);
    countries[27]->addRegion(R_yueyang);countries[27]->addRegion(R_changsha);countries[27]->addRegion(R_zhangjiajie);countries[27]->addRegion(R_hengyang);
    countries[28]->addRegion(R_shantou);countries[28]->addRegion(R_shaoguan);countries[28]->addRegion(R_shenzhen);countries[28]->addRegion(R_guangzhou);countries[28]->addRegion(R_maoming);countries[28]->addRegion(R_zhanjiang);
    countries[29]->addRegion(R_xianggang);
    countries[30]->addRegion(R_aomen);
    countries[31]->addRegion(R_zunyi);countries[31]->addRegion(R_bijie);countries[31]->addRegion(R_guiyang);
    countries[32]->addRegion(R_guilin);countries[32]->addRegion(R_qinzhou);countries[32]->addRegion(R_nanning);countries[32]->addRegion(R_chongzuo);countries[32]->addRegion(R_baise);
    countries[33]->addRegion(R_zhaotong);countries[33]->addRegion(R_kunming);countries[33]->addRegion(R_lijiang);countries[33]->addRegion(R_dali);countries[33]->addRegion(R_puer);countries[33]->addRegion(R_honghe);

    //按键选择游玩势力
    connect(ui->chooseHei,&QPushButton::clicked,this,[=](){countries[0]->chooseToPlay(R_haerbin);});
    connect(ui->chooseJi,&QPushButton::clicked,this,[=](){countries[1]->chooseToPlay(R_jilin);});
    connect(ui->chooseLiao,&QPushButton::clicked,this,[=](){countries[2]->chooseToPlay(R_shenyang);});
    connect(ui->chooseMeng,&QPushButton::clicked,this,[=](){countries[11]->chooseToPlay(R_huhehaote);});
    connect(ui->chooseJing,&QPushButton::clicked,this,[=](){countries[4]->chooseToPlay(R_beijing);});
    connect(ui->chooseJin,&QPushButton::clicked,this,[=](){countries[3]->chooseToPlay(R_tianjin);});
    connect(ui->chooseHeBei,&QPushButton::clicked,this,[=](){countries[5]->chooseToPlay(R_shijazhuang);});
    connect(ui->chooseShanXi,&QPushButton::clicked,this,[=](){countries[7]->chooseToPlay(R_taiyuan);});
    connect(ui->chooseLu,&QPushButton::clicked,this,[=](){countries[6]->chooseToPlay(R_jinan);});
    connect(ui->chooseShan,&QPushButton::clicked,this,[=](){countries[8]->chooseToPlay(R_xian);});
    connect(ui->chooseNing,&QPushButton::clicked,this,[=](){countries[9]->chooseToPlay(R_yingchuan);});
    connect(ui->chooseLong,&QPushButton::clicked,this,[=](){countries[10]->chooseToPlay(R_lanzhou);});
    connect(ui->chooseQing,&QPushButton::clicked,this,[=](){countries[13]->chooseToPlay(R_xining);});
    connect(ui->chooseXin,&QPushButton::clicked,this,[=](){countries[12]->chooseToPlay(R_wulumuqi);});
    connect(ui->chooseZang,&QPushButton::clicked,this,[=](){countries[14]->chooseToPlay(R_lasa);});
    connect(ui->chooseShu,&QPushButton::clicked,this,[=](){countries[15]->chooseToPlay(R_chengdu);});
    connect(ui->chooseYu,&QPushButton::clicked,this,[=](){countries[16]->chooseToPlay(R_zhengzhou);});
    connect(ui->chooseChongQing,&QPushButton::clicked,this,[=](){countries[22]->chooseToPlay(R_chongqing);});
    connect(ui->chooseE,&QPushButton::clicked,this,[=](){countries[20]->chooseToPlay(R_wuhan);});
    connect(ui->chooseWan,&QPushButton::clicked,this,[=](){countries[17]->chooseToPlay(R_hefei);});
    connect(ui->chooseSu,&QPushButton::clicked,this,[=](){countries[18]->chooseToPlay(R_nanjing);});
    connect(ui->chooseHu,&QPushButton::clicked,this,[=](){countries[19]->chooseToPlay(R_shanghai);});
    connect(ui->chooseZhe,&QPushButton::clicked,this,[=](){countries[21]->chooseToPlay(R_hangzhou);});
    connect(ui->chooseMin,&QPushButton::clicked,this,[=](){countries[26]->chooseToPlay(R_fuzhou);});
    connect(ui->chooseGan,&QPushButton::clicked,this,[=](){countries[25]->chooseToPlay(R_nanchang);});
    connect(ui->chooseXiang,&QPushButton::clicked,this,[=](){countries[27]->chooseToPlay(R_changsha);});
    connect(ui->chooseYue,&QPushButton::clicked,this,[=](){countries[28]->chooseToPlay(R_guangzhou);});
    connect(ui->chooseGang,&QPushButton::clicked,this,[=](){countries[29]->chooseToPlay(R_xianggang);});
    connect(ui->chooseAo,&QPushButton::clicked,this,[=](){countries[30]->chooseToPlay(R_aomen);});
    connect(ui->chooseQian,&QPushButton::clicked,this,[=](){countries[31]->chooseToPlay(R_guiyang);});
    connect(ui->chooseGui,&QPushButton::clicked,this,[=](){countries[32]->chooseToPlay(R_nanning);});
    connect(ui->chooseYun,&QPushButton::clicked,this,[=](){countries[33]->chooseToPlay(R_kunming);});
    connect(ui->chooseQiong,&QPushButton::clicked,this,[=](){countries[24]->chooseToPlay(R_haikou);});
    connect(ui->chooseTai,&QPushButton::clicked,this,[=](){countries[23]->chooseToPlay(R_taibei);});
    ui->chooseHei->setStyleSheet("QPushButton {"
     "  border: none;"          // 去掉边框
     "  background-image: url(IconBase/button2.png);"
     "  color: white;"
     "  background-repeat: no-repeat;"  // 图像不重复
     "  background-position: center center;"  // 图像居中
     "  background-attachment: fixed;"  // 图像固定
     "}"
     "QPushButton:hover {"
     "  background-image: url(:);"  // 鼠标悬停时的背景图像
     "}"
     );
    ui->chooseHei->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                                 );
    ui->chooseJi->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                                 );
    ui->chooseLiao->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                                 );
    ui->chooseMeng->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                                 );
    ui->chooseJing->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                                 );
    ui->chooseJin->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                                 );
    ui->chooseHeBei->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                                 );
    ui->chooseShanXi->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                                 );
    ui->chooseLu->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                                 );
    ui->chooseShan->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                                 );
    ui->chooseChongQing->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                                 );
    ui->chooseNing->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                                 );
    ui->chooseLong->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                                 );
    ui->chooseQing->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                                 );
    ui->chooseZang->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                                 );
    ui->chooseShu->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                                 );
    ui->chooseYu->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                                 );
    ui->chooseE->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                                 );
    ui->chooseWan->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                               );
    ui->chooseSu->setStyleSheet(
        "QPushButton {"
        "  border: none;"
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"
        "  background-position: center center;"
        "  background-attachment: fixed;"
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                               );
    ui->chooseHu->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                               );
    ui->chooseZhe->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                               );
    ui->chooseMin->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                               );
    ui->chooseGan->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                               );
    ui->chooseXiang->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                               );
    ui->chooseYue->setStyleSheet(
        "QPushButton {"
           "  border: none;"          // 去掉边框
           "  background-image: url(IconBase/button2.png);"
           "  color: white;"
           "  background-repeat: no-repeat;"  // 图像不重复
           "  background-position: center center;"  // 图像居中
           "  background-attachment: fixed;"  // 图像固定
           "}"
         "QPushButton:hover {"
         "    color: red;"
         "}"
                                   );
    ui->chooseGang->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                                   );
    ui->chooseAo->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                                   );
    ui->chooseTai->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                                   );
    ui->chooseQiong->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                                   );
    ui->chooseGui->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                                   );
    ui->chooseQian->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                                 );
    ui->chooseYun->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                                 );
    ui->chooseXin->setStyleSheet(
        "QPushButton {"
        "  border: none;"          // 去掉边框
        "  background-image: url(IconBase/button2.png);"
        "  color: white;"
        "  background-repeat: no-repeat;"  // 图像不重复
        "  background-position: center center;"  // 图像居中
        "  background-attachment: fixed;"  // 图像固定
        "}"
        "QPushButton:hover {"
        "    color: red;"
        "}"
                                 );




    for (Country* country : countries) {
        country->addRegionsToScene(scene);
    }
    for (auto country : countries) {
        QObject::connect(country, &Country::hideChooseCountryWindow,[=](Country* selected){
            player=new playerwidget(this,scene,country);
            player->hide();
            player->show();this->hide();
            });

    }

}



bool chooseCountry::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == ui->graphicsView && event->type() == QEvent::Wheel)
    {
        QWheelEvent *wheelEvent = static_cast<QWheelEvent *>(event);

        // 定义最大和最小缩放比例
        const qreal maxScaleFactor = 4.0;  // 最大放大倍数
        const qreal minScaleFactor = 1.0;  // 最小缩小倍数

        // 获取当前的缩放比例（水平方向）
        qreal currentScaleFactor = ui->graphicsView->transform().m11();

        if (wheelEvent->angleDelta().y() > 0)
        {
            // 向上滚动，放大
            if (currentScaleFactor < maxScaleFactor)
            {
                ui->graphicsView->scale(1.1, 1.1);
            }
        }
        else
        {
            // 向下滚动，缩小
            if (currentScaleFactor > minScaleFactor)
            {
                ui->graphicsView->scale(0.9, 0.9);
            }
        }

        // 阻止事件进一步传递
        return true;
    }

    return QWidget::eventFilter(obj, event);  // 调用基类的事件过滤器
}



void chooseCountry::loadMap()
{

    QPixmap pixmap(":IconBase/provinces_map .jpg");
    QGraphicsPixmapItem *item = new QGraphicsPixmapItem(pixmap);
    this->scene->addItem(item);
}
void chooseCountry::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        // 将鼠标点击坐标转换为 QGraphicsView 的坐标
        QPoint viewPos = ui->graphicsView->mapFromParent(event->pos());//窗口坐标
        QPointF scenePos = ui->graphicsView->mapToScene(viewPos);//逻辑坐标，缩放不影响
        qDebug() <<scenePos;

        QList<QGraphicsItem *> items = scene->items(scenePos);
        for (QGraphicsItem *item : items) {
            if (item->type() == QGraphicsPolygonItem::Type) {
                QGraphicsPolygonItem *polygonItem = static_cast<QGraphicsPolygonItem *>(item);
                if (polygonItem->polygon().containsPoint(scenePos, Qt::OddEvenFill)) {
                    qDebug() << "Clicked on region";
                    break;
                }
            }
        }
    }
}



chooseCountry::~chooseCountry()
{
    delete ui;
}
