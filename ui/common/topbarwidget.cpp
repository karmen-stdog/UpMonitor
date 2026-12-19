#include "topbarwidget.h"
#include <QTimer>
#include "datamanager/datamanager.h"

TopBarWidget::TopBarWidget(QWidget *parent) : QWidget(parent)
{
    setObjectName("topBar");
    setAttribute(Qt::WA_StyledBackground, true);
//    setFixedHeight(64);

    m_titleLabel = new QLabel(QStringLiteral("镜片检测监控系统"));
    m_titleLabel->setObjectName("titleLabel");

    m_alarmLabel = new QLabel("告警(0)");
    m_alarmLabel->setObjectName("alarmLabel");

    auto *layout = new QHBoxLayout(this);
    layout->setContentsMargins(20,0,20,0);
    layout->setSpacing(10);
    layout->addWidget(m_titleLabel);
    layout->addStretch();
    layout->addWidget(m_alarmLabel);

    auto *timer = new QTimer(this);
    timer->setInterval(300);
    connect(timer, &QTimer::timeout, this, [this](){
        refreshAlarm();
    });
    timer->start();
}

void TopBarWidget::setTitle(const QString &text)
{
    m_titleLabel->setText(text);
}

void TopBarWidget::refreshAlarm()
{
    DataManager &d = DataManager::instance();
    int fault = d.getAxisSummary().value("fault").toInt()
            + d.getCameraSummary().value("fault").toInt()
            + d.getClawSummary().value("fault").toInt()
              + d.getMouthSummary().value("fault").toInt();
    m_alarmLabel->setText(QString("告警(%1)").arg(fault));
    m_alarmLabel->setStyleSheet(fault > 0 ? "color:#D0342C;" : "color:#4caf50;");
}
