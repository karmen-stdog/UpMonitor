#include "settingpage.h"

#include <QLabel>
#include <QVBoxLayout>
#include <QDebug>

SettingPage::SettingPage(QWidget *parent) : QWidget(parent)
{
    setObjectName("settingPage");

    init();

    auto *cardsLayout = new QHBoxLayout();
    cardsLayout->setSpacing(20);
    cardsLayout->addWidget(m_plcCard, 1);
    cardsLayout->addWidget(m_uiCard, 1);
    cardsLayout->addWidget(m_dataCard, 1);

    m_loadBtn = new QPushButton("加载");
    m_loadBtn->setObjectName("loadBtn");
    m_saveBtn = new QPushButton("保存");
    m_saveBtn->setObjectName("saveBtn");

    auto *footLayout = new QHBoxLayout();
    footLayout->setSpacing(20);
    footLayout->addStretch();
    footLayout->addWidget(m_loadBtn);
    footLayout->addWidget(m_saveBtn);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(20);
    layout->addLayout(cardsLayout, 1);
    layout->addLayout(footLayout);

    connect(m_loadBtn, &QPushButton::clicked, this, &SettingPage::onLoadClicked);
    connect(m_saveBtn, &QPushButton::clicked, this, &SettingPage::onSaveClicked);

    onLoadClicked();
}

void SettingPage::init()
{
    // PLC
    m_ipEdit = new QLineEdit();
    m_portSpin = new QSpinBox();
    m_portSpin->setRange(1,10000);
    m_slaveSpin = new QSpinBox();
    m_slaveSpin->setRange(1,300);
    m_collectSpin = new QSpinBox();
    m_collectSpin->setRange(1,10000);

    m_plcCard = new SettingCardWidget("PLC 通信", this);
    m_plcCard->addField("IP 地址", m_ipEdit);
    m_plcCard->addField("端口", m_portSpin);
    m_plcCard->addField("从站号", m_slaveSpin);
    m_plcCard->addField("采集周期 (ms)", m_collectSpin);

    // UI刷新
    m_summarySpin = new QSpinBox();
    m_summarySpin->setRange(1,5000);
    m_tableSpin = new QSpinBox();
    m_tableSpin->setRange(1,5000);
    m_detailSpin = new QSpinBox();
    m_detailSpin->setRange(1,5000);

    m_uiCard = new SettingCardWidget("UI 刷新设置", this);
    m_uiCard->addField("汇总卡刷新 (ms)", m_summarySpin);
    m_uiCard->addField("轴表格刷新 (ms)", m_tableSpin);
    m_uiCard->addField("轴曲线 & 轴详情 (ms)", m_detailSpin);

    // 数据缓存
    m_cacheSpin = new QSpinBox();
    m_cacheSpin->setRange(1000, 100000);

    m_dataCard = new SettingCardWidget("数据缓存", this);
    m_dataCard->addField("历史缓存上限", m_cacheSpin);
}

void SettingPage::onLoadClicked()
{
    ConfigManager &cfg = ConfigManager::instance();
    cfg.load();

    m_ipEdit->setText(cfg.getString("PLC", "ip"));
    m_portSpin->setValue(cfg.getInt("PLC", "port"));
    m_slaveSpin->setValue(cfg.getInt("PLC", "slave"));
    m_collectSpin->setValue(cfg.getInt("PLC", "collectInterval"));

    m_summarySpin->setValue(cfg.getInt("UI", "summaryInterval"));
    m_tableSpin->setValue(cfg.getInt("UI", "tableInterval"));
    m_detailSpin->setValue(cfg.getInt("UI", "detailInterval"));

    m_cacheSpin->setValue(cfg.getInt("DATA", "cacheMax"));
}

void SettingPage::onSaveClicked()
{
    ConfigManager &cfg = ConfigManager::instance();
    cfg.setString("PLC", "ip", m_ipEdit->text().trimmed());
    cfg.setInt("PLC", "port", m_portSpin->value());
    cfg.setInt("PLC", "slave", m_slaveSpin->value());
    cfg.setInt("PLC", "collectInterval", m_collectSpin->value());

    cfg.setInt("UI", "summaryInterval", m_summarySpin->value());
    cfg.setInt("UI", "tableInterval", m_tableSpin->value());
    cfg.setInt("UI", "detailInterval", m_detailSpin->value());

    cfg.setInt("DATA", "cacheMax", m_cacheSpin->value());

    cfg.save();
}
