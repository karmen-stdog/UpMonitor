#ifndef MONITORPAGE_H
#define MONITORPAGE_H

#include <QWidget>
#include "summarywidget.h"
#include <QTabWidget>
#include "axiswidget.h"
#include "camerawidget.h"
#include "clawwidget.h"
#include "mouthwidget.h"

class MonitorPage : public QWidget
{
    Q_OBJECT
public:
    explicit MonitorPage(QWidget *parent = nullptr);

private:
    SummaryWidget *m_summary;
    QTabWidget *m_tabs;
};

#endif // MONITORPAGE_H
