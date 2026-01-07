QT += core gui
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17
CONFIG += console

# 源文件
SOURCES += \
    main.cpp \
    mainwindow.cpp \
    citygraph.cpp \
    tspsolver.cpp \          # 确保这一行存在
    citygraphview.cpp

# 头文件
HEADERS += \
    mainwindow.h \
    citygraph.h \
    tspsolver.h \            # 确保这一行存在
    citygraphview.h

# UI文件
FORMS += \
    mainwindow.ui

# 数据文件
DISTFILES += \
    vlsi_tsp/vlsi/*.tsp

# 编译输出目录
DESTDIR = $$PWD/bin
OBJECTS_DIR = $$PWD/obj
MOC_DIR = $$PWD/moc
RCC_DIR = $$PWD/rcc
UI_DIR = $$PWD/ui

# 禁用某些警告
QMAKE_CXXFLAGS += -Wno-unused-parameter
