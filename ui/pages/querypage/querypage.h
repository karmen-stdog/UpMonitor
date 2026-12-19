#ifndef QUERYPAGE_H
#define QUERYPAGE_H

#include <QWidget>
#include <QTabWidget>
#include "queryaxis/axishiswidget.h"
#include "querycamera/camerahiswidget.h"
#include "queryclaw/clawhiswidget.h"
#include "querymouth/mouthhiswidget.h"

class QueryPage : public QWidget
{
    Q_OBJECT
public:
    explicit QueryPage(QWidget *parent = nullptr);

private:
    QTabWidget *m_tabs;
};

#endif // QUERYPAGE_H
