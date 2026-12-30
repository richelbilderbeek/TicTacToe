# Tic-Tac-Toe

Tic-Tac-Toe is the classic game tic-tac-toe,
for two, one or zero players,
and one of [Richèl Bilderbeek's games](https://richelbilderbeek.github.io/games).

![Tic-Tac-Toe, version 2.0](screenshots/TicTacToe_2_0.png)

- [Play it in your browser](play.md)
  or at [itch.io](https://richelbilderbeek.itch.io/tictactoe)
- [Download the Windows version](https://richelbilderbeek.github.io/TicTacToe/tictactoe_windows.zip): unzip it and run `tictactoe.exe`
- [Download the Debian package](https://richelbilderbeek.github.io/TicTacToe/tictactoe.deb), for Debian 13 and Ubuntu 24.04 or newer:
  see [how to install it](#install-on-debian-and-ubuntu)
- [Build the game](build.md)

## How to play

The goal is to get three crosses or circles in a row:
horizontally, vertically or diagonally.

Click on an empty square to put a cross or circle there.
Press Escape to go back to the menu.

In the menu, click on who plays the cross and the circle:

Player |What it does
-------|--------------------------------------------------------------------
Human  |Any move he/she wants
Easy   |Does not want to win, but prevents the other from winning
Medium |Does any move
Hard   |Wins when it can. Else, it prevents the other from winning

## Install on Debian and Ubuntu

Download and install the package:

```bash
wget https://richelbilderbeek.github.io/TicTacToe/tictactoe.deb
sudo apt install ./tictactoe.deb
```

Then start Tic-Tac-Toe from the menu, or run `tictactoe`.
To remove it again, run `sudo apt remove tic-tac-toe`.
