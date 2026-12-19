#ifndef CLAWHISTABLE_H
#define CLAWHISTABLE_H

#include <QObject>
#include <QWidget>
#include <QTableView>
#include <QList>
#include <QHeaderView>
#include <QVBoxLayout>
#include "core/devicedata.h"
#include <QVBoxLayout>
#include "model/clawhistablemodel.h"

class ClawHisTable : public QWidget
{
    Q_OBJECT
public:
    explicit ClawHisTable(QWidget *parent = nullptr);

    void setRows(const QList<ClawPoint> &rows);
    void clearRows();

signals:

public slots:

private:
    QTableView *m_table;
    ClawHisTableModel *m_model;
};

#endif // CLAWHISTABLE_H
