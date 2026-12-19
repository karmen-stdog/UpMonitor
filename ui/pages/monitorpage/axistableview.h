#ifndef AXISTABLEVIEW_H
#define AXISTABLEVIEW_H

#include <QObject>
#include <QWidget>
#include <QTableView>
#include "model/axistablemodel.h"
#include "core/configmanager.h"
#include <QTimer>

class AxisTableView : public QWidget
{
    Q_OBJECT
public:
    explicit AxisTableView(QWidget *parent = nullptr);

signals:
    void axisSelected(int axisId);

public slots:

private:
    int m_interval = 500;
    QTableView *m_table;
    axisTableModel *m_model;
    QTimer *m_timer;
};

#endif // AXISTABLEVIEW_H
