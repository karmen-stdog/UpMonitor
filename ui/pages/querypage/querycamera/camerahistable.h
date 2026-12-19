#ifndef CAMERAHISTABLE_H
#define CAMERAHISTABLE_H

#include <QObject>
#include <QWidget>
#include <QTableView>
#include <QList>
#include <QHeaderView>
#include <QVBoxLayout>
#include "core/devicedata.h"
#include <QVBoxLayout>
#include "model/camerahistablemodel.h"

class CameraHisTable : public QWidget
{
    Q_OBJECT
public:
    explicit CameraHisTable(QWidget *parent = nullptr);

    void setRows(const QList<CameraPoint> &rows);
    void clearRows();

signals:

public slots:

private:
    QTableView *m_table;
    CameraHisTableModel *m_model;
};

#endif // CAMERAHISTABLE_H
