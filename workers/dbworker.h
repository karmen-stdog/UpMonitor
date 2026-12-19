#ifndef DBWORKER_H
#define DBWORKER_H

#include <QObject>
#include "datamanager/datamanager.h"
#include <atomic>
#include "dao/axisdao.h"
#include "dao/cameradao.h"
#include "dao/clawdao.h"
#include "dao/mouthdao.h"

class DbWorker : public QObject
{
    Q_OBJECT
public:
    explicit DbWorker(QObject *parent = nullptr);

public slots:
    void start();
    void stop();
    void doWork();

private:
    void test();
    void cleanHistory();

    AxisDao m_axisDao;
    CameraDao m_cameraDao;
    ClawDao   m_clawDao;
    MouthDao  m_mouthDao;

    QList<PointData> m_points;
    std::atomic<bool> m_running{false};
    qint64 m_lastCleanMs = 0;
};

#endif // DBWORKER_H
