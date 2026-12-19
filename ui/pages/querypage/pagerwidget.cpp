#include "pagerwidget.h"

PagerWidget::PagerWidget(QWidget *parent) : QWidget(parent)
{
    setObjectName("pageBar");

    m_totalLabel = new QLabel(this);
    m_pageLabel = new QLabel(this);

    m_firstBtn = new QPushButton("首页", this);
    m_prevBtn = new QPushButton("上一页", this);
    m_nextBtn = new QPushButton("下一页", this);
    m_lastBtn = new QPushButton("尾页", this);
    m_firstBtn->setObjectName("pagerBtn");
    m_prevBtn->setObjectName("pagerBtn");
    m_nextBtn->setObjectName("pagerBtn");
    m_lastBtn->setObjectName("pagerBtn");

    auto *layout = new QHBoxLayout(this);
    layout->setContentsMargins(12,10,12,10);
    layout->setSpacing(10);
    layout->addWidget(m_totalLabel);
    layout->addStretch();
    layout->addWidget(m_firstBtn);
    layout->addWidget(m_prevBtn);
    layout->addWidget(m_pageLabel);
    layout->addWidget(m_nextBtn);
    layout->addWidget(m_lastBtn);

    connect(m_firstBtn, &QPushButton::clicked, this, [this](){ applyPage(1); });
    connect(m_prevBtn, &QPushButton::clicked, this, [this](){ applyPage(m_page - 1); });
    connect(m_nextBtn, &QPushButton::clicked, this, [this](){ applyPage(m_page + 1); });
    connect(m_lastBtn, &QPushButton::clicked, this, [this](){ applyPage(pageCount()); });

    updateUi();
}

void PagerWidget::setTotal(int total, int pageSize)
{
    m_total = total;
    m_pageSize = pageSize > 0 ? pageSize : 20;
    if(m_page < 1){
        m_page = 1;
    }
    if(m_page>pageCount()){
        m_page = pageCount() > 0 ? pageCount() : 1;
    }
    updateUi();
}

int PagerWidget::page() const
{
    return m_page;
}

int PagerWidget::pageCount() const
{
    if(m_pageSize <= 0){
        return 0;
    }
    return (m_total + m_pageSize - 1) / m_pageSize;
}

void PagerWidget::applyPage(int page)
{
    const int count = pageCount();
    if(page < 1){
        page = 1;
    }
    if(count > 0 && page > count){
        page = count;
    }
    if(page == m_page){
        updateUi();
        return;
    }
    m_page = page;
    updateUi();
    emit pageChanged(m_page);
}

void PagerWidget::updateUi()
{
    const int count = pageCount();
    m_totalLabel->setText(QString("共 %1 条").arg(m_total));
    if(count == 0){
        m_pageLabel->setText("第 0 / 0 页");
    }else{
        m_pageLabel->setText(QString("第 %1 / %2 页").arg(m_page).arg(count));
    }
    m_firstBtn->setEnabled(m_page > 1);
    m_prevBtn->setEnabled(m_page > 1);
    m_nextBtn->setEnabled(m_page < count);
    m_lastBtn->setEnabled(m_page < count);
}
