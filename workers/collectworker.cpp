#include "collectworker.h"
#include <QDebug>
#include <QtMath>
#include <QDateTime>
#include "core/configmanager.h"

CollectWorker::CollectWorker(QObject *parent)
    : QObject(parent)
{
    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &CollectWorker::doWork);
    m_timer->setSingleShot(true);
}

void CollectWorker::loadConfig()
{
    ConfigManager &cfg = ConfigManager::instance();
    m_ip = cfg.getString("PLC", "ip").toStdString();
    m_port = cfg.getInt("PLC", "port");
    m_interval = cfg.getInt("PLC", "collectInterval");

    if(m_client == nullptr){
        return;
    }

    m_client->connect(m_ip, m_port);
    m_timer->start(m_interval);
}

void CollectWorker::start()
{    
    loadConfig();

    m_timer->start(m_interval);
    m_client = new ModbusTcpClient(this);
    m_client->connect(m_ip, m_port);
}

void CollectWorker::stop()
{
    m_timer->stop();
}

void CollectWorker::doWork()
{
    collectAxisPoints();
    collectCameraPoints();
    collectClawPoints();
    collectMouthPoints();

    m_timer->start(m_interval);
}

/*
void CollectWorker::collectAxisPoints()
{
    QList<AxisPoint> data;
    for(int i=0;i<15;i++){
        AxisPoint point;
        point.axisId=i;
        point.timestamp=QDateTime::currentMSecsSinceEpoch();
        point.homeStatus=1;
        point.position=(10+i)*qSin(point.timestamp/1000.0);
        point.speed=(20+i)*qCos(point.timestamp/1000.0);
        point.driverFaultCode=point.timestamp%1000>300 ? 0:1;
        data.append(point);
    }
    DataManager::instance().appendAxisPoints(data);
}
*/

/*
void CollectWorker::collectCameraPoints()
{
    QList<CameraPoint> data;
    for(int i=0;i<4;i++){
        CameraPoint point;
        point.cameraId=i;
        point.timestamp=QDateTime::currentMSecsSinceEpoch();
        point.shotCount=point.timestamp % 360;
        point.doneCount=point.shotCount % 400;
        point.faultCode=point.timestamp % 10000 > 8000 ? 1:0;
        data.append(point);
    }
    DataManager::instance().appendCameraPoints(data);
}
*/

/*
void CollectWorker::collectClawPoints()
{
    QList<ClawPoint> data;
    for(int i=0;i<6;i++){
        ClawPoint point;
        point.clawId=i;
        point.timestamp=QDateTime::currentMSecsSinceEpoch();
        const bool clamped = ((point.timestamp / (1500 + i * 500)) % 2) == 0;
        point.initialized=1;
        point.clamped = clamped ? 1 : 0;
        point.released = clamped ? 0 : 1;
        point.faultCode=point.timestamp % 10000 > 8000 ? 1:0;
        data.append(point);
    }
    DataManager::instance().appendClawPoints(data);
}
*/

/*
void CollectWorker::collectMouthPoints()
{
    QList<MouthPoint> data;
    for(int i=0;i<4;i++){
        MouthPoint point;
        point.mouthId=i;
        point.timestamp=QDateTime::currentMSecsSinceEpoch();
        const bool blowing = (((point.timestamp / 3000) + i * 3) % 7) == 0;
        point.sucked = blowing ? 0 : 1;
        point.blown = blowing ? 1 : 0;
        point.retracted = 1;
        point.timeout = 0;
        point.faultCode=point.timestamp % 10000 > 8000 ? 1:0;
        data.append(point);
    }
    DataManager::instance().appendMouthPoints(data);
}
*/

void CollectWorker::collectAxisPoints()
{
    std::vector<uint16_t> regs;
    if(m_client->readHoldingRegisters(AXIS_BASE, AXIS_COUNT*AXIS_SIZE, regs) != AXIS_COUNT*AXIS_SIZE){
        return;
    }

    QList<AxisPoint> data;
    for(int i=0;i<AXIS_COUNT;i++){
        int a = i * AXIS_SIZE;
        AxisPoint point;
        point.id=i;
        point.axisId=i;
        point.timestamp=QDateTime::currentMSecsSinceEpoch();
        point.axisFaultCode=regs[a];
        point.driverFaultCode=regs[a+1];
        point.negLimitStatus=regs[a+2];
        point.posLimitStatus=regs[a+3];
        point.homeStatus=regs[a+4];
        point.position=modbus_get_float_cdab(&regs[a+5]);
        point.speed=modbus_get_float_cdab(&regs[a+7]);
        point.followingError=modbus_get_float_cdab(&regs[a+9]);
        data.append(point);
    }
    DataManager::instance().appendAxisPoints(data);
}

void CollectWorker::collectCameraPoints()
{
    std::vector<uint16_t> regs;
    if(m_client->readHoldingRegisters(CAMERA_BASE, CAMERA_COUNT*CAMERA_SIZE, regs) != CAMERA_COUNT*CAMERA_SIZE){
        return;
    }

    QList<CameraPoint> data;
    for(int i=0;i<CAMERA_COUNT;i++){
        int a = i * CAMERA_SIZE;
        CameraPoint point;
        point.id=i;
        point.cameraId=i;
        point.timestamp=QDateTime::currentMSecsSinceEpoch();
        point.faultCode=regs[a];
        point.shotCount=regs[a+1];
        point.doneCount=regs[a+2];
        point.timeoutCount=regs[a+3];
        data.append(point);
    }
    DataManager::instance().appendCameraPoints(data);
}

void CollectWorker::collectClawPoints()
{
    std::vector<uint16_t> regs;
    if (m_client->readHoldingRegisters(CLAW_BASE, CLAW_COUNT*CLAW_SIZE, regs) != CLAW_COUNT*CLAW_SIZE) {
        return;
    }

    QList<ClawPoint> data;
    for(int i=0;i<CLAW_COUNT;i++) {
        int a = i * CLAW_SIZE;
        ClawPoint point;
        point.id = i;
        point.clawId = i;
        point.timestamp=QDateTime::currentMSecsSinceEpoch();
        point.faultCode=regs[a];
        point.initialized=regs[a+1];
        point.clamped=regs[a+2];
        point.released=regs[a+3];
        data.append(point);
    }
    DataManager::instance().appendClawPoints(data);
}

void CollectWorker::collectMouthPoints()
{
    std::vector<uint16_t> regs;
    if (m_client->readHoldingRegisters(MOUTH_BASE, MOUTH_COUNT*MOUTH_SIZE, regs) != MOUTH_COUNT*MOUTH_SIZE) {
        return;
    }

    QList<MouthPoint> data;
    for (int i = 0; i < MOUTH_COUNT; ++i) {
        int a = i * MOUTH_SIZE;
        MouthPoint point;
        point.id = i;
        point.mouthId = i;
        point.timestamp = QDateTime::currentMSecsSinceEpoch();
        point.faultCode = regs[a];
        point.sucked = regs[a+1];
        point.blown = regs[a+2];
        point.retracted = regs[a+3];
        point.timeout = regs[a+4];
        data.append(point);
    }
    DataManager::instance().appendMouthPoints(data);
}

