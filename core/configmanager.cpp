#include "configmanager.h"
#include <QDir>
#include <QFile>
#include <QCoreApplication>
#include <QFileInfo>
#include <QDebug>

ConfigManager &ConfigManager::instance()
{
    static ConfigManager cfg;
    return cfg;
}

QString ConfigManager::filePath() const
{
    return m_path;
}

ConfigManager::ConfigManager(QObject *parent) : QObject(parent)
{
    m_path=(QDir(QCoreApplication::applicationDirPath()).filePath("config/config.ini"));
    m_settings = new QSettings(m_path, QSettings::IniFormat);
}


QString ConfigManager::getString(const QString &section, const QString &key) const
{
    QMutexLocker locker(&m_mutex);
    return m_settings->value(section + "/" + key).toString();
}

int ConfigManager::getInt(const QString &section, const QString &key) const
{
    QMutexLocker locker(&m_mutex);
    return m_settings->value(section + "/" + key).toInt();
}

void ConfigManager::setString(const QString &section, const QString &key, const QString &value)
{
    QMutexLocker locker(&m_mutex);
    m_settings->setValue(section + "/" + key, value);
}

void ConfigManager::setInt(const QString &section, const QString &key, int value)
{
    QMutexLocker locker(&m_mutex);
    m_settings->setValue(section + "/" + key, value);
}

bool ConfigManager::load()
{
    QMutexLocker locker(&m_mutex);
    if(!QFile::exists(m_path)){
        return false;
    }
    m_settings->sync();
    return m_settings->status() == QSettings::NoError;
}

bool ConfigManager::save()
{
    {
    QMutexLocker locker(&m_mutex);
    QDir().mkpath(QFileInfo(m_path).absolutePath());
    m_settings->sync();
    }
    emit changed();
    return m_settings->status() == QSettings::NoError;
}


