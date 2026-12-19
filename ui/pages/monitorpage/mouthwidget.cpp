#include "mouthwidget.h"
#include <QTimer>

MouthWidget::MouthWidget(QWidget *parent) : QWidget(parent)
{
    m_grid = new QGridLayout(this);
    m_grid->setContentsMargins(10, 10, 10, 10);
    m_grid->setSpacing(10);

    auto *timer = new QTimer(this);
    timer->setInterval(500);
    connect(timer,&QTimer::timeout,this,[this]{
        const QList<MouthPoint> mouths = DataManager::instance().getMouthDevices();
        if(mouths.isEmpty()){
            return;
        }

        for(const MouthPoint &mouth : mouths){
            SumCardWidget *card = createCard(mouth);
            fillCard(card,mouth);
        }
    });
    timer->start();

}

SumCardWidget *MouthWidget::createCard(const MouthPoint &mouth)
{
    SumCardWidget *&card = m_cards[mouth.mouthId];
    if(card){
        return card;
    }

    QList<QString> fields = {"sucked", "blown", "retracted", "fault"};
    QList<QString> labels = {"已吸住", "已吹出", "已收缩", "故障码"};
    card = new SumCardWidget(QString("吸嘴%1").arg(mouth.mouthId), fields, labels, this);
    card->setStylesheet("sucked","color:#4caf50;font-size:26px");
    card->setStylesheet("blown","color:#4caf50;font-size:26px");
    card->setStylesheet("retracted","color:#4caf50;font-size:26px");
    const int index = m_cards.size() - 1;
    m_grid->addWidget(card, index / 2, index % 2);

    return card;

}

void MouthWidget::fillCard(SumCardWidget *card, const MouthPoint &mouth)
{
    QMap<QString, QString> values;
    values["sucked"] = mouth.sucked ? "是" : "否";
    values["blown"] = mouth.blown ? "是" : "否";
    values["retracted"] = mouth.retracted ? "是" : "否";
    values["fault"] = QString::number(mouth.faultCode);

    card->setValues(values);

}
