#include "tictactoeplayer.h"

#include <algorithm>
#include <cassert>

#include <QStringList>

namespace {

/// Would this move let the current player win?
bool is_winning(TicTacToeGame game, const Move& move)
{
  game.do_move(move);
  const Winner winner{game.get_winner()};
  return winner == Winner::cross || winner == Winner::circle;
}

/// Would this move let the other player win, if he/she would do it?
bool is_threatened(const TicTacToeGame& game, const Move& move)
{
  // Let the current player do another move first
  for (const Move& other: game.get_moves())
  {
    if (other.x == move.x && other.y == move.y) continue;
    TicTacToeGame next{game};
    next.do_move(other);
    if (next.can_do_move(move) && is_winning(next, move)) return true;
  }
  return false;
}

/// How much does the computer like this move?
int get_attractiveness(const TicTacToeGame& game, const PlayerType type, const Move& move)
{
  if (type == PlayerType::medium) return 0;
  if (is_winning(game, move)) return type == PlayerType::hard ? 2 : -1;
  return is_threatened(game, move) ? 1 : 0;
}

} // namespace

PlayerType get_next(const PlayerType type)
{
  return static_cast<PlayerType>((static_cast<int>(type) + 1) % 4);
}

Move suggest_move(const TicTacToeGame& game, const PlayerType type, std::mt19937& rng)
{
  assert(type != PlayerType::human);
  std::vector<Move> moves{game.get_moves()};
  assert(!moves.empty());
  std::shuffle(moves.begin(), moves.end(), rng);
  return *std::max_element(moves.begin(), moves.end(),
    [&](const Move& lhs, const Move& rhs)
    {
      return get_attractiveness(game, type, lhs) < get_attractiveness(game, type, rhs);
    });
}

QString to_text(const PlayerType type)
{
  const QStringList texts{QString("Human,Easy,Medium,Hard").split(',')};
  return texts[static_cast<int>(type)];
}
