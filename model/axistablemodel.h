#ifndef AXISTABLEMODEL_H
#define AXISTABLEMODEL_H

#include <QAbstractTableModel>
#include "core/devicedata.h"
#include <QList>
#include "datamanager/datamanager.h"

class axisTableModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    explicit axisTableModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;

    void freshDevices();
    AxisPoint getAxisPoint(int row);

private:
    float roundToF(float v, int decimals);
    QStringList m_headers;
    QList<AxisPoint> m_devices;
};

#endif // AXISTABLEMODEL_H
