#ifndef CONFIGMANAGER_H
#define CONFIGMANAGER_H

#include <QObject>
#include <QString>
#include <QSettings>
#include <QMutex>

class ConfigManager : public QObject
{
    Q_OBJECT

public:
    static ConfigManager &instance();

    QString getString(const QString &section, const QString &key) const;
    int getInt(const QString &section, const QString &key) const;

    void setString(const QString &section, const QString &key, const QString &value);
    void setInt(const QString &section, const QString &key, int value);

    bool load();
    bool save();
    QString filePath() const;

signals:
    void changed();

private:
    explicit ConfigManager(QObject *parent=nullptr);

    QString m_path;
    QSettings *m_settings;
    mutable QMutex m_mutex;
};

#endif // CONFIGMANAGER_H
