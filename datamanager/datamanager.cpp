#include "datamanager.h"
#include <core/configmanager.h>

DataManager::DataManager(QObject *parent) : QObject(parent)
{
    reloadCacheMax();
    connect(&ConfigManager::instance(), &ConfigManager::changed, this, &DataManager::reloadCacheMax);
}

void DataManager::reloadCacheMax()
{
    int max = ConfigManager::instance().getInt("DATA", "cacheMax");
    QMutexLocker locker(&m_mutex);
    m_cacheMax = max;

    if (m_aixsCache.size() > m_cacheMax) {
        m_aixsCache.erase(m_aixsCache.begin(),m_aixsCache.begin()+(m_aixsCache.size() - m_cacheMax));
    }
}

DataManager &DataManager::instance()
{
    static DataManager s_instance;
    return s_instance;
}

/*
 * 轴
*/
void DataManager::appendAxisPoints(QList<AxisPoint> &data)
{
    {
        QMutexLocker locker(&m_mutex);
        m_aixsDevices=data;
        m_aixsCache.append(data);

        if (m_aixsCache.size() > m_cacheMax) {
            m_aixsCache.erase(m_aixsCache.begin(),m_aixsCache.begin()+(m_aixsCache.size() - m_cacheMax));
        }
    }
    QList<PointData> points;
    points.reserve(data.size());
    for (const AxisPoint &point : data) {
        PointData item;
        item.type = PointType::Axis;
        item.axis = point;
        points.append(item);
    }
    enqueue(points);
}

QList<AxisPoint> &DataManager::getAxisDevices()
{
    QMutexLocker locker(&m_mutex);
    return m_aixsDevices;
}

AxisPoint DataManager::getAxisDevice(int axisId)
{
    QMutexLocker locker(&m_mutex);
    for(auto &device : m_aixsDevices){
        if(device.axisId == axisId){
            return device;
        }
    }
    return AxisPoint();
}

QMap<QString, QString> DataManager::getAxisSummary()
{
    QMutexLocker locker(&m_mutex);
    QMap<QString, QString> summary;
    int running = 0;
    int stopped = 0;
    int fault = 0;
    for(const AxisPoint &point : m_aixsDevices){
        if(point.axisFaultCode!=0 || point.driverFaultCode!=0){
            fault++;
        }
        if(point.speed>0.001f){
            running++;
        }else{
            stopped++;
        }
    }
    summary["running"] = QString("%1").arg(running);
    summary["stopped"] = QString("%1").arg(stopped);
    summary["fault"] = QString("%1").arg(fault);
    return summary;
}

QList<AxisPoint> DataManager::getAxisCache(int axisId)
{
    QMutexLocker locker(&m_mutex);
    QList<AxisPoint> points;
    for(const AxisPoint &it : m_aixsCache){
        if(it.axisId == axisId){
            points.append(it);
        }
    }
    return points;
}

/*
 * 相机
*/
void DataManager::appendCameraPoints(QList<CameraPoint> &data)
{
    {
    QMutexLocker locker(&m_mutex);
    m_cameraDevices = data;
    }

    QList<PointData> points;
    points.reserve(data.size());
    for (const CameraPoint &point : data) {
        PointData item;
        item.type = PointType::Camera;
        item.camera = point;
        points.append(item);
    }
    enqueue(points);

}

QList<CameraPoint> &DataManager::getCameraDevices()
{
    QMutexLocker locker(&m_mutex);
    return m_cameraDevices;
}

QMap<QString, QString> DataManager::getCameraSummary()
{
    QMutexLocker locker(&m_mutex);
    QMap<QString, QString> summary;
    int shot = 0;
    int done = 0;
    int fault = 0;
    for(const CameraPoint &point : m_cameraDevices){
        shot += point.shotCount;
        done += point.doneCount;
        if(point.faultCode != 0){
            fault++;
        }
    }

    summary["shot"] = QString("%1").arg(shot);
    summary["done"] = QString("%1").arg(done);
    summary["fault"] = QString("%1").arg(fault);
    return summary;
}

/*
 * 夹爪
*/
void DataManager::appendClawPoints(QList<ClawPoint> &data)
{
    {
    QMutexLocker locker(&m_mutex);
    m_clawDevices = data;
    }

    QList<PointData> points;
    points.reserve(data.size());
    for (const ClawPoint &point : data) {
        PointData item;
        item.type = PointType::Claw;
        item.claw = point;
        points.append(item);
    }
    enqueue(points);

}

QList<ClawPoint> &DataManager::getClawDevices()
{
    QMutexLocker locker(&m_mutex);
    return m_clawDevices;
}

QMap<QString, QString> DataManager::getClawSummary()
{
    QMutexLocker locker(&m_mutex);
    QMap<QString, QString> summary;
    int clamped = 0;
    int released = 0;
    int fault = 0;
    for(const ClawPoint &point : m_clawDevices){
        if(point.clamped != 0){
            clamped++;
        }
        if(point.released != 0){
            released++;
        }
        if(point.faultCode != 0){
            fault++;
        }
    }
    summary["clamped"] = QString("%1").arg(clamped);
    summary["released"] = QString("%1").arg(released);
    summary["fault"] = QString("%1").arg(fault);
    return summary;
}


/*
 * 吸嘴
*/
void DataManager::appendMouthPoints(QList<MouthPoint> &data)
{
    {
    QMutexLocker locker(&m_mutex);
    m_mouthDevices = data;
    }

    QList<PointData> points;
    points.reserve(data.size());
    for (const MouthPoint &point : data) {
        PointData item;
        item.type = PointType::Mouth;
        item.mouth = point;
        points.append(item);
    }
    enqueue(points);

}

QList<MouthPoint> &DataManager::getMouthDevices()
{
    QMutexLocker locker(&m_mutex);
    return m_mouthDevices;
}

QMap<QString, QString> DataManager::getMouthSummary()
{
    QMutexLocker locker(&m_mutex);
    QMap<QString, QString> summary;
    int sucked = 0;
    int blown = 0;
    int retracted = 0;
    int fault = 0;
    for(const MouthPoint &point : m_mouthDevices){
        if(point.sucked != 0){
            sucked++;
        }
        if(point.blown != 0){
            blown++;
        }
        if(point.retracted != 0){
            retracted++;
        }
        if(point.faultCode != 0){
            fault++;
        }
    }
    summary["sucked"] = QString("%1").arg(sucked);
    summary["blown"] = QString("%1").arg(blown);
    summary["retracted"] = QString("%1").arg(retracted);
    summary["fault"] = QString("%1").arg(fault);
    return summary;
}

void DataManager::enqueue(const QList<PointData> &data)
{
    QMutexLocker locker(&m_dbQueueMutex);
    for(const PointData &point : data){
        m_pointQueue.enqueue(point);
    }
    m_dbQueueCond.wakeOne();
}

QList<PointData> DataManager::dequeue()
{
    QMutexLocker locker(&m_dbQueueMutex);
    while (m_pointQueue.isEmpty() && !m_dbQueueClosed){
        m_dbQueueCond.wait(&m_dbQueueMutex);
    }

    QList<PointData> out;
    while (!m_pointQueue.isEmpty()) {
        out.append(m_pointQueue.dequeue());
    }
    return out;
}

void DataManager::closeQueue()
{
    QMutexLocker locker(&m_dbQueueMutex);
    m_dbQueueClosed = true;
    m_dbQueueCond.wakeAll();
}
