#include "tictactoegame.h"

#include <cassert>
#include <iostream>

#include "tictactoeai.h"
#include "tictactoeboard.h"
#include "tictactoehelper.h"

ribi::tictactoe::Game::Game() noexcept
  : m_signal_changed{},
    m_board(new Board),
    m_current_player(Player::player1)

{
}

bool ribi::tictactoe::Game::CanDoMove(const int x, const int y) const noexcept
{
  return GetBoard()->CanDoMove(x,y);
}

void ribi::tictactoe::Game::DoMove(const int x, const int y) noexcept
{
  assert(CanDoMove(x,y));
  m_board->DoMove(x,y,m_current_player);
  m_current_player = (m_current_player == Player::player1 ? Player::player2 : Player::player1);
}

boost::shared_ptr<const ribi::tictactoe::Board> ribi::tictactoe::Game::GetBoard() const noexcept
{
  assert(m_board);
  return m_board;
}

std::string ribi::tictactoe::Game::GetVersion() noexcept
{
  return "1.0";
}

ribi::tictactoe::Winner ribi::tictactoe::Game::GetWinner() const noexcept
{
  return GetBoard()->GetWinner();
}

void ribi::tictactoe::Game::Restart() noexcept
{
  m_board->Restart();

  if (m_current_player != Player::player1)
  {
    m_current_player = Player::player1;
    m_signal_changed(this);
  }
}

std::string ribi::tictactoe::Game::ToTextCanvas() const noexcept
{
  return GetBoard()->ToTextCanvas();
}

