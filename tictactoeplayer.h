#ifndef TICTACTOEPLAYER_H
#define TICTACTOEPLAYER_H

#include <random>

#include <QString>

#include "tictactoegame.h"

/// Who plays the cross or the circle:
/// a human or a computer that is easy, medium or hard to win from
enum class PlayerType { human, easy, medium, hard };

/// The type after this one. After the last one, the first one follows
PlayerType get_next(const PlayerType type);

QString to_text(const PlayerType type);

/// Let the computer suggest a move:
/// - easy: does not want to win, but prevents the other from winning
/// - medium: does any move
/// - hard: wins when it can, else prevents the other from winning
/// If there are more such moves, it does any of these
Move suggest_move(const TicTacToeGame& game, const PlayerType type, std::mt19937& rng);

#endif // TICTACTOEPLAYER_H
