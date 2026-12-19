#ifndef DB_H
#define DB_H

#include <QObject>
#include <QString>
#include <QVariantList>
#include <QList>
#include <QSqlDatabase>
#include <QVariantMap>
#include <QMutex>
#include <QSet>

struct DbResult {
    bool success = false;
    QString msg = "";
    QList<QVariantMap> rows;
    qlonglong lastInsertId = 0;
};

class Db : public QObject
{
    Q_OBJECT
public:
    static Db &instance();
    bool open(const QString &dbPath);
    bool close();
    bool isOpen() const;

    DbResult execute(const QString &sql, const QVariantList &binds = {});
    DbResult query(const QString &sql, const QVariantList &binds = {});

    bool beginTransaction();
    bool commit();
    bool rollback();

private:
    explicit Db(QObject *parent = nullptr);
    ~Db();
    bool init();
    QSqlDatabase getReadConnection();

    QMutex m_writeMutex;
    QMutex m_readMutex;
    QSqlDatabase m_writeDb;
    QSet<QString>  m_readConnectionNames;
    bool m_inTransaction = false;
    Qt::HANDLE m_transactionThreadId = nullptr;
};

#endif // DB_H
