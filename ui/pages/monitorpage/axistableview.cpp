#include "axistableview.h"
#include <QVBoxLayout>
#include <QHeaderView>

AxisTableView::AxisTableView(QWidget *parent) : QWidget(parent)
{
    m_interval = ConfigManager::instance().getInt("UI", "tableInterval");

    m_table = new QTableView(this);
    m_model = new axisTableModel(this);
    m_table->setModel(m_model);

    m_table->setColumnWidth(0,50);
    m_table->setColumnWidth(1,100);
    QHeaderView *hh = m_table->horizontalHeader();
    hh->setSectionResizeMode(2, QHeaderView::Stretch);
    hh->setSectionResizeMode(3, QHeaderView::Stretch);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    connect(m_table->selectionModel(),&QItemSelectionModel::currentRowChanged,this,[this](const QModelIndex &current){
        int axisId = m_model->getAxisPoint(current.row()).axisId;
        emit axisSelected(axisId);
    });

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(m_table);

    m_timer = new QTimer(this);
    m_timer->setInterval(m_interval);
    connect(m_timer, &QTimer::timeout, this, [this]() {
        m_model->freshDevices();
        if(m_table->selectionModel()->selectedRows().empty()){
            if(m_model->rowCount()>0){
                m_table->selectRow(0);
            }
        }
    });
    m_timer->start();

    connect(&ConfigManager::instance(), &ConfigManager::changed, this, [this]() {
        m_interval = ConfigManager::instance().getInt("UI", "tableInterval");
        m_timer->setInterval(m_interval);
    });
}
