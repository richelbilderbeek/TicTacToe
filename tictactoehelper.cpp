#include "tictactoehelper.h"

#include <cassert>
#include <stdexcept>

ribi::tictactoe::Player ribi::tictactoe::Helper::GetOtherPlayer(
  const ribi::tictactoe::Player player
) const noexcept
{
  switch (player)
  {
    case Player::player1: return Player::player2;
    default: break;
  }
  assert(player == Player::player2);
  return Player::player1;
}

int ribi::tictactoe::Helper::IntPower(const int base, const int exponent) const noexcept
{
  assert(exponent != 0
    && "When calculating IntPower(x,0) the result "
       "might be zero or one, depending on the context");
  assert(exponent > 0);

  int result = base;
  for (int i=1; i!=exponent; ++i)
  {
    result*=base;
  }
  return result;
}

ribi::tictactoe::Square ribi::tictactoe::Helper::PlayerToSquare(const ribi::tictactoe::Player player) const noexcept
{
  switch (player)
  {
    case Player::player1: return Square::player1;
    default: break;
  }
  assert(player == Player::player2);
  return Square::player2;
}

ribi::tictactoe::Winner ribi::tictactoe::Helper::SquareToWinner(const ribi::tictactoe::Square square) const
{
  assert(square != Square::empty && "Cannot convert empty square to winner");
  if (square == Square::player1) return Winner::player1;
  return Winner::player2;
}
