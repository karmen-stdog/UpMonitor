#include "axisinfo.h"
#include <QDebug>

AxisInfo::AxisInfo(QWidget *parent) : QWidget(parent)
{
    auto *grid = new QGridLayout(this);
    grid->setContentsMargins(6,8,6,8);

    const QStringList titles={"设备号","轴故障码","驱动器故障码","负限位","正限位",
                               "原点状态","位置","速度","跟随误差"};
    for(int i=0;i<titles.size();i++){
        auto *title = new QLabel(titles[i],this);
        title->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        grid->addWidget(title,i/5,i%5*2);
    }

    m_axisIdValue = new QLabel(this);
    m_axisFaultCodeValue = new QLabel(this);
    m_driverFaultCodeValue = new QLabel(this);
    m_negLimitStatusValue = new QLabel(this);
    m_posLimitStatusValue = new QLabel(this);
    m_homeStatusValue = new QLabel(this);
    m_positionValue = new QLabel(this);
    m_speedValue = new QLabel(this);
    m_followingErrorValue = new QLabel(this);

    grid->addWidget(m_axisIdValue, 0, 1);
    grid->addWidget(m_axisFaultCodeValue, 0, 3);
    grid->addWidget(m_driverFaultCodeValue, 0, 5);
    grid->addWidget(m_negLimitStatusValue, 0, 7);
    grid->addWidget(m_posLimitStatusValue, 0, 9);
    grid->addWidget(m_homeStatusValue, 1, 1);
    grid->addWidget(m_positionValue, 1, 3);
    grid->addWidget(m_speedValue, 1, 5);
    grid->addWidget(m_followingErrorValue, 1, 7);
}

void AxisInfo::setAxisId(int axisId)
{
    m_axisId = axisId;
}

void AxisInfo::refresh()
{
    AxisPoint point = DataManager::instance().getAxisDevice(m_axisId);
//    qDebug()<<point.speed;
    m_axisIdValue->setText(QString::number(point.axisId));
    m_axisFaultCodeValue->setText(QString::number(point.axisFaultCode));
    m_driverFaultCodeValue->setText(QString::number(point.driverFaultCode));

    m_negLimitStatusValue->setText(point.negLimitStatus ? "触发" : "正常");
    m_negLimitStatusValue->setStyleSheet(point.negLimitStatus ? "color:#D0342C" : "color:#26C12E");
    m_posLimitStatusValue->setText(point.posLimitStatus ? "触发" : "正常");
    m_posLimitStatusValue->setStyleSheet(point.posLimitStatus ? "color:#D0342C" : "color:#26C12E");
    m_homeStatusValue->setText(point.homeStatus ? "已回归" : "未回归");
    m_homeStatusValue->setStyleSheet(point.homeStatus ? "color:#26C12E" : "color:#F2A93B");

    m_positionValue->setText(QString::number(point.position,'f',4));
    m_speedValue->setText(QString::number(point.speed,'f',4));
    m_followingErrorValue->setText(QString::number(point.followingError,'f',4));
}
