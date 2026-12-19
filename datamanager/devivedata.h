#ifndef DEVIVEDATA_H
#define DEVIVEDATA_H

#include <QString>
#include <QVector>
#include <QMetaType>

struct AxisPoint{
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
    int faultCode = 0;         // 0正常/1超时
    int shotCount = 0;         // 拍照次数
    int doneCount = 0;         // 完成次数
    int timeoutCount = 0;      // 超时次数
};

struct ClawPoint{
    int faultCode = 0;
    int initialized = 0;       // 已初始化
    int clamped = 0;           // 已夹住
    int released = 0;          // 已松开
};

struct MouthPoint{
    int faultCode = 0;
    int sucked = 0;            // 已吸住
    int blown = 0;             // 已吹出
    int retracted = 0;         // 已收缩
    int timeout = 0;           // 超时
};

struct DeviceShot{
    QVector<AxisPoint> axes;
    QVector<CameraPoint> cameras;
    QVector<ClawPoint> claws;
    QVector<MouthPoint> mouths;
};

// 采集帧：采集线程每一拍发的就是它
struct CollectFrame
{
    quint64 seq = 0;            // 采集序号，每拍 +1
    qint64  stamp = 0;          // 采集时刻（毫秒时间戳）
    bool    online = false;     // 本次读取是否正常

    QVector<AxisPoint>   axes;      // 12：下标 0~11 -> 设备号 100~111
    QVector<CameraPoint> cameras;   // 4 ：下标 0~3  -> 相机0~3
    QVector<ClawPoint>   claws;     // 6 ：下标 0~5  -> 夹爪0~5
    QVector<MouthPoint>  mouths;    // 5 ：下标 0~4  -> 吸嘴0~4
};

Q_DECLARE_METATYPE(CollectFrame)

#endif // DEVIVEDATA_H
