#include "qttictactoeboard.h"

#include <algorithm>

#include <QMouseEvent>
#include <QPainter>

QtTicTacToeBoard::QtTicTacToeBoard(QWidget * parent)
  : QWidget(parent),
    m_players{PlayerType::human, PlayerType::human},
    m_rng(std::random_device{}())
{
  setMinimumSize(64, 64);
  m_timer.setSingleShot(true);
  m_timer.setInterval(1000);
  connect(&m_timer, &QTimer::timeout, this, &QtTicTacToeBoard::do_computer_move);
}

void QtTicTacToeBoard::do_computer_move()
{
  do_move(suggest_move(m_game, get_current_player_type(), m_rng));
}

void QtTicTacToeBoard::do_move(const Move& move)
{
  m_game.do_move(move);
  update();
  if (m_game.get_winner() == Winner::none) prepare_turn();
  else emit game_ended();
}

PlayerType QtTicTacToeBoard::get_current_player_type() const
{
  return m_players[m_game.get_current_player() == Square::cross ? 0 : 1];
}

void QtTicTacToeBoard::mousePressEvent(QMouseEvent * event)
{
  if (get_current_player_type() != PlayerType::human) return;
  const QPointF place{event->position()};
  const Move move{
    std::min(2, static_cast<int>(3.0 * place.x() / width())),
    std::min(2, static_cast<int>(3.0 * place.y() / height()))
  };
  if (m_game.can_do_move(move)) do_move(move);
}

void QtTicTacToeBoard::paintEvent(QPaintEvent *)
{
  QPainter painter(this);
  painter.setRenderHint(QPainter::Antialiasing);
  painter.fillRect(rect(), Qt::white);
  const double w = width();
  const double h = height();
  const double thickness{std::min(w, h) / 15.0};
  painter.setPen(QPen(Qt::black, thickness, Qt::SolidLine, Qt::RoundCap));

  // The lines are slightly crooked, as if drawn by hand
  const double edge{thickness};
  const double skew{std::min(w, h) / 60.0};
  painter.drawLine(QPointF((w / 3.0) + skew, edge), QPointF((w / 3.0) - skew, h - edge));
  painter.drawLine(QPointF((w * 2.0 / 3.0) - skew, edge), QPointF((w * 2.0 / 3.0) + skew, h - edge));
  painter.drawLine(QPointF(edge, (h / 3.0) + skew), QPointF(w - edge, (h / 3.0) - skew));
  painter.drawLine(QPointF(edge, (h * 2.0 / 3.0) - skew), QPointF(w - edge, (h * 2.0 / 3.0) + skew));

  for (int y = 0; y != 3; ++y)
  {
    for (int x = 0; x != 3; ++x)
    {
      const double margin{thickness * 1.3};
      const QRectF square(x * w / 3.0, y * h / 3.0, w / 3.0, h / 3.0);
      const QRectF inside{square.adjusted(margin, margin, -margin, -margin)};
      const Square content{m_game.get_square({x, y})};
      if (content == Square::cross)
      {
        painter.drawLine(inside.topLeft(), inside.bottomRight());
        painter.drawLine(inside.bottomLeft(), inside.topRight());
      }
      else if (content == Square::circle)
      {
        painter.drawEllipse(inside);
      }
    }
  }
}

void QtTicTacToeBoard::prepare_turn()
{
  if (get_current_player_type() != PlayerType::human) m_timer.start();
}

void QtTicTacToeBoard::start(const std::array<PlayerType, 2>& players)
{
  m_game = TicTacToeGame();
  m_players = players;
  update();
  prepare_turn();
}
