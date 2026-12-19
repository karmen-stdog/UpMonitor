#ifndef AXISDETAIL_H
#define AXISDETAIL_H

#include <QObject>
#include <QWidget>
#include <QVBoxLayout>
#include "axisinfo.h"
#include "axisplot.h"
#include <QTimer>
#include "core/configmanager.h"


class AxisDetail : public QWidget
{
    Q_OBJECT
public:
    explicit AxisDetail(QWidget *parent = nullptr);

signals:

public slots:
    void onAxisSelected(int axisId);

private:
    AxisPlot *m_plot;
    AxisInfo *m_info;
    QTimer *m_timer;
    int m_interval = 500;
};

#endif // AXISDETAIL_H
