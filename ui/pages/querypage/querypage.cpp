#include "querypage.h"

#include <QLabel>
#include <QVBoxLayout>

QueryPage::QueryPage(QWidget *parent) : QWidget(parent)
{
    setObjectName("queryPage");

    m_tabs = new QTabWidget(this);
    m_tabs->setObjectName("queryTabs");

    m_tabs->addTab(new AxisHisWidget(this), "轴");
    m_tabs->addTab(new CameraHisWidget(this), "相机");
    m_tabs->addTab(new ClawHisWidget(this), "夹爪");
    m_tabs->addTab(new MouthHisWidget(this), "吸嘴");

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(16,16,12,12);
    layout->addWidget(m_tabs);
}
