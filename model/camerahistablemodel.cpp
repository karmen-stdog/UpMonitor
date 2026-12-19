#include "camerahistablemodel.h"

CameraHisTableModel::CameraHisTableModel(QObject *parent) : QAbstractTableModel(parent)
{
    m_headers << "ID" << "相机号" << "时间" << "故障码"
              << "拍照次数" << "完成次数" << "超时次数";
}

int CameraHisTableModel::rowCount(const QModelIndex &parent) const
{
    if(parent.isValid()){
        return 0;
    }
    return m_rows.size();
}

int CameraHisTableModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid()){
        return 0;
    }
    return m_headers.size();

}

QVariant CameraHisTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if(role == Qt::DisplayRole && orientation == Qt::Horizontal){
        return m_headers.value(section);
    }
    return QVariant();
}

QVariant CameraHisTableModel::data(const QModelIndex &index, int role) const
{
    if(!index.isValid() || index.row() >= m_rows.size()){
        return QVariant();
    }
    const CameraPoint &p = m_rows.at(index.row());

    if(role == Qt::DisplayRole){
        switch (index.column()) {
        case 0: return p.id;
        case 1: return p.cameraId;
        case 2: return QDateTime::fromMSecsSinceEpoch(p.timestamp).toString("yyyy-MM-dd HH:mm:ss");
        case 3: return p.faultCode;
        case 4: return p.shotCount;
        case 5: return p.doneCount;
        case 6: return p.timeoutCount;
        }
    }

    if (role == Qt::TextAlignmentRole) {
        return int(Qt::AlignCenter);
    }
    return QVariant();
}

void CameraHisTableModel::setRows(const QList<CameraPoint> &rows)
{
    beginResetModel();
    m_rows = rows;
    endResetModel();
}

void CameraHisTableModel::clearRows()
{
    beginResetModel();
    m_rows.clear();
    endResetModel();
}
