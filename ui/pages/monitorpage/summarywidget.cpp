#include "summarywidget.h"

SummaryWidget::SummaryWidget(QWidget *parent) : QWidget(parent)
{
    m_interval = ConfigManager::instance().getInt("UI", "summaryInterval");

    QList<QString> axisFields={"running","stopped","fault"};
    QList<QString> axisLabels={"运行中","停止","错误"};
    m_axisCard = new SumCardWidget("轴设备",axisFields,axisLabels,this);

    QList<QString> cameraFields={"shot","done","fault"};
    QList<QString> cameraLabels={"拍照","完成","错误"};
    m_cameraCard = new SumCardWidget("相机设备",cameraFields,cameraLabels,this);

    QList<QString> clawFields={"clamped","released","fault"};
    QList<QString> clawLabels={"已夹住","已松开","错误"};
    m_clawCard = new SumCardWidget("夹爪设备",clawFields,clawLabels,this);

    QList<QString> mouthFields={"sucked","blown","retracted","fault"};
    QList<QString> mouthLabels={"已吸住","已吹出","已收缩","错误"};
    m_mouthCard = new SumCardWidget("吸嘴设备",mouthFields,mouthLabels,this);


    auto *layout = new QHBoxLayout(this);
    layout->addWidget(m_axisCard);
    layout->addWidget(m_cameraCard);
    layout->addWidget(m_clawCard);
    layout->addWidget(m_mouthCard);

    m_timer = new QTimer(this);
    m_timer->setInterval(m_interval);
    connect(m_timer, &QTimer::timeout, this, [this]() {
        m_axisCard->setValues(DataManager::instance().getAxisSummary());
        m_cameraCard->setValues(DataManager::instance().getCameraSummary());
        m_clawCard->setValues(DataManager::instance().getClawSummary());
        m_mouthCard->setValues(DataManager::instance().getMouthSummary());
    });
    m_timer->start();

    connect(&ConfigManager::instance(), &ConfigManager::changed, this, [this](){
       m_interval = ConfigManager::instance().getInt("UI", "summaryInterval");
       m_timer->setInterval(m_interval);
    });
}
