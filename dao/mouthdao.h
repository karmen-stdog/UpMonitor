#ifndef MOUTHDAO_H
#define MOUTHDAO_H

#include <QObject>
#include <QVariantMap>

#include "basedao.h"
#include "core/devicedata.h"
#include "core/his.h"

class MouthDao : public BaseDao
{
    Q_OBJECT
public:
    explicit MouthDao(QObject *parent = nullptr);

    bool insertMouthPoints(const QList<MouthPoint> &points);
    MouthResult queryMouthPoints(const QueryParam &param, int page);
    bool deleteBefore(qint64 toMs);

private:
    bool isChanged(const MouthPoint &point) const;
    MouthPoint turnMouthPoint(const QVariantMap &row);
    QList<MouthPoint> m_last;
};

#endif // MOUTHDAO_H
