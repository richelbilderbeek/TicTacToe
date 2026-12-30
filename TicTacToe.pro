# The game Tic-Tac-Toe

lessThan(QT_MAJOR_VERSION, 6): error("Tic-Tac-Toe needs Qt 6")

QT += core gui widgets
CONFIG += c++17

TARGET = tictactoe
TEMPLATE = app

!wasm:!msvc {
  QMAKE_CXXFLAGS += -Wall -Wextra -Wshadow -Wnon-virtual-dtor -pedantic -Werror
}

SOURCES += \
    main.cpp \
    qttictactoeboard.cpp \
    qttictactoewindow.cpp \
    tictactoegame.cpp \
    tictactoeplayer.cpp

HEADERS += \
    qttictactoeboard.h \
    qttictactoewindow.h \
    tictactoegame.h \
    tictactoeplayer.h

RESOURCES += TicTacToe.qrc
