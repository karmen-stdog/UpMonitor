#ifndef CAMERAHISTABLEMODEL_H
#define CAMERAHISTABLEMODEL_H

#include <QObject>
#include <QAbstractTableModel>
#include "core/devicedata.h"
#include <QStringList>
#include <QDateTime>

class CameraHisTableModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    explicit CameraHisTableModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;

    void setRows(const QList<CameraPoint> &rows);
    void clearRows();

signals:

public slots:

private:
    QStringList m_headers;
    QList<CameraPoint> m_rows;
};

#endif // CAMERAHISTABLEMODEL_H
