#include "axisdao.h"
#include <QDebug>

AxisDao::AxisDao(QObject *parent) : BaseDao(parent)
{
}

bool AxisDao::insertAxisPoints(const QList<AxisPoint> &points)
{
    QList<AxisPoint> changed;
    changed.reserve(points.size());
    for(const AxisPoint &p : points){
        if(isChanged(p)){
            changed.append(p);
        }
    }
    if(changed.isEmpty()){
        return true;
    }

    static const QString sql = "INSERT INTO axis_point"
            "(axisId, timestamp, axisFaultCode, driverFaultCode, negLimitStatus, posLimitStatus, homeStatus, position, speed, followingError)"
            " values(?,?,?,?,?,?,?,?,?,?)";
    if(!m_db.beginTransaction()){
        qWarning()<<"开启失败";
        return false;
    }

    for(const AxisPoint &p : changed){
        DbResult r = m_db.execute(sql,{p.axisId, p.timestamp, p.axisFaultCode, p.driverFaultCode,
                                  p.negLimitStatus, p.posLimitStatus, p.homeStatus,
                                  p.position, p.speed, p.followingError});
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

    for(const AxisPoint &p : changed){
        bool found = false;
        for(AxisPoint &last : m_last){
            if (last.axisId == p.axisId){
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

AxisResult AxisDao::queryAxisPoints(const QueryParam &param, int page)
{
    AxisResult r;
    
    DbResult c;
    if(param.deviceId >= 0) {
        c = m_db.query(
            "SELECT COUNT(*) AS cnt FROM axis_point"
            " WHERE timestamp BETWEEN ? AND ? AND axisId = ?",
            {param.fromMs, param.toMs, param.deviceId});
    }else{
        c = m_db.query(
            "SELECT COUNT(*) AS cnt FROM axis_point"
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
            "SELECT * FROM axis_point"
            " WHERE timestamp BETWEEN ? AND ? AND axisId = ?"
            " LIMIT ? OFFSET ?",
            {param.fromMs, param.toMs, param.deviceId, kPageSize, (r.page - 1) * kPageSize});
    }else{
        p = m_db.query(
            "SELECT * FROM axis_point"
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
        r.rows.append(turnAxisPoint(row));
    }

    r.success = true;
    return r;
}

bool AxisDao::deleteBefore(qint64 toMs)
{
    DbResult d = m_db.execute("DELETE FROM axis_point WHERE timestamp < ?", {toMs});
    if (!d.success) {
        qWarning()<<"删除历史失败"<<d.msg;
    }
    return d.success;
}

bool AxisDao::isChanged(const AxisPoint &point) const
{
    for(const AxisPoint &last : m_last){
        if(last.axisId != point.axisId){
            continue;
        }
        return point.axisFaultCode != last.axisFaultCode
                || point.driverFaultCode != last.driverFaultCode
                || point.homeStatus != last.homeStatus
                || point.negLimitStatus != last.negLimitStatus
                || point.posLimitStatus != last.posLimitStatus
                || point.position != last.position
                || point.speed != last.speed
                || point.followingError != last.followingError;
    }
    return true;
}

AxisPoint AxisDao::turnAxisPoint(const QVariantMap &row)
{
    AxisPoint p;
    p.id = row.value("id").toInt();
    p.axisId  = row.value("axisId").toInt();
    p.timestamp  = row.value("timestamp").toLongLong();
    p.axisFaultCode = row.value("axisFaultCode").toInt();
    p.driverFaultCode = row.value("driverFaultCode").toInt();
    p.negLimitStatus = row.value("negLimitStatus").toInt();
    p.posLimitStatus = row.value("posLimitStatus").toInt();
    p.homeStatus = row.value("homeStatus").toInt();
    p.position = row.value("position").toFloat();
    p.speed = row.value("speed").toFloat();
    p.followingError = row.value("followingError").toFloat();
    return p;
}
