#include "camerawidget.h"
#include <QGridLayout>
#include <QTimer>
#include "datamanager/datamanager.h"

CameraWidget::CameraWidget(QWidget *parent) : QWidget(parent)
{

    m_grid = new QGridLayout(this);
    m_grid->setContentsMargins(10, 10, 10, 10);
    m_grid->setSpacing(10);

    auto *timer = new QTimer(this);
    timer->setInterval(500);
    connect(timer,&QTimer::timeout,this,[this](){
        QList<CameraPoint> cameras = DataManager::instance().getCameraDevices();
        if(cameras.isEmpty()){
            return;
        }

        for(const CameraPoint &camera : cameras){
            SumCardWidget *card = createCard(camera);
            fillCard(card,camera);

        }
    });
    timer->start();
}

SumCardWidget *CameraWidget::createCard(const CameraPoint &camera)
{
    SumCardWidget *&card = m_cards[camera.cameraId];
    if(card){
        return card;
    }

    QList<QString> fields = {"shot", "done", "timeout", "fault"};
    QList<QString> labels = {"拍照", "完成", "超时", "故障码"};
    card = new SumCardWidget(QString("相机%1").arg(camera.cameraId),fields,labels,this);
    card->setStylesheet("shot","color:#4caf50;font-size:26px");
    card->setStylesheet("done","color:#4caf50;font-size:26px");
    const int index = m_cards.size() - 1;
    m_grid->addWidget(card, index / 2, index % 2);

    return card;
}

void CameraWidget::fillCard(SumCardWidget *card, const CameraPoint &camera){
    QMap<QString, QString> values;
    values["shot"] = QString::number(camera.shotCount);
    values["done"] = QString::number(camera.doneCount);
    values["timeout"] = QString::number(camera.timeoutCount);
    values["fault"] = QString::number(camera.faultCode);
    card->setValues(values);
}
