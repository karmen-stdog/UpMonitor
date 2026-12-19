#include "logger.h"

Logger &Logger::instance()
{
    static Logger instance;
    return instance;
}

Logger::Logger(QObject *parent):QObject(parent)
{
}

namespace {
constexpr int kQueueSize = 8192;
constexpr int kMaxFileSize = 10*1024*1024;
constexpr int kMaxFiles = 3;
constexpr int kFlushSecond = 3;

spdlog::level::level_enum fromQT(QtMsgType type){
    switch (type) {
    case QtDebugMsg:    return spdlog::level::debug;
    case QtInfoMsg:     return spdlog::level::info;
    case QtWarningMsg:  return spdlog::level::warn;
    case QtCriticalMsg: return spdlog::level::err;
    case QtFatalMsg:    return spdlog::level::critical;
    }
    return spdlog::level::info;
}
}

bool Logger::init(const QString &logFilePath)
{
    if(m_logger){
        return true;
    }
    QDir dir;
    QString path = QFileInfo(logFilePath).absolutePath();
    if(!dir.exists(path)){
        dir.mkpath(path);
    }

    spdlog::init_thread_pool(kQueueSize,1);
    auto fileSink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(
                logFilePath.toStdString(),kMaxFileSize,kMaxFiles
                );
    auto consoleSink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
    m_logger = std::make_shared<spdlog::async_logger>(
                "app",
                spdlog::sinks_init_list{fileSink, consoleSink},
                spdlog::thread_pool(),
                spdlog::async_overflow_policy::block
                );

#ifdef QT_DEBUG
    m_logger->set_level(spdlog::level::debug);
#else
    m_logger->set_level(spdlog::level::info);
#endif

    m_logger->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%^%l%$] %v");
    m_logger->flush_on(spdlog::level::err);
    spdlog::set_default_logger(m_logger);
    spdlog::flush_every(std::chrono::seconds(kFlushSecond));
    qInstallMessageHandler(messageHandler);
    // 退出前自动结束
    connect(qApp, &QCoreApplication::aboutToQuit, this, &Logger::cleanup);
    return true;
}

void Logger::messageHandler(QtMsgType type, const QMessageLogContext &ctx, const QString &msg)
{
    Logger &self = Logger::instance();
    if(!self.m_logger){
        return;
    }
    const spdlog::source_loc loc = ctx.file
            ? spdlog::source_loc{ctx.file,ctx.line,ctx.function}
            : spdlog::source_loc{};
    self.m_logger->log(loc, fromQT(type), "{}", msg.toUtf8().toStdString());
    if(type == QtFatalMsg){
        self.m_logger->flush();
        abort();
    }
}

void Logger::cleanup()
{
    if(!m_logger){
        return;
    }
    qInstallMessageHandler(nullptr);
    m_logger->flush();
    spdlog::shutdown();
    m_logger.reset();
}
