#ifndef HIS_H
#define HIS_H

#include <QString>
#include <QList>
#include "core/devicedata.h"

struct QueryParam{
    int deviceId = -1;
    qint64 fromMs = 0;
    qint64 toMs = 0;
};

struct AxisResult{
    bool success = false;
    int total = 0;
    int page = 0;
    QList<AxisPoint> rows;
};

struct CameraResult{
    bool success = false;
    int total = 0;
    int page = 0;
    QList<CameraPoint> rows;
};
struct ClawResult{
    bool success = false;
    int total = 0;
    int page = 0;
    QList<ClawPoint> rows;
};
struct MouthResult{
    bool success = false;
    int total = 0;
    int page = 0;
    QList<MouthPoint> rows;
};

#endif // HIS_H
