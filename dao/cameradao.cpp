#include "cameradao.h"
#include <QDebug>

CameraDao::CameraDao(QObject *parent) : BaseDao(parent)
{
}

bool CameraDao::insertCameraPoints(const QList<CameraPoint> &points)
{
    QList<CameraPoint> changed;
    changed.reserve(points.size());
    for(const CameraPoint &p : points){
        if(isChanged(p)){
            changed.append(p);
        }
    }
    if(changed.isEmpty()){
        return true;
    }

    static const QString sql = "INSERT INTO camera_point"
            "(cameraId, timestamp, faultCode, shotCount, doneCount, timeoutCount)"
            " values(?,?,?,?,?,?)";
    if(!m_db.beginTransaction()){
        qWarning()<<"开启失败";
        return false;
    }

    for(const CameraPoint &p : changed){
        DbResult r = m_db.execute(sql,{p.cameraId, p.timestamp, p.faultCode,
                                  p.shotCount, p.doneCount, p.timeoutCount});
        if(!r.success){
            qWarning()<<"写入失败"<<r.msg;
            m_db.rollback();
            return false;
        }
    }
    if(!m_db.commit()){
        qWarning()<<"提交失败";
        return false;
    }

    for(const CameraPoint &p : changed){
        bool found = false;
        for(CameraPoint &last : m_last){
            if (last.cameraId == p.cameraId){
                last = p;
                found = true;
                break;
            }
        }
        if(!found){
            m_last.append(p);
        }
    }
    return true;
}

CameraResult CameraDao::queryCameraPoints(const QueryParam &param, int page)
{
    CameraResult r;

    DbResult c;
    if(param.deviceId >= 0) {
        c = m_db.query(
            "SELECT COUNT(*) AS cnt FROM camera_point"
            " WHERE timestamp BETWEEN ? AND ? AND cameraId = ?",
            {param.fromMs, param.toMs, param.deviceId});
    }else{
        c = m_db.query(
            "SELECT COUNT(*) AS cnt FROM camera_point"
            " WHERE timestamp BETWEEN ? AND ?",
            {param.fromMs, param.toMs});
    }
    if(!c.success){
        qWarning()<<c.msg;
        return r;
    }
    r.total = c.rows.first().value("cnt").toInt();

    const int pageCount = (r.total + kPageSize - 1) / kPageSize;
    r.page = qBound(1, page, qMax(1, pageCount));

    DbResult p;
    if(param.deviceId >= 0) {
        p = m_db.query(
            "SELECT * FROM camera_point"
            " WHERE timestamp BETWEEN ? AND ? AND cameraId = ?"
            " LIMIT ? OFFSET ?",
            {param.fromMs, param.toMs, param.deviceId, kPageSize, (r.page - 1) * kPageSize});
    }else{
        p = m_db.query(
            "SELECT * FROM camera_point"
            " WHERE timestamp BETWEEN ? AND ?"
            " LIMIT ? OFFSET ?",
            {param.fromMs, param.toMs, kPageSize, (r.page - 1) * kPageSize});
    }
    if(!p.success){
        qWarning()<<p.msg;
        return r;
    }

    r.rows.reserve(p.rows.size());
    for(const QVariantMap &row : p.rows){
        r.rows.append(turnCameraPoint(row));
    }

    r.success = true;
    return r;
}

bool CameraDao::deleteBefore(qint64 toMs)
{
    DbResult d = m_db.execute("DELETE FROM camera_point WHERE timestamp < ?", {toMs});
    if (!d.success) {
        qWarning()<<"删除历史失败"<<d.msg;
    }
    return d.success;
}

bool CameraDao::isChanged(const CameraPoint &point) const
{
    for(const CameraPoint &last : m_last){
        if(last.cameraId != point.cameraId){
            continue;
        }
        return point.faultCode != last.faultCode
                || point.shotCount != last.shotCount
                || point.doneCount != last.doneCount
                || point.timeoutCount != last.timeoutCount;
    }
    return true;
}

CameraPoint CameraDao::turnCameraPoint(const QVariantMap &row)
{
    CameraPoint p;
    p.id = row.value("id").toInt();
    p.cameraId = row.value("cameraId").toInt();
    p.timestamp = row.value("timestamp").toLongLong();
    p.faultCode = row.value("faultCode").toInt();
    p.shotCount = row.value("shotCount").toInt();
    p.doneCount = row.value("doneCount").toInt();
    p.timeoutCount = row.value("timeoutCount").toInt();
    return p;
}
