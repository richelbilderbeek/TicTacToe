#ifndef QTTICTACTOEWINDOW_H
#define QTTICTACTOEWINDOW_H

#include <array>

#include <QStackedWidget>
#include <QToolButton>

#include "qttictactoeboard.h"

class QLabel;

/// The window of the game, which shows either
/// the menu, the board, who has won or information about the game
class QtTicTacToeWindow : public QStackedWidget
{
  Q_OBJECT

public:
  explicit QtTicTacToeWindow(QWidget * parent = nullptr);

  const std::array<PlayerType, 2>& get_players() const { return m_players; }
  static QString get_version();

protected:
  void keyPressEvent(QKeyEvent * event) override;

private:
  QtTicTacToeBoard * m_board;
  QLabel * m_winner_picture;
  QLabel * m_winner_text;
  QWidget * m_menu_page;
  QWidget * m_winner_page;
  QWidget * m_about_page;

  /// The buttons in the menu that show who plays the cross and the circle
  std::array<QToolButton *, 2> m_player_buttons;
  std::array<PlayerType, 2> m_players;

  void create_about_page();
  void create_menu_page();
  void create_winner_page();
  void set_player(const int index, const PlayerType type);
  void show_about();
  void show_menu();
  void show_winner();
  void start();
};

#endif // QTTICTACTOEWINDOW_H
