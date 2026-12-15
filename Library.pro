QT += widgets sql

CONFIG += c++17
TEMPLATE = app
TARGET = code

SOURCES += \
    main.cpp \
    window.cpp \
    db.cpp

HEADERS += \
    window.h \
    db.h \
    book.h \
    reader.h \
    author.h \
    genre.h \
    loan.h
