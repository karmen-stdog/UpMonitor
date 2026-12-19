#ifndef SUMMARYWIDGET_H
#define SUMMARYWIDGET_H

#include <QObject>
#include <QWidget>
#include <QHBoxLayout>
#include <QMap>
#include "sumcard/sumcardwidget.h"
#include "core/configmanager.h"
#include <QTimer>

class SummaryWidget : public QWidget
{
    Q_OBJECT
public:
    explicit SummaryWidget(QWidget *parent = nullptr);

signals:

public slots:

private:
    int m_interval = 500;
    SumCardWidget *m_axisCard;
    SumCardWidget *m_cameraCard;
    SumCardWidget *m_clawCard;
    SumCardWidget *m_mouthCard;
    QTimer *m_timer;
};

#endif // SUMMARYWIDGET_H
