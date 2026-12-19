#include "axishistable.h"
#include <QHeaderView>

AxisHisTable::AxisHisTable(QWidget *parent) : QWidget(parent)
{
    m_model = new AxisHisTableModel(this);

    m_table = new QTableView(this);
    m_table->setObjectName("detailTable");
    m_table->setModel(m_model);

    QHeaderView *header = m_table->horizontalHeader();
    header->setSectionResizeMode(QHeaderView::Stretch);
    const int fixedCols[] = { 0, 1, 3, 4, 5, 6, 7 };
    for (int col : fixedCols) {
        header->setSectionResizeMode(col, QHeaderView::Fixed);
    }
    m_table->setColumnWidth(0, 100);
    m_table->setColumnWidth(1, 100);
    m_table->setColumnWidth(3, 100);
    m_table->setColumnWidth(4, 150);
    m_table->setColumnWidth(5, 80);
    m_table->setColumnWidth(6, 80);
    m_table->setColumnWidth(7, 80);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(m_table);
}

void AxisHisTable::setRows(const QList<AxisPoint> &rows)
{
    m_model->setRows(rows);
}

void AxisHisTable::clearRows()
{
    m_model->clearRows();
}
