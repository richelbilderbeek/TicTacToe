#include "tictactoegame.h"

#include <algorithm>
#include <cassert>

namespace {

/// The indices of the squares of all rows, columns and diagonals
const std::array<std::array<int, 3>, 8> lines{{
  {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
  {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
  {0, 4, 8}, {2, 4, 6}
}};

int to_index(const Move& move)
{
  assert(move.x >= 0 && move.x < 3);
  assert(move.y >= 0 && move.y < 3);
  return (move.y * 3) + move.x;
}

} // namespace

TicTacToeGame::TicTacToeGame()
{
  m_squares.fill(Square::empty);
}

bool TicTacToeGame::can_do_move(const Move& move) const
{
  return get_square(move) == Square::empty && get_winner() == Winner::none;
}

void TicTacToeGame::do_move(const Move& move)
{
  assert(can_do_move(move));
  const Square player{get_current_player()};
  m_squares[to_index(move)] = player;
}

Square TicTacToeGame::get_current_player() const
{
  const auto n_empty = std::count(m_squares.begin(), m_squares.end(), Square::empty);
  return n_empty % 2 == 1 ? Square::cross : Square::circle;
}

std::vector<Move> TicTacToeGame::get_moves() const
{
  std::vector<Move> moves;
  for (int i = 0; i != 9; ++i)
  {
    const Move move{i % 3, i / 3};
    if (can_do_move(move)) moves.push_back(move);
  }
  return moves;
}

Square TicTacToeGame::get_square(const Move& move) const
{
  return m_squares[to_index(move)];
}

Winner TicTacToeGame::get_winner() const
{
  for (const std::array<int, 3>& line: lines)
  {
    const Square first{m_squares[line[0]]};
    const bool is_full{first != Square::empty};
    if (is_full && first == m_squares[line[1]] && first == m_squares[line[2]])
    {
      return first == Square::cross ? Winner::cross : Winner::circle;
    }
  }
  const bool is_draw{std::count(m_squares.begin(), m_squares.end(), Square::empty) == 0};
  return is_draw ? Winner::draw : Winner::none;
}
