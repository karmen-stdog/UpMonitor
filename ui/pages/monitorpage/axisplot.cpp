#include "axisplot.h"
#include <QVBoxLayout>
#include <QDateTime>
#include "core/devicedata.h"

AxisPlot::AxisPlot(QWidget *parent) : QWidget(parent)
{
    m_plot = new QCustomPlot(this);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(m_plot);
    m_plot->setAntialiasedElements(QCP::aeAll);
    setupPlot();

    m_returnTimer = new QTimer(this);
    m_returnTimer->setSingleShot(true);
    connect(m_returnTimer,&QTimer::timeout,this,[this](){
       m_interacting=false;
    });
}

void AxisPlot::refresh()
{
    if(!m_interacting){
        double now = QDateTime::currentMSecsSinceEpoch()/1000.0;
        m_plot->xAxis->setRange(now - m_range, now);
    }

    QVector<double> xdata,ydata,ydata2;
    float ymin=std::numeric_limits<float>::max();
    float ymax=std::numeric_limits<float>::min();
    float ymin2=std::numeric_limits<float>::max();
    float ymax2=std::numeric_limits<float>::min();
    QList<AxisPoint> points = DataManager::instance().getAxisCache(m_axisId);
    for(const AxisPoint &point : points){
        double sec = point.timestamp/1000.0;
        if(sec > m_plot->xAxis->range().lower && sec < m_plot->xAxis->range().upper){
            xdata.append(sec);
            ydata.append(static_cast<double>(point.speed));
            ydata2.append(static_cast<double>(point.position));
            if(point.speed<ymin) ymin=point.speed;
            if(point.speed>ymax) ymax=point.speed;

            if(point.position<ymin2) ymin2=point.position;
            if(point.position>ymax2) ymax2=point.position;

        }
    }

    m_plot->graph(0)->setData(xdata,ydata);
    m_plot->graph(1)->setData(xdata,ydata2);
    float margin = (ymax - ymin)*0.2f;
    float margin2 = (ymax2 - ymin2)*0.2f;
    m_plot->yAxis->setRange(static_cast<double>(ymin-margin),static_cast<double>(ymax+margin));
    m_plot->yAxis2->setRange(static_cast<double>(ymin2-margin2),static_cast<double>(ymax2+margin2));

    m_plot->replot();
}

void AxisPlot::setAxisId(int axisId)
{
    m_axisId = axisId;
}

void AxisPlot::setupPlot()
{
    double now = QDateTime::currentMSecsSinceEpoch()/1000.0;
    m_plot->xAxis->setRange(now - m_range, now);

//    m_plot->xAxis->setLabel("时间 (s)");
    QSharedPointer<QCPAxisTickerDateTime> dateTicker(new QCPAxisTickerDateTime);
    dateTicker->setDateTimeFormat("HH:mm:ss");
    m_plot->xAxis->setTicker(dateTicker);
    m_plot->xAxis->setTickLabelRotation(30);

    m_plot->yAxis->setLabel("速度");
    m_plot->yAxis2->setLabel("位置");
    m_plot->yAxis2->setVisible(true);

    m_plot->addGraph(m_plot->xAxis,m_plot->yAxis);
    m_plot->addGraph(m_plot->xAxis,m_plot->yAxis2);
    m_plot->graph(0)->setName("速度");
    m_plot->graph(0)->setPen(QPen(Qt::red));
    m_plot->graph(1)->setName("位置");
    m_plot->graph(1)->setPen(QPen(Qt::green));
    m_plot->legend->setVisible(true);

    m_plot->setBackground(QBrush(QColor("#272A32")));
    m_plot->xAxis->setLabelColor(Qt::white);
    m_plot->yAxis->setLabelColor(Qt::white);
    m_plot->yAxis2->setLabelColor(Qt::white);
    m_plot->xAxis->setTickLabelColor(Qt::white);
    m_plot->yAxis->setTickLabelColor(Qt::white);
    m_plot->yAxis2->setTickLabelColor(Qt::white);
    m_plot->legend->setTextColor(Qt::white);
    m_plot->legend->setBrush(QBrush(QColor("#272A32")));

    m_plot->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    m_plot->axisRect()->setRangeDrag(Qt::Horizontal | Qt::Vertical);
    m_plot->axisRect()->setRangeZoom(Qt::Horizontal | Qt::Vertical);

    connect(m_plot,&QCustomPlot::mousePress,this,[this](){
        m_interacting=true;
        m_returnTimer->stop();
    });
    connect(m_plot,&QCustomPlot::mouseRelease,this,[this](){
        m_returnTimer->start(5000);
    });
    connect(m_plot,&QCustomPlot::mouseWheel,this,[this](){
        m_interacting=true;
        m_returnTimer->start(5000);
    });

}

