#include "qttictactoewindow.h"

#include <memory>

#include <QGridLayout>
#include <QIcon>
#include <QKeyEvent>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

namespace {

/// Create a widget that is owned by its parent
template <class T, class... Args> T * create_widget(Args&&... args)
{
  return std::make_unique<T>(std::forward<Args>(args)...).release();
}

QLabel * create_label(const QString& text, QWidget * const parent)
{
  QLabel * const label{create_widget<QLabel>(text, parent)};
  label->setAlignment(Qt::AlignCenter);
  return label;
}

QLabel * create_picture(const QString& filename, QWidget * const parent)
{
  QLabel * const label{create_label("", parent)};
  label->setPixmap(QPixmap(":/images/" + filename));
  return label;
}

} // namespace

QtTicTacToeWindow::QtTicTacToeWindow(QWidget * parent)
  : QStackedWidget(parent),
    m_board{create_widget<QtTicTacToeBoard>(this)}
{
  setWindowTitle("Tic-Tac-Toe");
  setWindowIcon(QIcon(":/images/R.png"));
  setStyleSheet(
    "QStackedWidget { background: qlineargradient(x1: 0, y1: 0, x2: 1, y2: 1, stop: 0 #808080, stop: 1 #ffffff); }"
    "QPushButton, QToolButton { border: none; color: black; }"
    "QPushButton:hover, QToolButton:hover { background: rgba(255, 255, 255, 96); }"
    "QPushButton { font: bold 48px 'Courier New', 'Liberation Mono', monospace; }"
    "QToolButton { font: bold 20px 'Courier New', 'Liberation Mono', monospace; }"
    "QLabel { color: black; font: bold 48px 'Courier New', 'Liberation Mono', monospace; }"
    "QLabel#text { font: 14px sans-serif; }"
  );
  create_menu_page();
  addWidget(m_board);
  create_winner_page();
  create_about_page();
  connect(m_board, &QtTicTacToeBoard::game_ended, this, &QtTicTacToeWindow::show_winner);
  resize(400, 480);
  show_menu();
}

void QtTicTacToeWindow::create_about_page()
{
  m_about_page = create_widget<QWidget>(this);
  QVBoxLayout * const layout{create_widget<QVBoxLayout>(m_about_page)};
  layout->addWidget(create_picture("TicTacToeRetro.png", m_about_page));
  QLabel * const text{create_label(
    "<p><b>Tic-Tac-Toe " + get_version() + "</b></p>"
    "<p>(C) 2010-2026 Richèl Bilderbeek</p>"
    "<p>https://richelbilderbeek.github.io/TicTacToe</p>"
    "<p>License: GPL 3.0</p>"
    "<p><b>History</b></p>"
    "<p>2010-09-24: 1.0: initial version<br/>"
    "2011-01-07: 1.2: also as a web application<br/>"
    "2014-02-10: 1.6: added retro version<br/>"
    "2014-06-05: 1.7: first step in adding AI<br/>"
    "2015-09-18: 1.9: removed retro version<br/>"
    "2026-12-30: 2.0: play against the computer<br/>"
    "and in the browser</p>", m_about_page)};
  text->setObjectName("text");
  layout->addWidget(text, 1);
  QPushButton * const button{create_widget<QPushButton>("&Back", m_about_page)};
  connect(button, &QPushButton::clicked, this, &QtTicTacToeWindow::show_menu);
  layout->addWidget(button);
  addWidget(m_about_page);
}

void QtTicTacToeWindow::create_menu_page()
{
  m_menu_page = create_widget<QWidget>(this);
  QGridLayout * const layout{create_widget<QGridLayout>(m_menu_page)};
  layout->addWidget(create_picture("TicTacToeModern.png", m_menu_page), 0, 0, 1, 2);
  QPushButton * const button_start{create_widget<QPushButton>("&Start", m_menu_page)};
  QPushButton * const button_about{create_widget<QPushButton>("&About", m_menu_page)};
  QPushButton * const button_quit{create_widget<QPushButton>("&Quit", m_menu_page)};
  layout->addWidget(button_start, 1, 0, 1, 2);
  for (int i = 0; i != 2; ++i)
  {
    layout->addWidget(create_picture(i == 0 ? "TicTacToeX.png" : "TicTacToeO.png", m_menu_page), 2, i);
    m_player_buttons[i] = create_widget<QToolButton>(m_menu_page);
    m_player_buttons[i]->setIconSize(QSize(50, 50));
    m_player_buttons[i]->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    m_player_buttons[i]->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    m_player_buttons[i]->setToolTip("Click to pick who plays this");
    layout->addWidget(m_player_buttons[i], 3, i);
    connect(m_player_buttons[i], &QToolButton::clicked, this, [this, i]() { set_player(i, get_next(m_players[i])); });
  }
  layout->addWidget(button_about, 4, 0, 1, 2);
  layout->addWidget(button_quit, 5, 0, 1, 2);
  connect(button_start, &QPushButton::clicked, this, &QtTicTacToeWindow::start);
  connect(button_about, &QPushButton::clicked, this, &QtTicTacToeWindow::show_about);
  connect(button_quit, &QPushButton::clicked, this, &QtTicTacToeWindow::close);
#ifdef Q_OS_WASM
  // A web page cannot be quit
  button_quit->hide();
#endif
  set_player(0, PlayerType::human);
  set_player(1, PlayerType::human);
  addWidget(m_menu_page);
}

void QtTicTacToeWindow::create_winner_page()
{
  m_winner_page = create_widget<QWidget>(this);
  QVBoxLayout * const layout{create_widget<QVBoxLayout>(m_winner_page)};
  m_winner_text = create_label("", m_winner_page);
  m_winner_picture = create_label("", m_winner_page);
  QPushButton * const button_again{create_widget<QPushButton>("A&gain", m_winner_page)};
  QPushButton * const button_menu{create_widget<QPushButton>("&Menu", m_winner_page)};
  layout->addWidget(m_winner_text);
  layout->addWidget(m_winner_picture, 1);
  layout->addWidget(button_again);
  layout->addWidget(button_menu);
  connect(button_again, &QPushButton::clicked, this, &QtTicTacToeWindow::start);
  connect(button_menu, &QPushButton::clicked, this, &QtTicTacToeWindow::show_menu);
  addWidget(m_winner_page);
}

QString QtTicTacToeWindow::get_version()
{
  return "2.0";
}

void QtTicTacToeWindow::keyPressEvent(QKeyEvent * event)
{
  if (event->key() == Qt::Key_Escape) show_menu();
  else QStackedWidget::keyPressEvent(event);
}

void QtTicTacToeWindow::set_player(const int index, const PlayerType type)
{
  m_players[index] = type;
  m_player_buttons[index]->setText(to_text(type));
  const bool is_human{type == PlayerType::human};
  m_player_buttons[index]->setIcon(QIcon(is_human ? ":/images/TicTacToeHuman.png" : ":/images/TicTacToeComputer.png"));
}

void QtTicTacToeWindow::show_about()
{
  setCurrentWidget(m_about_page);
}

void QtTicTacToeWindow::show_menu()
{
  m_board->stop();
  setCurrentWidget(m_menu_page);
}

void QtTicTacToeWindow::show_winner()
{
  const Winner winner{m_board->get_game().get_winner()};
  const bool is_draw{winner == Winner::draw};
  m_winner_text->setText(is_draw ? "Draw" : "Victory!");
  const QPixmap picture(winner == Winner::cross ? ":/images/X_big.png" : ":/images/O_big.png");
  m_winner_picture->setPixmap(is_draw ? QPixmap() : picture);
  setCurrentWidget(m_winner_page);
}

void QtTicTacToeWindow::start()
{
  m_board->start(m_players);
  setCurrentWidget(m_board);
}
