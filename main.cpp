#include "ui/mainwidget.h"
#include <QApplication>
#include "core/logger.h"
#include "core/configmanager.h"
#include <QFile>
#include "core/db.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    Logger::instance().init();
    ConfigManager::instance().load();
    QFile qss(":/resource/style.qss");
    if(qss.open(QIODevice::ReadOnly | QIODevice::Text)){
        a.setStyleSheet(QString::fromUtf8(qss.readAll()));
    }

    const QString dbPath = QCoreApplication::applicationDirPath() + "/db/upmonitor.db";
    Db::instance().open(dbPath);

    QObject::connect(qApp, &QCoreApplication::aboutToQuit, [](){
        Db::instance().close();
    });

    MainWidget w;
    w.show();

    return a.exec();
}
