#include "mainwidget.h"
#include "core/db.h"
#include "core/configmanager.h"

MainWidget::MainWidget(QWidget *parent)
    : QWidget(parent)
{
    setObjectName("mainWidget");
    setWindowTitle(QStringLiteral("镜片检测监控系统"));
    resize(1440, 980);
    setMinimumSize(1280,980);

    m_topBar  = new TopBarWidget(this);
    m_sideBar = new SideBarWidget(this);
    m_stack   = new QStackedWidget(this);
    m_stack->setObjectName("contentStack");

    m_stack->addWidget(new MonitorPage);    // 0 系统监控
    m_stack->addWidget(new ParamPage);      // 1 参数日志
    m_stack->addWidget(new AlarmPage);      // 2 报警日志
    m_stack->addWidget(new QueryPage);      // 3 数据查询
    m_stack->addWidget(new SettingPage);    // 4 系统设置

    // 侧边栏和内容
    auto *centerLayout = new QHBoxLayout;
    centerLayout->setContentsMargins(0, 0, 0, 0);
    centerLayout->setSpacing(0);
    centerLayout->addWidget(m_sideBar);
    centerLayout->addWidget(m_stack, 1);

    // 总体
    auto *allLayout = new QVBoxLayout(this);
    allLayout->setContentsMargins(0, 0, 0, 0);
    allLayout->setSpacing(0);
    allLayout->addWidget(m_topBar);
    allLayout->addLayout(centerLayout, 1);

    connect(m_sideBar, &SideBarWidget::pageTurned, m_stack, &QStackedWidget::setCurrentIndex);

    m_collectThread = new QThread(this);
    m_collectWorker = new CollectWorker();
    m_collectWorker->moveToThread(m_collectThread);
    connect(m_collectThread, &QThread::started,m_collectWorker,&CollectWorker::start);
    connect(m_collectThread, &QThread::finished,m_collectWorker,&CollectWorker::stop);
    connect(m_collectThread, &QThread::finished,m_collectThread, &QThread::deleteLater);
    connect(&ConfigManager::instance(), &ConfigManager::changed, m_collectWorker, &CollectWorker::loadConfig);
    m_collectThread->start();

    m_dbThread = new QThread(this);
    m_dbWorker = new DbWorker();
    m_dbWorker->moveToThread(m_dbThread);
    connect(m_dbThread, &QThread::started, m_dbWorker, &DbWorker::start);
    connect(m_dbThread, &QThread::finished, m_dbWorker, &QObject::deleteLater);
    m_dbThread->start();
}

MainWidget::~MainWidget()
{
    m_collectThread->quit();
    m_collectThread->wait();

    DataManager::instance().closeQueue();
    m_dbThread->quit();
    m_dbThread->wait();
}
