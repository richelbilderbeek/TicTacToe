// Tests that play many games, with all kinds of players
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <stdexcept>

#include <boost/shared_ptr.hpp>
#include <boost/test/unit_test.hpp>

#include "tictactoeai.h"
#include "tictactoeboard.h"
#include "tictactoegame.h"
#include "tictactoehelper.h"
#include "tictactoemenudialog.h"
#include "tictactoesquare.h"
#include "tictactoewidget.h"

using namespace ribi;
using namespace ribi::tictactoe;

namespace {

///Lets std::cin read from a string and collects std::cout
struct Console
{
  explicit Console(const std::string& input = "")
    : m_in(input), m_out{},
      m_old_in{std::cin.rdbuf(m_in.rdbuf())},
      m_old_out{std::cout.rdbuf(m_out.rdbuf())}
  {
  }
  Console(const Console&) = delete;
  Console& operator=(const Console&) = delete;
  ~Console()
  {
    std::cin.rdbuf(m_old_in);
    std::cin.clear();
    std::cout.rdbuf(m_old_out);
  }
  std::string GetOutput() const { return m_out.str(); }
  private:
  std::istringstream m_in;
  std::ostringstream m_out;
  std::streambuf * const m_old_in;
  std::streambuf * const m_old_out;
};

} //~namespace

BOOST_AUTO_TEST_CASE(tictactoe_ais_play_each_other)
{
  std::srand(42);
  const std::vector<boost::shared_ptr<Ai>> ais = {
    boost::shared_ptr<Ai>(new AiEnforceDraw),
    boost::shared_ptr<Ai>(new AiEnforceWin),
    boost::shared_ptr<Ai>(new AiPlayRandom)
  };
  BOOST_CHECK_EQUAL(ais[0]->ToStr(), "enforce_draw");
  BOOST_CHECK_EQUAL(ais[1]->ToStr(), "enforce_win");
  BOOST_CHECK_EQUAL(ais[2]->ToStr(), "play_random");
  for (int i = 0; i != 100; ++i)
  {
    for (const auto& p1: ais)
    {
      for (const auto& p2: ais)
      {
        Game g;
        while (g.GetWinner() == Winner::no_winner)
        {
          const auto& ai = g.GetCurrentPlayer() == Player::player1 ? p1 : p2;
          const auto move = ai->SuggestMove(g);
          g.DoMove(move.first, move.second);
        }
        //No moves can be suggested after the game
        BOOST_CHECK_THROW(p1->SuggestMove(g), std::logic_error);
        BOOST_CHECK(!g.ToTextCanvas().empty());
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(tictactoe_all_wins_are_detected)
{
  // Player 1 makes the line, player 2 plays elsewhere
  const std::vector<std::vector<std::pair<int, int>>> lines = {
    { {0,0}, {0,1}, {0,2} }, //A column
    { {0,0}, {1,0}, {2,0} }, //A row
    { {0,0}, {1,1}, {2,2} }, //A diagonal
    { {0,2}, {1,1}, {2,0} }  //The other diagonal
  };
  for (const auto& line: lines)
  {
    Board b;
    std::vector<std::pair<int, int>> others;
    for (int i = 0; i != 9; ++i)
    {
      const std::pair<int, int> p(i / 3, i % 3);
      if (std::count(line.begin(), line.end(), p) == 0) others.push_back(p);
    }
    for (int i = 0; i != 3; ++i)
    {
      b.DoMove(line[i].first, line[i].second, Player::player1);
      if (i != 2) b.DoMove(others[i].first, others[i].second, Player::player2);
    }
    BOOST_CHECK(b.GetWinner() == Winner::player1);
    b.Restart();
    BOOST_CHECK(b.GetWinner() == Winner::no_winner);
    b.Restart(); //Restarting an empty board does nothing
  }
  //Player 2 wins
  Board b;
  b.DoMove(0, 0, Player::player1);
  b.DoMove(1, 0, Player::player2);
  b.DoMove(0, 1, Player::player1);
  b.DoMove(1, 1, Player::player2);
  b.DoMove(2, 2, Player::player1);
  b.DoMove(1, 2, Player::player2);
  BOOST_CHECK(b.GetWinner() == Winner::player2);
}

BOOST_AUTO_TEST_CASE(tictactoe_squares_and_helpers)
{
  BOOST_CHECK_EQUAL(SquareToState(Square::empty), 0);
  BOOST_CHECK_EQUAL(SquareToState(Square::player1), 1);
  BOOST_CHECK_EQUAL(SquareToState(Square::player2), 2);
  BOOST_CHECK_EQUAL(SquareToStr(Square::empty), " ");
  BOOST_CHECK(!SquareToStr(Square::player1).empty());
  BOOST_CHECK(!SquareToStr(Square::player2).empty());
  BOOST_CHECK(Helper().GetOtherPlayer(Player::player1) == Player::player2);
  BOOST_CHECK(Helper().GetOtherPlayer(Player::player2) == Player::player1);
  BOOST_CHECK(Helper().PlayerToSquare(Player::player2) == Square::player2);
  BOOST_CHECK_EQUAL(Helper().IntPower(3, 1), 3);
  BOOST_CHECK_EQUAL(Helper().IntPower(3, 2), 9);
  BOOST_CHECK(!Board::GetVersion().empty());
  BOOST_CHECK(!Game::GetVersion().empty());
}

BOOST_AUTO_TEST_CASE(tictactoe_game_can_restart)
{
  Game g;
  g.DoMove(1, 1);
  g.Restart();
  BOOST_CHECK(g.CanDoMove(1, 1));
  BOOST_CHECK(g.GetCurrentPlayer() == Player::player1);
}

BOOST_AUTO_TEST_CASE(tictactoe_widget_is_played_by_selecting_squares)
{
  Widget w;
  BOOST_CHECK(!Widget::GetVersion().empty());
  BOOST_CHECK(w.CanSelect(2, 2));
  BOOST_CHECK(!w.CanSelect(3, 2));
  BOOST_CHECK(w.GetCurrentPlayer() == Player::player1);
  for (const auto& p: std::vector<std::pair<int, int>>{ {0,0}, {1,0}, {0,1}, {1,1}, {0,2} })
  {
    w.Select(p.first, p.second);
    w.DoMove();
  }
  BOOST_CHECK(w.GetWinner() == Winner::player1);
  BOOST_CHECK(w.GetGame()->GetWinner() == Winner::player1);
  w.Restart();
  BOOST_CHECK(w.GetWinner() == Winner::no_winner);
}

BOOST_AUTO_TEST_CASE(tictactoe_menu_dialog_plays_games)
{
  TicTacToeMenuDialog d;
  {
    //Silent games need two computer players
    Console c;
    BOOST_CHECK_EQUAL(d.Execute({ "tictactoe", "-s", "-e" }), 0);
    BOOST_CHECK(c.GetOutput().empty());
    BOOST_CHECK_EQUAL(d.Execute({ "tictactoe", "--silent", "-e", "-M" }), 0);
    BOOST_CHECK_EQUAL(d.Execute({ "tictactoe", "-s", "-m", "-H" }), 0);
    BOOST_CHECK_EQUAL(d.Execute({ "tictactoe", "-s", "-w", "-E" }), 0);
  }
  {
    //Humans enter the coordinats, a move on a used square is ignored
    Console c("0 0\n1 0\n1 0\n0 1\n1 1\n0 2\n");
    BOOST_CHECK_EQUAL(d.Execute({ "tictactoe" }), 0);
    BOOST_CHECK(c.GetOutput().find("Please enter input") != std::string::npos);
  }
  for (const char * const arg: { "--about", "--help", "--history" })
  {
    Console c;
    BOOST_CHECK_EQUAL(d.Execute({ "tictactoe", arg }), 0);
    BOOST_CHECK(!c.GetOutput().empty());
  }
}
