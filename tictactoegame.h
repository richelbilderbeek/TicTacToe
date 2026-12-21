#ifndef TICTACTOEGAME_H
#define TICTACTOEGAME_H

#include <iostream>




#include <boost/shared_ptr.hpp>
#include <boost/signals2.hpp>

#include "tictactoeplayer.h"
#include "tictactoewinner.h"
#include "tictactoefwd.h"


namespace ribi {
namespace tictactoe {

///Manages a Board to follow the rules
struct Game
{
  Game() noexcept;

  ///Can the current player put his/her character at (x,y)?
  bool CanDoMove(const int x, const int y) const noexcept;

  ///DoMove lets the current player put his/her token at a certain position on the board.
  void DoMove(const int x, const int y) noexcept;

  boost::shared_ptr<const Board> GetBoard() const noexcept;

  ///GetCurrentPlayer returns whose turn it is.
  Player GetCurrentPlayer() const noexcept { return m_current_player; }



  static std::string GetVersion() noexcept;

  Winner GetWinner() const noexcept;

  void Restart() noexcept;


  ///Just display it as a string
  std::string ToTextCanvas() const noexcept;

  boost::signals2::signal<void(Game*)> m_signal_changed;

  private:
  boost::shared_ptr<Board> m_board;
  Player m_current_player;
};


} //~namespace tictactoe
} //~namespace ribi

#endif // TICTACTOEGAME_H
