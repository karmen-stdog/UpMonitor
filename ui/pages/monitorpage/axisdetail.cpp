#include "axisdetail.h"

AxisDetail::AxisDetail(QWidget *parent) : QWidget(parent)
{
    m_interval = ConfigManager::instance().getInt("UI", "detailInterval");

    m_plot = new AxisPlot(this);
    m_info = new AxisInfo(this);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(m_plot,1);
    layout->addWidget(m_info,0);
    m_info->setFixedHeight(100);

    m_timer = new QTimer(this);
    m_timer->setInterval(m_interval);
    connect(m_timer,&QTimer::timeout,this,[this](){
//        const int ms = ConfigManager::instance().getInt("UI", "detailInterval");
//        if(ms!=m_interval){
//            m_interval = ms;
//            m_timer->setInterval(m_interval);
//        }

        m_info->refresh();
        m_plot->refresh();
    });
    m_timer->start();
    connect(&ConfigManager::instance(), &ConfigManager::changed, this, [this](){
        m_interval = ConfigManager::instance().getInt("UI", "detailInterval");
        m_timer->setInterval(m_interval);
    });
}

void AxisDetail::onAxisSelected(int axisId)
{
    if(m_info){
        m_info->setAxisId(axisId);
    }
    if(m_plot){
        m_plot->setAxisId(axisId);
    }
}
