#ifndef AXISHISTABLE_H
#define AXISHISTABLE_H

#include <QObject>
#include <QWidget>
#include <QTableView>
#include <QList>
#include "model/axishistablemodel.h"
#include "core/devicedata.h"
#include <QVBoxLayout>

class AxisHisTable : public QWidget
{
    Q_OBJECT
public:
    explicit AxisHisTable(QWidget *parent = nullptr);

    void setRows(const QList<AxisPoint> &rows);
    void clearRows();

signals:

public slots:

private:
    QTableView *m_table;
    AxisHisTableModel *m_model;
};

#endif // AXISHISTABLE_H
