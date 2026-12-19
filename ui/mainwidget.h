#ifndef MAINWIDGET_H
#define MAINWIDGET_H

#include <QWidget>
#include "common/topbarwidget.h"
#include "common/sidebarwidget.h"
#include "pages/monitorpage/monitorpage.h"
#include "pages/parampage/parampage.h"
#include "pages/alarmpage/alarmpage.h"
#include "pages/querypage/querypage.h"
#include "pages/settingpage/settingpage.h"

#include <QHBoxLayout>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QThread>
#include "workers/collectworker.h"
#include "workers/dbworker.h"

class MainWidget : public QWidget
{
    Q_OBJECT

public:
    MainWidget(QWidget *parent = nullptr);
    ~MainWidget();

private:
    TopBarWidget   *m_topBar  = nullptr;
    SideBarWidget  *m_sideBar = nullptr;
    QStackedWidget *m_stack   = nullptr;

    CollectWorker *m_collectWorker=nullptr;
    QThread *m_collectThread=nullptr;
    DbWorker *m_dbWorker=nullptr;
    QThread *m_dbThread=nullptr;
};

#endif // MAINWIDGET_H
