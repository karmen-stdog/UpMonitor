#ifndef DEVIVEDATA_H
#define DEVIVEDATA_H

#include <QString>
#include <QVector>
#include <QMetaType>


struct AxisPoint{
    int id;
    int axisId;
    qint64 timestamp;
    int axisFaultCode = 0;        // 轴故障码
    int driverFaultCode = 0;      // 驱动器故障码
    int negLimitStatus = 0;       // 负限位状态
    int posLimitStatus = 0;       // 正限位状态
    int homeStatus = 0;           // 原点回归状态
    float position = 0.0f;        // 当前位置
    float speed = 0.0f;           // 当前速度
    float followingError = 0.0f;  // 跟随误差
};

struct CameraPoint{
    int id;
    int cameraId;
    qint64 timestamp;
    int faultCode = 0;         // 0正常/1超时
    int shotCount = 0;         // 拍照次数
    int doneCount = 0;         // 完成次数
    int timeoutCount = 0;      // 超时次数
};

struct ClawPoint{
    int id;
    int clawId;
    qint64 timestamp;
    int faultCode = 0;
    int initialized = 0;       // 已初始化
    int clamped = 0;           // 已夹住
    int released = 0;          // 已松开
};

struct MouthPoint{
    int id;
    int mouthId;
    qint64 timestamp;
    int faultCode = 0;
    int sucked = 0;            // 已吸住
    int blown = 0;             // 已吹出
    int retracted = 0;         // 已收缩
    int timeout = 0;           // 超时
};


enum class PointType : uint8_t
{
    Axis = 0,
    Camera,
    Claw,
    Mouth
};

struct PointData{
    PointType type = PointType::Axis;
    union{
        AxisPoint axis;
        CameraPoint camera;
        ClawPoint claw;
        MouthPoint mouth;
    };
    PointData() : axis() {}
};


Q_DECLARE_METATYPE(AxisPoint)
Q_DECLARE_METATYPE(CameraPoint)
Q_DECLARE_METATYPE(ClawPoint)
Q_DECLARE_METATYPE(MouthPoint)


#endif // DEVIVEDATA_H
