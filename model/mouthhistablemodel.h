#ifndef MOUTHHISTABLEMODEL_H
#define MOUTHHISTABLEMODEL_H

#include <QObject>
#include <QWidget>
#include <QAbstractTableModel>
#include "core/devicedata.h"
#include <QStringList>
#include <QDateTime>

class MouthHisTableModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    explicit MouthHisTableModel(QWidget *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;

    void setRows(const QList<MouthPoint> &rows);
    void clearRows();

signals:

public slots:

private:
    QStringList m_headers;
    QList<MouthPoint> m_rows;
};

#endif // MOUTHHISTABLEMODEL_H
