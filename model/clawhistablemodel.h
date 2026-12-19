#ifndef CLAWHISTABLEMODEL_H
#define CLAWHISTABLEMODEL_H

#include <QObject>
#include <QWidget>
#include <QAbstractTableModel>
#include "core/devicedata.h"
#include <QStringList>
#include <QDateTime>

class ClawHisTableModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    explicit ClawHisTableModel(QWidget *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;

    void setRows(const QList<ClawPoint> &rows);
    void clearRows();

signals:

public slots:

private:
    QStringList m_headers;
    QList<ClawPoint> m_rows;
};

#endif // CLAWHISTABLEMODEL_H
