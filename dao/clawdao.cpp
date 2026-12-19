#include "clawdao.h"
#include <QDebug>

ClawDao::ClawDao(QObject *parent) : BaseDao(parent)
{
}

bool ClawDao::insertClawPoints(const QList<ClawPoint> &points)
{
    QList<ClawPoint> changed;
    changed.reserve(points.size());
    for(const ClawPoint &p : points){
        if(isChanged(p)){
            changed.append(p);
        }
    }
    if(changed.isEmpty()){
        return true;
    }

    static const QString sql = "INSERT INTO claw_point"
            "(clawId, timestamp, faultCode, initialized, clamped, released)"
            " values(?,?,?,?,?,?)";
    if(!m_db.beginTransaction()){
        qWarning()<<"开启失败";
        return false;
    }

    for(const ClawPoint &p : changed){
        DbResult r = m_db.execute(sql,{p.clawId, p.timestamp, p.faultCode,
                                  p.initialized, p.clamped, p.released});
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

    for(const ClawPoint &p : changed){
        bool found = false;
        for(ClawPoint &last : m_last){
            if (last.clawId == p.clawId){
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

ClawResult ClawDao::queryClawPoints(const QueryParam &param, int page)
{
    ClawResult r;

    DbResult c;
    if(param.deviceId >= 0) {
        c = m_db.query(
            "SELECT COUNT(*) AS cnt FROM claw_point"
            " WHERE timestamp BETWEEN ? AND ? AND clawId = ?",
            {param.fromMs, param.toMs, param.deviceId});
    }else{
        c = m_db.query(
            "SELECT COUNT(*) AS cnt FROM claw_point"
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
            "SELECT * FROM claw_point"
            " WHERE timestamp BETWEEN ? AND ? AND clawId = ?"
            " LIMIT ? OFFSET ?",
            {param.fromMs, param.toMs, param.deviceId, kPageSize, (r.page - 1) * kPageSize});
    }else{
        p = m_db.query(
            "SELECT * FROM claw_point"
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
        r.rows.append(turnClawPoint(row));
    }

    r.success = true;
    return r;
}

bool ClawDao::deleteBefore(qint64 toMs)
{
    DbResult d = m_db.execute("DELETE FROM claw_point WHERE timestamp < ?", {toMs});
    if (!d.success) {
        qWarning()<<"删除历史失败"<<d.msg;
    }
    return d.success;
}

bool ClawDao::isChanged(const ClawPoint &point) const
{
    for(const ClawPoint &last : m_last){
        if(last.clawId != point.clawId){
            continue;
        }
        return point.faultCode != last.faultCode
                || point.initialized != last.initialized
                || point.clamped != last.clamped
                || point.released != last.released;
    }
    return true;
}

ClawPoint ClawDao::turnClawPoint(const QVariantMap &row)
{
    ClawPoint p;
    p.id = row.value("id").toInt();
    p.clawId = row.value("clawId").toInt();
    p.timestamp = row.value("timestamp").toLongLong();
    p.faultCode = row.value("faultCode").toInt();
    p.initialized = row.value("initialized").toInt();
    p.clamped = row.value("clamped").toInt();
    p.released = row.value("released").toInt();
    return p;
}
