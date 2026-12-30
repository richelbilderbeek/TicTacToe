# Build

Tic-Tac-Toe is programmed in C++17 and [Qt 6](https://www.qt.io).

On Debian or Ubuntu:

```bash
sudo apt install build-essential qt6-base-dev
qmake6 TicTacToe.pro
make
./tictactoe
```

To build and run the tests:

```bash
qmake6 tictactoe_test.pro
make
./tictactoe_test
```

To build the Debian package:

```bash
sudo apt install build-essential debhelper qt6-base-dev
dpkg-buildpackage --build=binary --no-sign
```

To work on the game in Qt Creator, open `TicTacToe.pro`.

See the workflow `.github/workflows/build_game.yaml`
for how the browser and Windows versions are built.
