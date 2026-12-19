#ifndef LOGGER_H
#define LOGGER_H

#include <QObject>
#include <QString>
#include <memory>
#include <QFileInfo>
#include <QDir>
#include <QCoreApplication>
#include <spdlog/async.h>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/sinks/rotating_file_sink.h>

class Logger : public QObject
{
    Q_OBJECT

public:
    static Logger &instance();
    bool init(const QString &logFilePath = "logs/app.log");
    void cleanup();

private:
    explicit Logger(QObject *parent=nullptr);
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    static void messageHandler(QtMsgType type, const QMessageLogContext &ctx, const QString &msg);
    std::shared_ptr<spdlog::logger> m_logger;
};

#endif // LOGGER_H
