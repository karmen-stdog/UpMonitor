#include "clawwidget.h"
#include <QTimer>

ClawWidget::ClawWidget(QWidget *parent) : QWidget(parent)
{
    m_grid = new QGridLayout(this);
    m_grid->setContentsMargins(10, 10, 10, 10);
    m_grid->setSpacing(10);

    auto *timer = new QTimer(this);
    timer->setInterval(500);
    connect(timer,&QTimer::timeout,this,[this]{
        const QList<ClawPoint> claws = DataManager::instance().getClawDevices();
        if(claws.isEmpty()){
            return;
        }

        for(const ClawPoint &claw : claws){
            SumCardWidget *card = createCard(claw);
            fillCard(card,claw);
        }
    });
    timer->start();
}

SumCardWidget *ClawWidget::createCard(const ClawPoint &claw)
{
    SumCardWidget *&card = m_cards[claw.clawId];
    if(card){
        return card;
    }

    QList<QString> fields = {"initialized", "clamped", "released", "fault"};
    QList<QString> labels = {"已初始化", "已夹住", "已松开", "故障码"};
    card = new SumCardWidget(QString("夹爪%1").arg(claw.clawId), fields, labels, this);
    card->setStylesheet("clamped","color:#4caf50;font-size:26px");
    card->setStylesheet("released","color:#4caf50;font-size:26px");
    const int index = m_cards.size() - 1;
    m_grid->addWidget(card, index / 3, index % 3);

    return card;
}

void ClawWidget::fillCard(SumCardWidget *card, const ClawPoint &claw)
{
    QMap<QString, QString> values;
    values["initialized"] = claw.initialized ? "是" : "否";
    values["clamped"] = claw.clamped ? "是" : "否";
    values["released"] = claw.released ? "是" : "否";
    values["fault"] = QString::number(claw.faultCode);

    card->setValues(values);
}

