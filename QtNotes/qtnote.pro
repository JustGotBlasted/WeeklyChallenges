TEMPLATE = app
TARGET = bin/QtNotes

QT += widgets core gui

INCLUDEPATH += include
SOURCES += $$files(src/*.cpp)
HEADERS += $$files(include/*.h)
