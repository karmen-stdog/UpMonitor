#include "axiswidget.h"

AxisWidget::AxisWidget(QWidget *parent) : QWidget(parent)
{
    QHBoxLayout *layout = new QHBoxLayout(this);
    m_tableview = new AxisTableView();
    m_detail = new AxisDetail();
    layout->addWidget(m_tableview,3);
    layout->addWidget(m_detail,5);
    connect(m_tableview,&AxisTableView::axisSelected,m_detail,&AxisDetail::onAxisSelected);
}
