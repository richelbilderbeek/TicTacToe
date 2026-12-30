#ifndef QTTICTACTOEBOARD_H
#define QTTICTACTOEBOARD_H

#include <array>
#include <random>

#include <QTimer>
#include <QWidget>

#include "tictactoegame.h"
#include "tictactoeplayer.h"

/// Shows the board. A human clicks on it to do a move, a computer thinks first
class QtTicTacToeBoard : public QWidget
{
  Q_OBJECT

public:
  explicit QtTicTacToeBoard(QWidget * parent = nullptr);

  const TicTacToeGame& get_game() const { return m_game; }

  /// Start a new game. The first player is the cross
  void start(const std::array<PlayerType, 2>& players);

  /// Stop the game, so that the computer does no moves anymore
  void stop() { m_timer.stop(); }

signals:
  /// The game has ended, with a winner or a draw
  void game_ended();

protected:
  void mousePressEvent(QMouseEvent * event) override;
  void paintEvent(QPaintEvent * event) override;

private:
  TicTacToeGame m_game;
  std::array<PlayerType, 2> m_players;
  std::mt19937 m_rng;

  /// The time that the computer thinks
  QTimer m_timer;

  void do_computer_move();
  void do_move(const Move& move);
  PlayerType get_current_player_type() const;

  /// If it is the turn of the computer, let it think
  void prepare_turn();
};

#endif // QTTICTACTOEBOARD_H
