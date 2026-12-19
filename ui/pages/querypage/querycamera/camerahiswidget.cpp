#include "camerahiswidget.h"

CameraHisWidget::CameraHisWidget(QWidget *parent) : QWidget(parent)
{
    setObjectName("queryTab");

    m_beginEdit = new QDateTimeEdit(this);
    m_beginEdit->setCalendarPopup(true);
    m_beginEdit->setDisplayFormat("yyyy/MM/dd HH:mm");
    m_beginEdit->setDateTime(QDateTime::currentDateTime().addSecs(-3600));
    m_beginEdit->setFixedWidth(250);

    m_endEdit = new QDateTimeEdit(this);
    m_endEdit->setCalendarPopup(true);
    m_endEdit->setDisplayFormat("yyyy/MM/dd HH:mm");
    m_endEdit->setDateTime(QDateTime::currentDateTime());
    m_endEdit->setFixedWidth(250);

    m_deviceCombo = new QComboBox(this);
    m_deviceCombo->addItem("全部", -1);
    for (int i = 0; i < 6; ++i) {
        m_deviceCombo->addItem(QString("%1号").arg(i), i);
    }

    m_queryBtn = new QPushButton("查询", this);
    m_queryBtn->setObjectName("queryBtn");

    auto *filterBar = new QWidget(this);
    filterBar->setObjectName("filterBar");
    auto *filterLayout = new QHBoxLayout(filterBar);
    filterLayout->setContentsMargins(12, 6, 12, 6);
    filterLayout->setSpacing(10);
    filterLayout->addWidget(new QLabel("时间范围", filterBar));
    filterLayout->addWidget(m_beginEdit);
    filterLayout->addWidget(new QLabel("至", filterBar));
    filterLayout->addWidget(m_endEdit);
    filterLayout->addSpacing(20);
    filterLayout->addWidget(new QLabel("设备号", filterBar));
    filterLayout->addWidget(m_deviceCombo);
    filterLayout->addStretch();
    filterLayout->addWidget(m_queryBtn);

    m_table = new CameraHisTable(this);
    m_pager = new PagerWidget(this);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(16, 12, 16, 12);
    layout->setSpacing(10);
    layout->addWidget(filterBar);
    layout->addWidget(m_table, 1);
    layout->addWidget(m_pager);

    connect(m_queryBtn, &QPushButton::clicked, this, &CameraHisWidget::onQueryClicked);
    connect(m_pager, &PagerWidget::pageChanged, this, &CameraHisWidget::onPageChanged);

    m_page = 1;
    reload();
}

void CameraHisWidget::onQueryClicked()
{
    m_page = 1;
    reload();
}

void CameraHisWidget::onPageChanged(int page)
{
    m_page = page;
    reload();
}

void CameraHisWidget::reload()
{
    QueryParam param;
    param.deviceId = m_deviceCombo->currentData().toInt();
    param.fromMs = m_beginEdit->dateTime().toMSecsSinceEpoch();
    param.toMs = m_endEdit->dateTime().toMSecsSinceEpoch();

    const CameraResult result = m_dao.queryCameraPoints(param, m_page);

    if (!result.success) {
        m_table->clearRows();
        m_pager->setTotal(0, BaseDao::kPageSize);
        return;
    }

    m_page = result.page;
    m_table->setRows(result.rows);
    m_pager->setTotal(result.total, BaseDao::kPageSize);
}
