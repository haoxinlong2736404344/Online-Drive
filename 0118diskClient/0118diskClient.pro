QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# MSVC 默认按系统代码页解析源码；含中文的 UTF-8 源文件会触发 C2001/C1057，需统一按 UTF-8 编译
msvc|win32-msvc* {
    QMAKE_CXXFLAGS += /utf-8
}

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    login.cpp \
    main.cpp \
    md5.cpp \
    widget.cpp

HEADERS += \
    Pakef.h \
    login.h \
    md5.h \
    widget.h

FORMS += \
    login.ui \
    widget.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

include(./tcpclient/tcpclient.pri)
include(./Kernel/Kernel.pri)

RESOURCES += \
    image.qrc
