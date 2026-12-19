LIBMODBUS_ROOT = $$PWD

INCLUDEPATH += $$LIBMODBUS_ROOT/src
INCLUDEPATH += $$LIBMODBUS_ROOT
DEPENDPATH += $$LIBMODBUS_ROOT/src

# 只加入TCP必需源码，舍弃RTU
SOURCES += \
    $$LIBMODBUS_ROOT/src/modbus.c \
    $$LIBMODBUS_ROOT/src/modbus-tcp.c \
    $$LIBMODBUS_ROOT/src/modbus-data.c

HEADERS += \
    $$LIBMODBUS_ROOT/src/modbus.h \
    $$LIBMODBUS_ROOT/src/modbus-private.h \
    $$LIBMODBUS_ROOT/src/modbus-tcp.h

# Linux 下必要宏定义（Ubuntu18）
unix {
    DEFINES += _POSIX_C_SOURCE=200809L
    # TCP依赖socket，链接libc
    LIBS += -lpthread
}
