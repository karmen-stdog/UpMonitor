#ifndef AXISWIDGET_H
#define AXISWIDGET_H

#include <QObject>
#include <QWidget>
#include <QHBoxLayout>
#include "axistableview.h"
#include "axisdetail.h"

class AxisWidget : public QWidget
{
    Q_OBJECT
public:
    explicit AxisWidget(QWidget *parent = nullptr);

signals:

public slots:

private:
    AxisTableView *m_tableview;
    AxisDetail *m_detail;
};

#endif // AXISWIDGET_H
