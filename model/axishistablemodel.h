#ifndef AXISHISTABLEMODEL_H
#define AXISHISTABLEMODEL_H

#include <QObject>
#include <QAbstractTableModel>
#include "core/devicedata.h"
#include <QStringList>

class AxisHisTableModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    explicit AxisHisTableModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;

    void setRows(const QList<AxisPoint> &rows);
    void clearRows();

signals:

public slots:

private:
    QStringList m_headers;
    QList<AxisPoint> m_rows;
};

#endif // AXISHISTABLEMODEL_H
