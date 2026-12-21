

#include "tictactoewidget.h"

#include <cassert>
#include <sstream>
#include "tictactoegame.h"

ribi::tictactoe::Widget::Widget()
  : m_signal_changed{},
    m_game{new Game},
    m_x{1},
    m_y{1}
{

}

bool ribi::tictactoe::Widget::CanSelect(const int x, const int y) const noexcept
{
  return GetGame()->CanDoMove(x,y);
}

void ribi::tictactoe::Widget::DoMove() noexcept
{
  assert(GetGame()->CanDoMove(m_x,m_y));
  m_game->DoMove(m_x,m_y);
}

ribi::tictactoe::Player ribi::tictactoe::Widget::GetCurrentPlayer() const noexcept
{
  return GetGame()->GetCurrentPlayer();
}

std::string ribi::tictactoe::Widget::GetVersion() noexcept
{
  return "1.1";
}

ribi::tictactoe::Winner ribi::tictactoe::Widget::GetWinner() const noexcept
{
  return GetGame()->GetWinner();
}

void ribi::tictactoe::Widget::Restart() noexcept
{
  m_game->Restart();
}

void ribi::tictactoe::Widget::Select(const int x, const int y) noexcept
{
  assert(CanSelect(x,y));
  if (m_x != x || m_y != y)
  {
    m_x = x;
    m_y = y;
    m_signal_changed();
  }
}

