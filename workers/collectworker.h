#ifndef COLLECTWORKER_H
#define COLLECTWORKER_H

#include <QObject>
#include <QTimer>
#include "core/devicedata.h"
#include "datamanager/datamanager.h"
#include "modbustcpclient/modbustcpclient.h"
#include <vector>

static const int AXIS_BASE = 3032;
static const int AXIS_COUNT = 20;
static const int AXIS_SIZE = 11;

static const int CAMERA_BASE = 3252;
static const int CAMERA_COUNT = 6;
static const int CAMERA_SIZE = 4;

static const int CLAW_BASE = 3276;
static const int CLAW_COUNT = 8;
static const int CLAW_SIZE = 4;

static const int MOUTH_BASE = 3308;
static const int MOUTH_COUNT = 4;
static const int MOUTH_SIZE = 5;

class CollectWorker : public QObject
{
    Q_OBJECT
public:
    explicit CollectWorker(QObject *parent = nullptr);
    ~CollectWorker() override = default;

public slots:
    void start();
    void stop();
    void doWork();
    void loadConfig();

signals:

private:
    //模拟数据
//    void collectAxisPoints();
//    void collectCameraPoints();
//    void collectClawPoints();
//    void collectMouthPoints();

    void collectAxisPoints();
    void collectCameraPoints();
    void collectClawPoints();
    void collectMouthPoints();

    QTimer *m_timer = nullptr;
    int m_interval = 200;
    ModbusTcpClient *m_client = nullptr;
    std::string m_ip;
    int m_port = 0;
};

#endif // COLLECTWORKER_H
