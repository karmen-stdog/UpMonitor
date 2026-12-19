#include "mouthhistablemodel.h"

MouthHisTableModel::MouthHisTableModel(QWidget *parent) : QAbstractTableModel(parent)
{
    m_headers << "ID" << "吸嘴号" << "时间" << "故障码"
              << "已吸住" << "已吹出" << "已收缩" << "超时";
}

int MouthHisTableModel::rowCount(const QModelIndex &parent) const
{
    if(parent.isValid()){
        return 0;
    }
    return m_rows.size();
}

int MouthHisTableModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid()){
        return 0;
    }
    return m_headers.size();

}

QVariant MouthHisTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if(role == Qt::DisplayRole && orientation == Qt::Horizontal){
        return m_headers.value(section);
    }
    return QVariant();
}

QVariant MouthHisTableModel::data(const QModelIndex &index, int role) const
{
    if(!index.isValid() || index.row() >= m_rows.size()){
        return QVariant();
    }
    const MouthPoint &p = m_rows.at(index.row());

    if(role == Qt::DisplayRole){
        switch (index.column()) {
        case 0: return p.id;
        case 1: return p.mouthId;
        case 2: return QDateTime::fromMSecsSinceEpoch(p.timestamp).toString("yyyy-MM-dd HH:mm:ss");
        case 3: return p.faultCode;
        case 4: return p.sucked;
        case 5: return p.blown;
        case 6: return p.retracted;
        case 7: return p.timeout;
        }
    }

    if (role == Qt::TextAlignmentRole) {
        return int(Qt::AlignCenter);
    }
    return QVariant();
}

void MouthHisTableModel::setRows(const QList<MouthPoint> &rows)
{
    beginResetModel();
    m_rows = rows;
    endResetModel();
}

void MouthHisTableModel::clearRows()
{
    beginResetModel();
    m_rows.clear();
    endResetModel();
}
