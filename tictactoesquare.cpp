#include "tictactoesquare.h"

#include <cassert>
#include <stdexcept>

int ribi::tictactoe::SquareToState(const ribi::tictactoe::Square square) noexcept
{
  switch (square)
  {
    case Square::empty  : return 0;
    case Square::player1: return 1;
    default: break;
  }
  assert(square == Square::player2);
  return 2;
}

std::string ribi::tictactoe::SquareToStr(const tictactoe::Square square) noexcept
{
  switch (square)
  {
    case Square::empty  : return " ";
    case Square::player1: return "X";
    default: break;
  }
  assert(square == Square::player2);
  return "O";
}

