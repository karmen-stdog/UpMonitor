#ifndef MOUTHHISTABLE_H
#define MOUTHHISTABLE_H

#include <QObject>
#include <QWidget>
#include <QTableView>
#include <QList>
#include <QHeaderView>
#include <QVBoxLayout>
#include "core/devicedata.h"
#include <QVBoxLayout>
#include "model/mouthhistablemodel.h"

class MouthHisTable : public QWidget
{
    Q_OBJECT
public:
    explicit MouthHisTable(QWidget *parent = nullptr);

    void setRows(const QList<MouthPoint> &rows);
    void clearRows();

signals:

public slots:

private:
    QTableView *m_table;
    MouthHisTableModel *m_model;
};

#endif // MOUTHHISTABLE_H
