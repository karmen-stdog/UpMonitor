#include "db.h"
#include <QDir>
#include <QFileInfo>
#include <QFile>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QThread>
#include <QDebug>

Db::Db(QObject *parent) : QObject(parent)
{

}

Db::~Db()
{
    close();
}

Db &Db::instance()
{
    static Db db;
    return db;
}

bool Db::open(const QString &dbPath)
{
    if(m_writeDb.isOpen()){
        return true;
    }
    QDir().mkpath(QFileInfo(dbPath).absolutePath());

    m_writeDb = QSqlDatabase::addDatabase("QSQLITE", "monitor_write");
    m_writeDb.setDatabaseName(dbPath);

    if(!m_writeDb.open()){
        qWarning() << "打开数据库失败:" << m_writeDb.lastError().text();
        return false;
    }
    QSqlQuery q(m_writeDb);
    q.exec("PRAGMA journal_mode = WAL");
    q.exec("PRAGMA synchronous = NORMAL");
    q.exec("PRAGMA foreign_keys = ON");

    if(!init()){
        close();
        return false;
    }
    return true;
}

bool Db::close()
{
    for(const QString &name : m_readConnectionNames){
        {
            QSqlDatabase db = QSqlDatabase::database(name, false);
            if (db.isOpen()) {
                db.close();
            }
        }
        QSqlDatabase::removeDatabase(name);
    }

    m_readConnectionNames.clear();
    QMutexLocker locker(&m_writeMutex);
    if(m_writeDb.isValid()) {
        if(m_writeDb.isOpen()){
            m_writeDb.close();
        }
        m_writeDb = QSqlDatabase();
        QSqlDatabase::removeDatabase("monitor_write");
    }

    return true;
}

bool Db::isOpen() const
{
    return m_writeDb.isOpen();
}



DbResult Db::execute(const QString &sql, const QVariantList &binds)
{
    DbResult r;
    QMutexLocker locker(&m_writeMutex);
    if(!m_writeDb.isOpen()){
        r.msg = "未打开";
        return r;
    }

    QSqlQuery q(m_writeDb);
    if(!q.prepare(sql)){
        r.msg = q.lastError().text();
        return r;
    }
    for(const QVariant &b : binds){
        q.addBindValue(b);
    }
    if(!q.exec()){
        r.msg = q.lastError().text();
        return r;
    }
    r.lastInsertId = q.lastInsertId().toLongLong();
    r.success = true;
    return r;
}

DbResult Db::query(const QString &sql, const QVariantList &binds)
{
    DbResult r;
    QSqlDatabase db = getReadConnection();
    if (!db.isOpen()) {
        r.msg = "读连接不可用";
        return r;
    }

    QSqlQuery q(db);
    q.prepare(sql);
    for (const QVariant &b : binds) {
        q.addBindValue(b);
    }
    if(!q.exec()){
        r.msg = q.lastError().text();
        return r;
    }

    const QSqlRecord rec = q.record();
    while(q.next()){
        QVariantMap row;
        for(int i=0; i<rec.count(); i++) {
            row.insert(rec.fieldName(i), q.value(i));
        }
        r.rows.append(row);
    }
    r.success = true;
    return r;
}

QSqlDatabase Db::getReadConnection()
{
    const QString name = "monitor_read_" +
            QString::number(reinterpret_cast<quintptr>(QThread::currentThreadId()), 16);

    if(m_readConnectionNames.contains(name)){
        return QSqlDatabase::database(name);
    }

    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", name);
    db.setDatabaseName(m_writeDb.databaseName());
    if(!db.open()){
        QSqlDatabase::removeDatabase(name);
        return QSqlDatabase();
    }
    QSqlQuery(db).exec("PRAGMA journal_mode = WAL");

    {
        QMutexLocker locker(&m_readMutex);
        m_readConnectionNames.insert(name);
    }
    return QSqlDatabase::database(name);
}



bool Db::beginTransaction()
{
    QMutexLocker locker(&m_writeMutex);
    if(m_inTransaction){
        return false;
    }
    if(!m_writeDb.transaction()){
        return false;
    }
    m_inTransaction = true;
    m_transactionThreadId = QThread::currentThreadId();
    return true;
}

bool Db::commit()
{
    QMutexLocker locker(&m_writeMutex);
    if(!m_inTransaction || m_transactionThreadId != QThread::currentThreadId()){
        return false;
    }
    bool ok = m_writeDb.commit();
    m_inTransaction = false;
    m_transactionThreadId = nullptr;
    return ok;
}

bool Db::rollback()
{
    QMutexLocker locker(&m_writeMutex);
    if(!m_inTransaction ||m_transactionThreadId != QThread::currentThreadId()){
        return false;
    }
    bool ok = m_writeDb.rollback();
    m_inTransaction = false;
    m_transactionThreadId = nullptr;
    return ok;
}

bool Db::init()
{
    DbResult r = query("select version from monitor_version");
    if(r.success){
        return true;
    }
    QFile f(":/sql/schema.sql");
    if(!f.open(QIODevice::ReadOnly | QIODevice::Text)){
        return false;
    }
    const QString content = QString::fromUtf8(f.readAll());
    f.close();

    if(!beginTransaction()){
        return false;
    }

    const QStringList stmts = content.split(";", QString::SkipEmptyParts);
    for(const QString &stmt : stmts){
        const QString sql = stmt.trimmed();
        if(sql.isEmpty() || sql.startsWith("--")) {
            continue;
        }

        DbResult q = execute(sql);
        if(!q.success){
            qWarning() << "建表失败:" << q.msg;
            rollback();
            return false;
        }
    }

    if(!commit()) {
        return false;
    }
    return true;
}

