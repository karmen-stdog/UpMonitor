#ifndef CAMERADAO_H
#define CAMERADAO_H

#include <QObject>
#include <QVariantMap>

#include "basedao.h"
#include "core/devicedata.h"
#include "core/his.h"

class CameraDao : public BaseDao
{
    Q_OBJECT
public:
    explicit CameraDao(QObject *parent = nullptr);

    bool insertCameraPoints(const QList<CameraPoint> &points);
    CameraResult queryCameraPoints(const QueryParam &param, int page);
    bool deleteBefore(qint64 toMs);

private:
    bool isChanged(const CameraPoint &point) const;
    CameraPoint turnCameraPoint(const QVariantMap &row);
    QList<CameraPoint> m_last;
};

#endif // CAMERADAO_H
