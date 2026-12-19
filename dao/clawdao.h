#ifndef CLAWDAO_H
#define CLAWDAO_H

#include <QObject>
#include <QVariantMap>

#include "basedao.h"
#include "core/devicedata.h"
#include "core/his.h"

class ClawDao : public BaseDao
{
    Q_OBJECT
public:
    explicit ClawDao(QObject *parent = nullptr);

    bool insertClawPoints(const QList<ClawPoint> &points);
    ClawResult queryClawPoints(const QueryParam &param, int page);
    bool deleteBefore(qint64 toMs);

private:
    bool isChanged(const ClawPoint &point) const;
    ClawPoint turnClawPoint(const QVariantMap &row);
    QList<ClawPoint> m_last;
};

#endif // CLAWDAO_H
