creating setup steps

1. run ./scripts/check_requirements.py(should python be installing)

2. after run qmake6 root index directory

3. check this library in .pro file
    SOURCES += app.cpp \
    widget.cpp
    HEADERS +=widget.h

    QT +=widgets
    QT +=gui
    QT +=core
    QT += core5compat