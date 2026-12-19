#ifndef AXISDAO_H
#define AXISDAO_H

#include <QObject>
#include "basedao.h"
#include "core/devicedata.h"
#include "core/his.h"
#include <QVariantMap>

class AxisDao : public BaseDao
{
    Q_OBJECT
public:
    explicit AxisDao(QObject *parent = nullptr);

    bool insertAxisPoints(const QList<AxisPoint> &points);
    AxisResult queryAxisPoints(const QueryParam &param, int page);
    bool deleteBefore(qint64 toMs);

private:
    bool isChanged(const AxisPoint &point) const;
    AxisPoint turnAxisPoint(const QVariantMap &row);
    QList<AxisPoint> m_last;
};

#endif // AXISDAO_H
