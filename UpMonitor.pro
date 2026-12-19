#-------------------------------------------------
#
# Project created by QtCreator 2026-09-13T21:40:40
#
#-------------------------------------------------

QT       += core gui svg printsupport sql
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = UpMonitor
TEMPLATE = app

# The following define makes your compiler emit warnings if you use
# any feature of Qt which has been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

CONFIG += c++11

include($$PWD/3rdparty/spdlog/spdlog.pri)
include($$PWD/3rdparty/qcustomplot-source/qcustomplot.pri)
include($$PWD/3rdparty/libmodbus/libmodbus.pri)


SOURCES += \
    ui/pages/monitorpage/monitorpage.cpp \
    ui/pages/parampage/parampage.cpp \
    ui/pages/alarmpage/alarmpage.cpp \
    ui/pages/querypage/querypage.cpp \
    ui/pages/settingpage/settingpage.cpp \
        main.cpp \
        ui/mainwidget.cpp \
    ui/common/topbarwidget.cpp \
    ui/common/sidebarwidget.cpp \
    core/configmanager.cpp \
    core/logger.cpp \
    ui/common/navitemwidget.cpp \
    ui/pages/monitorpage/sumcard/sumcardwidget.cpp \
    workers/collectworker.cpp \
    datamanager/datamanager.cpp \
    ui/pages/monitorpage/summarywidget.cpp \
    model/axistablemodel.cpp \
    ui/pages/monitorpage/axiswidget.cpp \
    ui/pages/monitorpage/camerawidget.cpp \
    ui/pages/monitorpage/axistableview.cpp \
    ui/pages/monitorpage/axisplot.cpp \
    ui/pages/monitorpage/axisdetail.cpp \
    ui/pages/monitorpage/axisinfo.cpp \
    ui/pages/monitorpage/clawwidget.cpp \
    ui/pages/monitorpage/mouthwidget.cpp \
    modbustcpclient/modbustcpclient.cpp \
    ui/pages/settingpage/settingcardwidget.cpp \
    core/db.cpp \
    workers/dbworker.cpp \
    dao/basedao.cpp \
    dao/axisdao.cpp \
    ui/pages/querypage/queryaxis/axishiswidget.cpp \
    ui/pages/querypage/pagerwidget.cpp \
    ui/pages/querypage/queryaxis/axishistable.cpp \
    model/axishistablemodel.cpp \
    ui/pages/querypage/querycamera/camerahiswidget.cpp \
    ui/pages/querypage/queryclaw/clawhiswidget.cpp \
    ui/pages/querypage/querymouth/mouthhiswidget.cpp \
    ui/pages/querypage/querycamera/camerahistable.cpp \
    model/camerahistablemodel.cpp \
    model/clawhistablemodel.cpp \
    model/mouthhistablemodel.cpp \
    ui/pages/querypage/queryclaw/clawhistable.cpp \
    ui/pages/querypage/querymouth/mouthhistable.cpp \
    dao/cameradao.cpp \
    dao/clawdao.cpp \
    dao/mouthdao.cpp

HEADERS += \
    ui/pages/monitorpage/monitorpage.h \
    ui/pages/parampage/parampage.h \
    ui/pages/alarmpage/alarmpage.h \
    ui/pages/querypage/querypage.h \
    ui/pages/settingpage/settingpage.h \
        ui/mainwidget.h \
    ui/common/topbarwidget.h \
    ui/common/sidebarwidget.h \
    core/configmanager.h \
    core/logger.h \
    ui/common/navitemwidget.h \
    ui/pages/monitorpage/sumcard/sumcardwidget.h \
    workers/collectworker.h \
    core/devicedata.h \
    datamanager/datamanager.h \
    ui/pages/monitorpage/summarywidget.h \
    model/axistablemodel.h \
    ui/pages/monitorpage/axiswidget.h \
    ui/pages/monitorpage/camerawidget.h \
    ui/pages/monitorpage/axistableview.h \
    ui/pages/monitorpage/axisplot.h \
    ui/pages/monitorpage/axisdetail.h \
    ui/pages/monitorpage/axisinfo.h \
    ui/pages/monitorpage/clawwidget.h \
    ui/pages/monitorpage/mouthwidget.h \
    modbustcpclient/modbustcpclient.h \
    ui/pages/settingpage/settingcardwidget.h \
    core/db.h \
    workers/dbworker.h \
    dao/basedao.h \
    dao/axisdao.h \
    core/his.h \
    ui/pages/querypage/queryaxis/axishiswidget.h \
    ui/pages/querypage/pagerwidget.h \
    ui/pages/querypage/queryaxis/axishistable.h \
    model/axishistablemodel.h \
    ui/pages/querypage/querycamera/camerahiswidget.h \
    ui/pages/querypage/queryclaw/clawhiswidget.h \
    ui/pages/querypage/querymouth/mouthhiswidget.h \
    ui/pages/querypage/querycamera/camerahistable.h \
    model/camerahistablemodel.h \
    model/clawhistablemodel.h \
    model/mouthhistablemodel.h \
    ui/pages/querypage/queryclaw/clawhistable.h \
    ui/pages/querypage/querymouth/mouthhistable.h \
    dao/cameradao.h \
    dao/clawdao.h \
    dao/mouthdao.h

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += resource.qrc

DISTFILES += \
    config/config.ini

QMAKE_POST_LINK += $$quote(mkdir -p $$OUT_PWD/config && \
                           cp -f $$PWD/config/config.ini $$OUT_PWD/config/config.ini)
