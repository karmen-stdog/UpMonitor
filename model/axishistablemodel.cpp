#include "axishistablemodel.h"
#include <QDateTime>

AxisHisTableModel::AxisHisTableModel(QObject *parent) : QAbstractTableModel(parent)
{
    m_headers << "ID" << "轴号" << "时间" << "轴故障码" << "驱动器故障码"
              << "负限位" << "正限位" << "回原"
              << "位置" << "速度" << "跟随误差";
}

int AxisHisTableModel::rowCount(const QModelIndex &parent) const
{
    if(parent.isValid()){
        return 0;
    }
    return m_rows.size();
}

int AxisHisTableModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid()){
        return 0;
    }
    return m_headers.size();

}

QVariant AxisHisTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if(role == Qt::DisplayRole && orientation == Qt::Horizontal){
        return m_headers.value(section);
    }
    return QVariant();
}

QVariant AxisHisTableModel::data(const QModelIndex &index, int role) const
{
    if(!index.isValid() || index.row() >= m_rows.size()){
        return QVariant();
    }
    const AxisPoint &p = m_rows.at(index.row());

    if(role == Qt::DisplayRole){
        switch (index.column()) {
        case 0: return p.id;
        case 1: return p.axisId;
        case 2: return QDateTime::fromMSecsSinceEpoch(p.timestamp).toString("yyyy-MM-dd HH:mm:ss");
        case 3: return p.axisFaultCode;
        case 4: return p.driverFaultCode;
        case 5: return p.negLimitStatus;
        case 6: return p.posLimitStatus;
        case 7: return p.homeStatus;
        case 8: return QString::number(p.position, 'f', 6);
        case 9: return QString::number(p.speed, 'f', 6);
        case 10: return QString::number(p.followingError, 'f', 6);
        }
    }

    if (role == Qt::TextAlignmentRole) {
        return int(Qt::AlignCenter);
    }
    return QVariant();
}

void AxisHisTableModel::setRows(const QList<AxisPoint> &rows)
{
    beginResetModel();
    m_rows = rows;
    endResetModel();
}

void AxisHisTableModel::clearRows()
{
    beginResetModel();
    m_rows.clear();
    endResetModel();
}

