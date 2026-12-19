#ifndef BASEDAO_H
#define BASEDAO_H

#include <QObject>
#include "core/db.h"

class BaseDao : public QObject
{
    Q_OBJECT
public:
    explicit BaseDao(QObject *parent = nullptr);
    virtual ~BaseDao() = default;
    static const int kPageSize = 20;

protected:
    Db &m_db;
};

#endif // BASEDAO_H
