#include "monitorpage.h"

#include <QLabel>
#include <QVBoxLayout>

MonitorPage::MonitorPage(QWidget *parent) : QWidget(parent)
{
    setObjectName("monitorPage");

    m_summary = new SummaryWidget(this);
    auto *layout = new QVBoxLayout(this);
    layout->addWidget(m_summary,0);
    m_summary->setFixedHeight(200);

    m_tabs = new QTabWidget(this);
    layout->addWidget(m_tabs,1);
    m_tabs->addTab(new AxisWidget(),"轴");
    m_tabs->addTab(new CameraWidget(),"相机");
    m_tabs->addTab(new ClawWidget(),"夹爪");
    m_tabs->addTab(new MouthWidget(),"吸嘴");
}
