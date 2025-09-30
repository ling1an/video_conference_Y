QT       += core gui
QT += multimedia  # 核心多媒体模块（音频、视频）
QT += multimediawidgets  # 摄像头预览等UI组件（可选，若需要预览）

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    ckernel.cpp \
    logindialog.cpp \
    main.cpp \
    roomdialog.cpp \
    usershow.cpp \
    wechatdialog.cpp
    INCLUDEPATH+= ./netapi
    INCLUDEPATH+=C:/Qt/opencv-release/include/opencv2\
     C:/Qt/opencv-release/include

HEADERS += \
    ckernel.h \
    logindialog.h \
    roomdialog.h \
    usershow.h \
    wechatdialog.h
include(./netapi/netapi.pri)
include(./MD5/md5.pri)
INCLUDEPATH+= ./MD5

include(./Audio/AudioApi/audioapi.pri)
INCLUDEPATH += ./Audio/AudioApi

include(./Audio/videoapi/videoapi.pri)
INCLUDEPATH += ./Audio/videoapi

INCLUDEPATH += ./Audio/AudioApi/speex/include  # 示例路径，需根据实际修改

FORMS += \
    logindialog.ui \
    roomdialog.ui \
    usershow.ui \
    wechatdialog.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resource.qrc
