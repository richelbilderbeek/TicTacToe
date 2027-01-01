<!-- markdownlint-disable MD013 --><!-- Tables cannot be split up over lines, hence will break 80 characters per line -->

# Requirements

These are the requirements of Tic-Tac-Toe.
The status of a requirement is 'Done' or 'To do'.
Its proof links to the proof that it is done, or to its GitHub issue.

## 1. Requirements

The requirements of these requirements.

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R1.1 | All requirements are kept in `docs/requirements.md`, in a table for each section | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L165) |
| R1.1.1 | A table of requirements has the columns 'ID' (such as `R1.1`), 'Requirement' (its text), 'Status' and 'Proof' | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L173) |
| R1.1.2 | The status of a requirement is 'Done' or 'To do' | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L182) |
| R1.1.3 | The 'Proof' column links to one or more pieces of proof that the requirement is done: a test in the code, a screenshot or a GitHub issue that has been closed with success | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L191) |
| R1.1.4 | The pieces of proof are numbered, e.g. '1, 2, 3' | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L205) |
| R1.1.5 | The proof for a requirement with the 'To do' status always links to a GitHub issue | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L218) |
| R1.2 | Each requirement has a number, `Ra.b`, where `a` is its section and `b` its place in the section (and `Ra.b.c` for a part of a requirement) | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L227) |
| R1.2.1 | Each requirement that is done, and can be tested by code, is tested by one minimal test, of which the documentation says which requirement it tests, such as `/// Tests R1.2: ...` | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L237) |
| R1.3 | The section headings are numbered successively, starting at 1, such as '1. Requirements'. The requirements of a section start with the number of their section, such as `R1.`, and are numbered successively, as are their parts | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L252) |
| R1.4 | When a requirement mentions another section, such as [the screen](#4-screen) or [the website](#8-website), it links to that section | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L277) |

## 2. Game

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R2.1 | Tic-Tac-Toe is the classic game tic-tac-toe, for two, one or zero players | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L303) |
| R2.2 | The goal is to get three crosses or circles in a row: horizontally, vertically or diagonally | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L309) |
| R2.3 | The game is played by clicking with the mouse | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L337) |
| R2.4 | The goal of the game is to be simple and fun and not too serious | Done | [1](screenshots/TicTacToe_2_0.png) |

## 3. Rules

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R3.1 | The game starts with an empty board of 3 x 3 squares | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L352) |
| R3.2 | The players take turns in putting their cross or circle on an empty square. The cross starts | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L361) |
| R3.3 | The player that gets three in a row wins, which ends the game | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L382) |
| R3.4 | The game ends in a draw when the board is full and nobody has three in a row | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L401) |
| R3.5 | An easy computer does not want to win, but prevents the other from winning | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L410) |
| R3.6 | A medium computer does any move | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L421) |
| R3.7 | A hard computer wins when it can. Else, it prevents the other from winning | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L429) |
| R3.8 | A computer thinks for one second | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L441) |

## 4. Screen

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R4.1 | The game starts with a menu that has the buttons 'Start', 'About' and 'Quit' | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L457), [2](screenshots/TicTacToeMenu_2_0.png) |
| R4.2 | In the menu, one can click on who plays the cross and the circle: a human or a computer that is easy, medium or hard | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L471), [2](screenshots/TicTacToeMenu_2_0.png) |
| R4.3 | The board looks like it is drawn by hand with a black marker on white paper | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L498), [2](screenshots/TicTacToe_2_0.png) |
| R4.4 | The board scales to the size of the window | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L523) |
| R4.5 | At the end, the game shows who has won or that it is a draw. Then, one can play again or go back to the menu | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L537), [2](screenshots/TicTacToeWinner_2_0.png) |
| R4.6 | Pressing Escape goes back to the menu | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L565) |
| R4.7 | 'About' shows the version of the game, its history and its license | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L580), [2](screenshots/TicTacToeAbout_2_0.png) |

## 5. Technical

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R5.1 | The code is at <https://github.com/richelbilderbeek/TicTacToe> | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L596) |
| R5.2 | Written in C++17 | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L602) |
| R5.3 | The game uses Qt 6 | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L608) |
| R5.4 | The game is free software, with the GPL 3.0 license | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L615) |
| R5.5 | Tic-Tac-Toe has a 100% code coverage | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L622) |
| R5.6 | Each requirement that can be tested by code, must be tested by code. Such requirements provide proof by a direct link to the test with which the requirement is tested | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L641) |

## 6. Platforms and release

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R6.1 | The game is cross-platform: it runs on Linux and Windows | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L655) |
| R6.2 | The Windows version can be downloaded and runs without installing Qt | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L662) |
| R6.3 | The game can be played in a web browser | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L669) |
| R6.4 | The game can be played on [itch.io](https://richelbilderbeek.itch.io/tictactoe) | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L676) |
| R6.5 | Every change to the game is uploaded to itch.io automatically | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L682) |
| R6.6 | The game can be downloaded as a Debian package, for Debian 13 and Ubuntu 24.04 or newer | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L689) |

## 7. Continuous integration

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R7.1 | A CI script checks that the game builds and that its tests pass | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L697) |
| R7.2 | A CI script checks that the code coverage is 100% | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L704) |
| R7.3 | A CI script checks that the desktop versions start and keep running | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L710) |
| R7.4 | A CI script checks that the browser version works, by playing it in a browser | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L716) |
| R7.5 | A CI script checks the style of all Markdown files | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L722) |
| R7.6 | A CI script checks the spelling of all Markdown files | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L728) |
| R7.7 | A CI script checks for broken links | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L734) |
| R7.8 | A CI script checks that the Debian package installs, runs and uninstalls on clean Debian and Ubuntu systems | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L740) |
| R7.9 | The game's code coverage is displayed as a badge in the root `README.md` file | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L751) |

## 8. Website

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R8.1 | There is a Zensical website about the game, that is updated by a CI script | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L759) |
| R8.2 | The 'Play' page has the game, playable in the browser | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L766) |
| R8.3 | The 'Devlog' page has the posts of the devlog on itch.io, newest first | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L773) |
| R8.4 | The visitors of each page are counted with GoatCounter, without using cookies | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L781) |
| R8.5 | The website has a page called 'Screenshots', which shows screenshots of new features in later releases | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L788), [2](screenshots/TicTacToe_2_0.png) |
| R8.6 | The website of the game matches the theme of the game and uses in-game sprites as elements of that theme | Done | [1](https://github.com/richelbilderbeek/TicTacToe/blob/main/tictactoe_test.cpp#L805), [2](screenshots/website.png) |
| R8.7 | Upon a new release, the devlog post is posted to LinkedIn | To do | [1](https://github.com/richelbilderbeek/TicTacToe/issues/3) |

<!-- markdownlint-enable MD013 -->
