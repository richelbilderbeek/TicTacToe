#ifndef TICTACTOEGAME_H
#define TICTACTOEGAME_H

#include <array>
#include <vector>

/// What is on a square. The cross is the first player, the circle the second
enum class Square { empty, cross, circle };

/// Who has won
enum class Winner { none, cross, circle, draw };

/// A place on the board, where (0, 0) is the top-left
struct Move
{
  int x;
  int y;
};

/// The rules of tic-tac-toe
class TicTacToeGame
{
public:
  TicTacToeGame();

  /// Is this square empty and is the game still going on?
  bool can_do_move(const Move& move) const;

  /// Put a cross or circle on the board, after which the other player has the turn
  void do_move(const Move& move);

  /// Whose turn is it? Square::cross or Square::circle
  Square get_current_player() const;

  /// All moves that can be done
  std::vector<Move> get_moves() const;

  Square get_square(const Move& move) const;
  Winner get_winner() const;

private:
  std::array<Square, 9> m_squares;
};

#endif // TICTACTOEGAME_H
