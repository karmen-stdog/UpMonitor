#include "camerahistable.h"

CameraHisTable::CameraHisTable(QWidget *parent) : QWidget(parent)
{
    m_model = new CameraHisTableModel(this);

    m_table = new QTableView(this);
    m_table->setObjectName("detailTable");
    m_table->setModel(m_model);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setAlternatingRowColors(true);
    m_table->setShowGrid(false);
    m_table->verticalHeader()->setVisible(false);
    m_table->verticalHeader()->setDefaultSectionSize(36);

    QHeaderView *header = m_table->horizontalHeader();
    header->setSectionResizeMode(QHeaderView::Stretch);
    header->setSectionResizeMode(0, QHeaderView::Fixed);
    header->setSectionResizeMode(1, QHeaderView::Fixed);
    m_table->setColumnWidth(0, 100);
    m_table->setColumnWidth(1, 100);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(m_table);
}
void CameraHisTable::setRows(const QList<CameraPoint> &rows)
{
    m_model->setRows(rows);
}

void CameraHisTable::clearRows()
{
    m_model->clearRows();
}
