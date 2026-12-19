#include "dbworker.h"
#include <QDebug>
#include <QDateTime>

static const qint64 kCleanIntervalMs = 3600LL * 1000;
const qint64 kKeepMs = 24LL * 3600 * 1000;

DbWorker::DbWorker(QObject *parent) : QObject(parent)
{
}

void DbWorker::start()
{
    m_lastCleanMs = QDateTime::currentMSecsSinceEpoch();
    cleanHistory();

    m_running = true;
    while (m_running) {
        m_points = DataManager::instance().dequeue();
        if (m_points.isEmpty()){
            break;
        }
        doWork();
    }
    m_running = false;
}

void DbWorker::stop()
{
    m_running = false;
    DataManager::instance().closeQueue();
}

void DbWorker::doWork()
{
//    test();
    const qint64 nowMs = QDateTime::currentMSecsSinceEpoch();
    if (nowMs - m_lastCleanMs >= kCleanIntervalMs) {
        m_lastCleanMs = nowMs;
        cleanHistory();
    }

    QList<AxisPoint> axisPoints;
    QList<CameraPoint> cameraPoints;
    QList<ClawPoint> clawPoints;
    QList<MouthPoint> mouthPoints;
    for(const PointData &point : m_points) {
        switch(point.type) {
        case PointType::Axis:
            axisPoints.append(point.axis);
            break;
        case PointType::Camera:
            cameraPoints.append(point.camera);
            break;
        case PointType::Claw:
            clawPoints.append(point.claw);
            break;
        case PointType::Mouth:
            mouthPoints.append(point.mouth);
            break;
        }
    }

    if (!axisPoints.isEmpty()) {
        m_axisDao.insertAxisPoints(axisPoints);
    }
    if (!cameraPoints.isEmpty()) {
        m_cameraDao.insertCameraPoints(cameraPoints);
    }
    if (!clawPoints.isEmpty()) {
        m_clawDao.insertClawPoints(clawPoints);
    }
    if (!mouthPoints.isEmpty()) {
        m_mouthDao.insertMouthPoints(mouthPoints);
    }
}

void DbWorker::cleanHistory()
{
    const qint64 ms = QDateTime::currentMSecsSinceEpoch() - kKeepMs;

    m_axisDao.deleteBefore(ms);
    m_cameraDao.deleteBefore(ms);
    m_clawDao.deleteBefore(ms);
    m_mouthDao.deleteBefore(ms);
}

void DbWorker::test()
{
    for (const PointData &point : m_points){
        switch (point.type) {
        case PointType::Axis:
            qDebug() << "[0]" << point.axis.axisId
                     << point.axis.position
                     << point.axis.speed;
            break;

        case PointType::Camera:
            qDebug() << "[1]" << point.camera.cameraId
                     << point.camera.shotCount
                     << point.camera.doneCount;
            break;

        case PointType::Claw:
            qDebug() << "[2]" << point.claw.clawId
                     << point.claw.clamped
                     << point.claw.released;
            break;

        case PointType::Mouth:
            qDebug() << "[3]" << point.mouth.mouthId
                     << point.mouth.sucked
                     << point.mouth.blown;
            break;
        }
    }
}

