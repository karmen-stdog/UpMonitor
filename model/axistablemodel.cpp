#include "axistablemodel.h"
#include <cmath>
#include <QDebug>
#include <QColor>

axisTableModel::axisTableModel(QObject *parent)
    : QAbstractTableModel(parent)
{
    m_headers << "状态" << "设备" << "速度" << "位置";
}

int axisTableModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()){
        return 0;
    }
    return m_devices.size();
}

int axisTableModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid()){
        return 0;
    }
    return m_headers.size();
}

QVariant axisTableModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_devices.size()) {
        return QVariant();
    }
    if (role == Qt::DisplayRole){
        const AxisPoint &device = m_devices.at(index.row());
        switch (index.column()) {
        case 0: return "●";
        case 1: return device.axisId;
        case 2: return device.speed;
        case 3: return device.position;
        }
    }
    if (role == Qt::ForegroundRole && index.column()==0){
        const AxisPoint &device = m_devices.at(index.row());
        const bool fault = (device.axisFaultCode != 0 || device.driverFaultCode != 0);
        return fault ? QColor("#D0342C") : QColor("#26C12E");
    }
    if (role == Qt::TextAlignmentRole){
        return int(Qt::AlignCenter);
    }
    return QVariant();
}

QVariant axisTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role == Qt::DisplayRole && orientation == Qt::Horizontal) {
        switch (section) {
        case 0: return m_headers[0];
        case 1: return m_headers[1];
        case 2: return m_headers[2];
        case 3: return m_headers[3];
        }
    }
    return QVariant();
}

void axisTableModel::freshDevices()
{
    QList<AxisPoint> devices = DataManager::instance().getAxisDevices();
    if(devices.isEmpty()){
        return;
    }
    for(AxisPoint &device : devices){
        device.position = std::round(device.position*10000.0f)/10000.0f;
        device.speed = std::round(device.speed*10000.0f)/10000.0f;
        device.followingError = std::round(device.followingError*10000.0f)/10000.0f;
    }
    if(m_devices.isEmpty()){
        beginInsertRows(QModelIndex(), 0, devices.size() - 1);
        m_devices = devices;
        endInsertRows();
    }else{
        m_devices = devices;
        emit dataChanged(index(0, 0), index(rowCount()-1, columnCount()-1));
    }
}

AxisPoint axisTableModel::getAxisPoint(int row)
{
    return m_devices[row];
}
