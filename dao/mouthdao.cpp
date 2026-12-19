#include "mouthdao.h"
#include <QDebug>

MouthDao::MouthDao(QObject *parent) : BaseDao(parent)
{
}

bool MouthDao::insertMouthPoints(const QList<MouthPoint> &points)
{
    QList<MouthPoint> changed;
    changed.reserve(points.size());
    for(const MouthPoint &p : points){
        if(isChanged(p)){
            changed.append(p);
        }
    }
    if(changed.isEmpty()){
        return true;
    }

    static const QString sql = "INSERT INTO mouth_point"
            "(mouthId, timestamp, faultCode, sucked, blown, retracted, timeout)"
            " values(?,?,?,?,?,?,?)";
    if(!m_db.beginTransaction()){
        qWarning()<<"开启失败";
        return false;
    }

    for(const MouthPoint &p : changed){
        DbResult r = m_db.execute(sql,{p.mouthId, p.timestamp, p.faultCode,
                                  p.sucked, p.blown, p.retracted, p.timeout});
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

    for(const MouthPoint &p : changed){
        bool found = false;
        for(MouthPoint &last : m_last){
            if (last.mouthId == p.mouthId){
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

MouthResult MouthDao::queryMouthPoints(const QueryParam &param, int page)
{
    MouthResult r;

    DbResult c;
    if(param.deviceId >= 0) {
        c = m_db.query(
            "SELECT COUNT(*) AS cnt FROM mouth_point"
            " WHERE timestamp BETWEEN ? AND ? AND mouthId = ?",
            {param.fromMs, param.toMs, param.deviceId});
    }else{
        c = m_db.query(
            "SELECT COUNT(*) AS cnt FROM mouth_point"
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
            "SELECT * FROM mouth_point"
            " WHERE timestamp BETWEEN ? AND ? AND mouthId = ?"
            " LIMIT ? OFFSET ?",
            {param.fromMs, param.toMs, param.deviceId, kPageSize, (r.page - 1) * kPageSize});
    }else{
        p = m_db.query(
            "SELECT * FROM mouth_point"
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
        r.rows.append(turnMouthPoint(row));
    }

    r.success = true;
    return r;
}

bool MouthDao::deleteBefore(qint64 toMs)
{
    DbResult d = m_db.execute("DELETE FROM mouth_point WHERE timestamp < ?", {toMs});
    if (!d.success) {
        qWarning()<<"删除历史失败"<<d.msg;
    }
    return d.success;
}

bool MouthDao::isChanged(const MouthPoint &point) const
{
    for(const MouthPoint &last : m_last){
        if(last.mouthId != point.mouthId){
            continue;
        }
        return point.faultCode != last.faultCode
                || point.sucked != last.sucked
                || point.blown != last.blown
                || point.retracted != last.retracted
                || point.timeout != last.timeout;
    }
    return true;
}

MouthPoint MouthDao::turnMouthPoint(const QVariantMap &row)
{
    MouthPoint p;
    p.id = row.value("id").toInt();
    p.mouthId = row.value("mouthId").toInt();
    p.timestamp = row.value("timestamp").toLongLong();
    p.faultCode = row.value("faultCode").toInt();
    p.sucked = row.value("sucked").toInt();
    p.blown = row.value("blown").toInt();
    p.retracted = row.value("retracted").toInt();
    p.timeout = row.value("timeout").toInt();
    return p;
}
