QT = core

CONFIG += c++17 cmdline

# Packef.h 含 UTF-8 中文注释；未加 /utf-8 时 MSVC 易在含全角括号等处误解析（C4430/C2059）
msvc|win32-msvc* {
    QMAKE_CXXFLAGS += /utf-8
}

# 子目录下的 .cpp 可用 #include "Packef.h"（见 tcpkernel.cpp 首行）
INCLUDEPATH += $$PWD

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
        main.cpp

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

include(./MySQL/mysql.pri)
include(./kernel/kernel.pri)
include(./tcpserver/tcpserver.pri)

HEADERS += \
    Packef.h
