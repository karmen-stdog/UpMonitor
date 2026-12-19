#include "clawhistablemodel.h"

ClawHisTableModel::ClawHisTableModel(QWidget *parent) : QAbstractTableModel(parent)
{
    m_headers << "ID" << "夹爪号" << "时间" << "故障码"
              << "已初始化" << "已夹住" << "已松开";
}

int ClawHisTableModel::rowCount(const QModelIndex &parent) const
{
    if(parent.isValid()){
        return 0;
    }
    return m_rows.size();
}

int ClawHisTableModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid()){
        return 0;
    }
    return m_headers.size();

}

QVariant ClawHisTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if(role == Qt::DisplayRole && orientation == Qt::Horizontal){
        return m_headers.value(section);
    }
    return QVariant();
}

QVariant ClawHisTableModel::data(const QModelIndex &index, int role) const
{
    if(!index.isValid() || index.row() >= m_rows.size()){
        return QVariant();
    }
    const ClawPoint &p = m_rows.at(index.row());

    if(role == Qt::DisplayRole){
        switch (index.column()) {
        case 0: return p.id;
        case 1: return p.clawId;
        case 2: return QDateTime::fromMSecsSinceEpoch(p.timestamp).toString("yyyy-MM-dd HH:mm:ss");
        case 3: return p.faultCode;
        case 4: return p.initialized;
        case 5: return p.clamped;
        case 6: return p.released;
        }
    }

    if (role == Qt::TextAlignmentRole) {
        return int(Qt::AlignCenter);
    }
    return QVariant();
}

void ClawHisTableModel::setRows(const QList<ClawPoint> &rows)
{
    beginResetModel();
    m_rows = rows;
    endResetModel();
}

void ClawHisTableModel::clearRows()
{
    beginResetModel();
    m_rows.clear();
    endResetModel();
}
