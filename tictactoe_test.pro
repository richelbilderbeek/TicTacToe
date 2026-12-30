# The tests of Tic-Tac-Toe. Run with: ./tictactoe_test

lessThan(QT_MAJOR_VERSION, 6): error("Tic-Tac-Toe needs Qt 6")

QT += core gui widgets
CONFIG += c++17

TARGET = tictactoe_test
TEMPLATE = app

!wasm:!msvc {
  QMAKE_CXXFLAGS += -Wall -Wextra -Wshadow -Wnon-virtual-dtor -pedantic -Werror
}

SOURCES += \
    tictactoe_test.cpp \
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

QT += testlib
CONFIG += console
CONFIG -= app_bundle
