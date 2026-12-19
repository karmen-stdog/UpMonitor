#include "basedao.h"

BaseDao::BaseDao(QObject *parent) : QObject(parent)
  ,m_db(Db::instance())
{
}

