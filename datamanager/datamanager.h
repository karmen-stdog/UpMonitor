#ifndef DATAMANAGER_H
#define DATAMANAGER_H

#include <QObject>
#include <QMutex>
#include <QList>
#include "core/devicedata.h"
#include <QMap>
#include <QString>
#include <QQueue>
#include <QWaitCondition>

class DataManager : public QObject
{
    Q_OBJECT
public:
    static DataManager &instance();
    void reloadCacheMax();

    void appendAxisPoints(QList<AxisPoint> &data);
    // 获取最新轴数据
    QList<AxisPoint> &getAxisDevices();
    AxisPoint getAxisDevice(int axisId);
    QMap<QString,QString> getAxisSummary();
    QList<AxisPoint> getAxisCache(int axisId);

    void appendCameraPoints(QList<CameraPoint> &data);
    QList<CameraPoint> &getCameraDevices();
    QMap<QString, QString> getCameraSummary();

    void appendClawPoints(QList<ClawPoint> &data);
    QList<ClawPoint> &getClawDevices();
    QMap<QString, QString> getClawSummary();

    void appendMouthPoints(QList<MouthPoint> &data);
    QList<MouthPoint> &getMouthDevices();
    QMap<QString, QString> getMouthSummary();

    void enqueue(const QList<PointData> &data);
    QList<PointData> dequeue();
    void closeQueue();

signals:

public slots:

private:
    explicit DataManager(QObject *parent = nullptr);
    DataManager(const DataManager &) = delete;
    DataManager &operator=(const DataManager &) = delete;
    QMutex m_mutex;
    int m_cacheMax = 10000;

    QList<AxisPoint> m_aixsDevices;
    QList<AxisPoint> m_aixsCache;
    QList<CameraPoint> m_cameraDevices;
    QList<ClawPoint> m_clawDevices;
    QList<MouthPoint> m_mouthDevices;

    QMutex m_dbQueueMutex;
    QQueue<PointData> m_pointQueue;
    QWaitCondition m_dbQueueCond;
    bool m_dbQueueClosed = false;
};

#endif // DATAMANAGER_H
