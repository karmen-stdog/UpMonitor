#ifndef AXISINFO_H
#define AXISINFO_H

#include <QObject>
#include <QWidget>
#include "datamanager/datamanager.h"
#include <QLabel>
#include <QGridLayout>
#include <QString>

class AxisInfo : public QWidget
{
    Q_OBJECT
public:
    explicit AxisInfo(QWidget *parent = nullptr);
    void setAxisId(int axisId);
    void refresh();

signals:

public slots:

private:
    int m_axisId;

    QLabel *m_axisIdValue;
    QLabel *m_axisFaultCodeValue;
    QLabel *m_driverFaultCodeValue;
    QLabel *m_negLimitStatusValue;
    QLabel *m_posLimitStatusValue;
    QLabel *m_homeStatusValue;
    QLabel *m_positionValue;
    QLabel *m_speedValue;
    QLabel *m_followingErrorValue;
};

#endif // AXISINFO_H
