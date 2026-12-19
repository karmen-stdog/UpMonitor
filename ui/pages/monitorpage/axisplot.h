#ifndef AXISPLOT_H
#define AXISPLOT_H

#include <QObject>
#include <QWidget>
#include "3rdparty/qcustomplot-source/qcustomplot.h"
#include "datamanager/datamanager.h"
#include <QTimer>

class AxisPlot : public QWidget
{
    Q_OBJECT
public:
    explicit AxisPlot(QWidget *parent = nullptr);
    void refresh();
    void setAxisId(int axisId);

signals:

public slots:

private:
    void setupPlot();
    QCustomPlot *m_plot;
    double m_range=30;
    int m_axisId;
    bool m_interacting=false;
    QTimer *m_returnTimer;
};

#endif // AXISPLOT_H
