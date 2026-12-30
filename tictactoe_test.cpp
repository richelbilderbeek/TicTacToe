// The test of each requirement of Tic-Tac-Toe, see docs/requirements.md
#include <QtTest>

#include <algorithm>
#include <functional>
#include <set>

#include <QDir>
#include <QFile>
#include <QImage>
#include <QLabel>
#include <QPushButton>
#include <QRegularExpression>

#include "qttictactoeboard.h"
#include "qttictactoewindow.h"
#include "tictactoegame.h"
#include "tictactoeplayer.h"

namespace {

/// Read a file in the repository, found from the current folder
QByteArray read_bytes(const QString& filename)
{
  QDir folder{QDir::current()};
  while (!folder.exists("docs/requirements.md"))
  {
    if (!folder.cdUp()) throw std::runtime_error("Run in the repository");
  }
  QFile file{folder.filePath(filename)};
  if (!file.open(QIODevice::ReadOnly))
  {
    throw std::runtime_error("Cannot read " + filename.toStdString());
  }
  return file.readAll();
}

/// Read a text file in the repository
QString read(const QString& filename) { return QString::fromUtf8(read_bytes(filename)); }

/// A row in a table of requirements
struct requirement
{
  QString id;
  QString text;
  QString status;
  QString proof;
};

QList<requirement> read_requirements()
{
  QList<requirement> requirements;
  const QRegularExpression row(R"(^\| (R\d\S*) \| (.*) \| ([^|]*) \| ([^|]*) \|$)");
  for (const QString& line: read("docs/requirements.md").split('\n'))
  {
    const auto match = row.match(line);
    if (match.hasMatch())
    {
      requirements.push_back(
        {match.captured(1), match.captured(2), match.captured(3), match.captured(4)}
      );
    }
  }
  return requirements;
}

/// All first captures of a regular expression in a text
QStringList find_all(const QString& text, const QString& pattern)
{
  QStringList found;
  const QRegularExpression regex(pattern, QRegularExpression::MultilineOption);
  for (const auto& match: regex.globalMatch(text)) found << match.captured(1);
  return found;
}

/// The section headings, without '## '
QStringList read_headings()
{
  return find_all(read("docs/requirements.md"), "^## (.*)$");
}

/// The requirements that cannot be tested by code, for example because these are
/// a matter of taste. These have another kind of proof, such as a closed GitHub issue
const std::set<QString> untestable_requirements{"R2.4"};

/// Where a requirement is tested, as 'filename#Lline'
std::multimap<QString, QString> find_requirement_tests()
{
  std::multimap<QString, QString> tests;
  const QRegularExpression documentation(R"(^ */// Tests (R[\d.]*\d): )");
  const QStringList lines{read("tictactoe_test.cpp").split('\n')};
  for (int i = 0; i != lines.size(); ++i)
  {
    const auto match = documentation.match(lines[i]);
    if (match.hasMatch())
    {
      tests.insert({match.captured(1), "tictactoe_test.cpp#L" + QString::number(i + 1)});
    }
  }
  return tests;
}

const std::array<PlayerType, 2> humans{PlayerType::human, PlayerType::human};

/// The moves after which the cross has won and after which nobody has won
const std::vector<Move> cross_wins{{0, 0}, {0, 1}, {1, 0}, {1, 1}, {2, 0}};
const std::vector<Move> circle_wins{{0, 0}, {0, 1}, {1, 0}, {1, 1}, {2, 2}, {2, 1}};
const std::vector<Move> draw{{0, 0}, {1, 0}, {2, 0}, {1, 1}, {0, 1}, {2, 1}, {1, 2}, {0, 2}, {2, 2}};

TicTacToeGame create_game(const std::vector<Move>& moves)
{
  TicTacToeGame game;
  for (const Move& move: moves) game.do_move(move);
  return game;
}

void click(QtTicTacToeBoard& board, const Move& move)
{
  QTest::mouseClick(&board, Qt::LeftButton, {}, QPoint(((2 * move.x) + 1) * board.width() / 6, ((2 * move.y) + 1) * board.height() / 6));
}

/// Get a button that is visible
QAbstractButton * get_button(const QWidget& w, const QString& text)
{
  for (QAbstractButton * const button: w.findChildren<QAbstractButton *>())
  {
    if (button->isVisible() && button->text().remove('&') == text) return button;
  }
  return nullptr;
}

QString get_text(const QWidget& w)
{
  QString text;
  for (const QLabel * const label: w.findChildren<QLabel *>()) if (label->isVisible()) text += label->text() + "\n";
  return text;
}

QtTicTacToeBoard& get_board(const QtTicTacToeWindow& window)
{
  return *window.findChild<QtTicTacToeBoard *>();
}

/// The different moves that the computer suggests
std::set<int> get_suggestions(const TicTacToeGame& game, const PlayerType type)
{
  std::mt19937 rng(42);
  std::set<int> suggestions;
  for (int i = 0; i != 200; ++i)
  {
    const Move move{suggest_move(game, type, rng)};
    suggestions.insert((move.y * 3) + move.x);
  }
  return suggestions;
}

} // namespace

class tictactoe_test : public QObject
{
  Q_OBJECT

private slots:

  /// Tests R1.1: All requirements are kept in `docs/requirements.md`, in a table for each section
  void requirements_are_in_a_table_per_section()
  {
    QVERIFY(!read_requirements().isEmpty());
    const QStringList tables{find_all(read("docs/requirements.md"), R"(^(\| ID \|.*)$)")};
    QCOMPARE(tables.size(), read_headings().size());
  }

  /// Tests R1.1.1: A table of requirements has the columns 'ID' (such as `R1.1`), 'Requirement' (its text), 'Status' and 'Proof'
  void requirements_tables_have_the_same_columns()
  {
    for (const QString& header: find_all(read("docs/requirements.md"), R"(^(\| ID \|.*)$)"))
    {
      QCOMPARE(header, QString("| ID | Requirement | Status | Proof |"));
    }
  }

  /// Tests R1.1.2: The status of a requirement is 'Done' or 'To do'
  void requirements_have_a_valid_status()
  {
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(r.status == "Done" || r.status == "To do", qPrintable(r.id));
    }
  }

  /// Tests R1.1.3: The proof is a test, a screenshot or a GitHub issue
  void requirements_have_valid_proof()
  {
    const QRegularExpression valid(
      R"(^(https://github\.com/richelbilderbeek/TicTacToe/(blob/main/tictactoe_test\.cpp#L\d+|issues/\d+)|(screenshots/)?\w+\.png)$)"
    );
    for (const requirement& r: read_requirements())
    {
      const QStringList links{find_all(r.proof, R"(\[\d+\]\(([^)]*)\))")};
      QVERIFY2(!links.isEmpty(), qPrintable(r.id));
      for (const QString& link: links) QVERIFY2(valid.match(link).hasMatch(), qPrintable(r.id));
    }
  }

  /// Tests R1.1.4: The pieces of proof are numbered, e.g. '1, 2, 3'
  void requirements_proof_is_numbered()
  {
    for (const requirement& r: read_requirements())
    {
      const QStringList numbers{find_all(r.proof, R"(\[([^\]]*)\])")};
      for (int i = 0; i != numbers.size(); ++i)
      {
        QVERIFY2(numbers[i] == QString::number(i + 1), qPrintable(r.id));
      }
    }
  }

  /// Tests R1.1.5: The proof for a requirement with the 'To do' status always links to a GitHub issue
  void requirements_to_do_have_an_issue()
  {
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(r.status == "Done" || r.proof.contains("/issues/"), qPrintable(r.id));
    }
  }

  /// Tests R1.2: Each requirement has a number, `Ra.b` or `Ra.b.c`
  void requirements_have_a_number()
  {
    const QRegularExpression number(R"(^R\d+\.\d+(\.\d+)?$)");
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(number.match(r.id).hasMatch(), qPrintable(r.id));
    }
  }

  /// Tests R1.2.1: Each requirement that is done, and can be tested by code, is tested by one test
  void requirements_are_tested_by_one_test()
  {
    const auto tests = find_requirement_tests();
    std::set<QString> ids;
    for (const requirement& r: read_requirements())
    {
      ids.insert(r.id);
      if (r.status != "Done") continue;
      const std::size_t n_tests{untestable_requirements.count(r.id) ? 0u : 1u};
      QVERIFY2(tests.count(r.id) == n_tests, qPrintable(r.id));
    }
    for (const auto& test: tests) QVERIFY2(ids.count(test.first) == 1, qPrintable(test.first));
  }

  /// Tests R1.3: The sections, requirements and their parts are numbered successively
  void requirements_are_numbered_successively()
  {
    int section{0};
    int place{0};
    int part{0};
    for (const QString& line: read("docs/requirements.md").split('\n'))
    {
      if (line.startsWith("## "))
      {
        ++section;
        place = 0;
        QVERIFY2(line.startsWith(QString("## %1. ").arg(section)), qPrintable(line));
      }
      const QStringList ids{find_all(line, R"(^\| (R\d\S*) \|)")};
      if (ids.isEmpty()) continue;
      const bool is_part{ids[0].count('.') == 2};
      part = is_part ? part + 1 : 0;
      if (!is_part) ++place;
      QString expected{QString("R%1.%2").arg(section).arg(place)};
      if (is_part) expected += QString(".%1").arg(part);
      QCOMPARE(ids[0], expected);
    }
  }

  /// Tests R1.4: When a requirement mentions another section, it links to that section
  void requirements_link_to_other_sections()
  {
    QStringList anchors;
    for (const QString& heading: read_headings())
    {
      anchors << heading.toLower().remove(QRegularExpression("[^a-z0-9 ]")).replace(' ', '-');
    }
    // The names of sections, with the number of that section
    const std::map<QString, QString> names{{"the screen", "R4."}, {"the website", "R8."}};
    for (const requirement& r: read_requirements())
    {
      for (const QString& anchor: find_all(r.text, R"(\]\(#([^)]*)\))"))
      {
        QVERIFY2(anchors.contains(anchor), qPrintable(r.id + ": " + anchor));
      }
      QString without_links{r.text.toLower()};
      without_links.remove(QRegularExpression(R"(\[[^\]]*\]\(#[^)]*\))"));
      for (const auto& name: names)
      {
        if (r.id.startsWith(name.second)) continue;
        QVERIFY2(!without_links.contains(name.first), qPrintable(r.id + ": " + name.first));
      }
    }
  }

  /// Tests R2.1: Tic-Tac-Toe is the classic game tic-tac-toe, for two, one or zero players
  void game_is_tic_tac_toe()
  {
    QVERIFY(read("docs/README.md").contains("Tic-Tac-Toe is the classic game tic-tac-toe,\nfor two, one or zero players"));
  }

  /// Tests R2.2: The goal is to get three crosses or circles in a row: horizontally, vertically or diagonally
  void goal_is_three_in_a_row()
  {
    // Play all possible games
    int n_wins{0};
    int n_draws{0};
    const std::function<void(const TicTacToeGame&)> play = [&](const TicTacToeGame& game)
    {
      const auto is_line = [&](const Move& a, const Move& b, const Move& c) { return game.get_square(a) != Square::empty && game.get_square(a) == game.get_square(b) && game.get_square(a) == game.get_square(c); };
      bool has_line{is_line({0, 0}, {1, 1}, {2, 2}) || is_line({2, 0}, {1, 1}, {0, 2})};
      for (int i = 0; i != 3; ++i) has_line = has_line || is_line({i, 0}, {i, 1}, {i, 2}) || is_line({0, i}, {1, i}, {2, i});
      const Winner winner{game.get_winner()};
      if (has_line != (winner == Winner::cross || winner == Winner::circle)) QFAIL("Wrong winner");
      if (has_line) ++n_wins;
      if (winner == Winner::draw) ++n_draws;
      for (const Move& move: game.get_moves())
      {
        TicTacToeGame next{game};
        next.do_move(move);
        play(next);
      }
    };
    play(TicTacToeGame());
    // The known numbers of games
    QCOMPARE(n_wins, 131184 + 77904);
    QCOMPARE(n_draws, 46080);
  }

  /// Tests R2.3: The game is played by clicking with the mouse
  void game_is_played_with_the_mouse()
  {
    QtTicTacToeBoard board;
    board.start(humans);
    QTest::keyClick(&board, Qt::Key_Space);
    QCOMPARE(static_cast<int>(board.get_game().get_moves().size()), 9);
    click(board, {2, 1});
    QCOMPARE(board.get_game().get_square({2, 1}), Square::cross);
    // At the edges
    for (const QPoint& corner: { QPoint(1, 1), QPoint(board.width() - 1, board.height() - 1) }) QTest::mouseClick(&board, Qt::LeftButton, {}, corner);
    QCOMPARE(board.get_game().get_square({0, 0}), Square::circle);
    QCOMPARE(board.get_game().get_square({2, 2}), Square::cross);
  }

  /// Tests R3.1: The game starts with an empty board of 3 x 3 squares
  void game_starts_with_an_empty_board()
  {
    const TicTacToeGame game;
    QCOMPARE(static_cast<int>(game.get_moves().size()), 3 * 3);
    for (const Move& move: game.get_moves()) QCOMPARE(game.get_square(move), Square::empty);
    QCOMPARE(game.get_winner(), Winner::none);
  }

  /// Tests R3.2: The players take turns in putting their cross or circle on an empty square. The cross starts
  void players_take_turns()
  {
    TicTacToeGame game;
    for (int i = 0; i != 9; ++i)
    {
      const Square player{i % 2 == 0 ? Square::cross : Square::circle};
      QCOMPARE(game.get_current_player(), player);
      QVERIFY(game.can_do_move(draw[i]));
      game.do_move(draw[i]);
      QCOMPARE(game.get_square(draw[i]), player);
      QVERIFY(!game.can_do_move(draw[i]));
    }
    // Clicking on a square that is not empty does nothing
    QtTicTacToeBoard board;
    board.start(humans);
    for (int i = 0; i != 2; ++i) click(board, {1, 1});
    QCOMPARE(board.get_game().get_square({1, 1}), Square::cross);
    QCOMPARE(board.get_game().get_current_player(), Square::circle);
  }

  /// Tests R3.3: The player that gets three in a row wins, which ends the game
  void three_in_a_row_wins()
  {
    QCOMPARE(create_game(cross_wins).get_winner(), Winner::cross);
    QCOMPARE(create_game(circle_wins).get_winner(), Winner::circle);
    QVERIFY(create_game(cross_wins).get_moves().empty());
    QtTicTacToeBoard board;
    board.start(humans);
    QSignalSpy spy(&board, &QtTicTacToeBoard::game_ended);
    for (const Move& move: cross_wins)
    {
      QCOMPARE(spy.count(), 0);
      click(board, move);
    }
    QCOMPARE(spy.count(), 1);
    click(board, {2, 2});
    QCOMPARE(board.get_game().get_square({2, 2}), Square::empty);
  }

  /// Tests R3.4: The game ends in a draw when the board is full and nobody has three in a row
  void full_board_is_a_draw()
  {
    std::vector<Move> moves{draw};
    QCOMPARE(create_game(moves).get_winner(), Winner::draw);
    moves.pop_back();
    QCOMPARE(create_game(moves).get_winner(), Winner::none);
  }

  /// Tests R3.5: An easy computer does not want to win, but prevents the other from winning
  void easy_computer_does_not_win()
  {
    // Both have two in a row, it is the turn of the cross
    const TicTacToeGame game{create_game({{0, 0}, {0, 1}, {1, 0}, {1, 1}})};
    QCOMPARE(get_suggestions(game, PlayerType::easy), std::set<int>({5}));
    // When it can only win, it does
    const TicTacToeGame last{create_game({{0, 0}, {1, 0}, {1, 1}, {0, 1}, {1, 2}, {2, 0}, {0, 2}, {2, 1}})};
    QCOMPARE(get_suggestions(last, PlayerType::easy), std::set<int>({8}));
  }

  /// Tests R3.6: A medium computer does any move
  void medium_computer_does_any_move()
  {
    const TicTacToeGame game{create_game({{0, 0}, {0, 1}, {1, 0}, {1, 1}})};
    QCOMPARE(get_suggestions(game, PlayerType::medium), std::set<int>({2, 5, 6, 7, 8}));
    QCOMPARE(static_cast<int>(get_suggestions(TicTacToeGame(), PlayerType::medium).size()), 9);
  }

  /// Tests R3.7: A hard computer wins when it can. Else, it prevents the other from winning
  void hard_computer_wins()
  {
    // Both have two in a row, it is the turn of the cross
    const TicTacToeGame game{create_game({{0, 0}, {0, 1}, {1, 0}, {1, 1}})};
    QCOMPARE(get_suggestions(game, PlayerType::hard), std::set<int>({2}));
    // Only the cross has two in a row, it is the turn of the circle
    QCOMPARE(get_suggestions(create_game({{0, 0}, {0, 1}, {1, 0}}), PlayerType::hard), std::set<int>({2}));
    // Else, it does any move
    QCOMPARE(static_cast<int>(get_suggestions(TicTacToeGame(), PlayerType::hard).size()), 9);
  }

  /// Tests R3.8: A computer thinks for one second
  void computer_thinks()
  {
    QtTicTacToeBoard board;
    board.start({PlayerType::hard, PlayerType::human});
    QElapsedTimer timer;
    timer.start();
    // A human cannot do the move of the computer
    click(board, {1, 1});
    QCOMPARE(static_cast<int>(board.get_game().get_moves().size()), 9);
    QTRY_COMPARE(static_cast<int>(board.get_game().get_moves().size()), 8);
    QVERIFY(timer.elapsed() > 800);
    // Now it is the turn of the human
    QCOMPARE(board.get_game().get_current_player(), Square::circle);
  }

  /// Tests R4.1: The game starts with a menu that has the buttons 'Start', 'About' and 'Quit'
  void game_starts_with_a_menu()
  {
    QtTicTacToeWindow window;
    window.show();
    for (const QString text: { "Start", "About", "Quit" }) QVERIFY2(get_button(window, text), qPrintable(text));
    get_button(window, "Start")->click();
    QVERIFY(get_board(window).isVisible());
    QVERIFY(!get_button(window, "Quit"));
    QTest::keyClick(&window, Qt::Key_Escape);
    get_button(window, "Quit")->click();
    QVERIFY(!window.isVisible());
  }

  /// Tests R4.2: In the menu, one can click on who plays the cross and the circle: a human or a computer that is easy, medium or hard
  void players_can_be_picked()
  {
    QtTicTacToeWindow window;
    window.show();
    QCOMPARE(window.get_players(), humans);
    const auto buttons = window.findChildren<QToolButton *>();
    for (int i = 0; i != 2; ++i)
    {
      for (const PlayerType type: { PlayerType::easy, PlayerType::medium, PlayerType::hard, PlayerType::human })
      {
        const QImage before{buttons[i]->icon().pixmap(50, 50).toImage()};
        buttons[i]->click();
        QCOMPARE(window.get_players()[i], type);
        QCOMPARE(window.get_players()[1 - i], PlayerType::human);
        QCOMPARE(buttons[i]->text(), to_text(type));
        // There is a picture of a human and of a computer
        QCOMPARE(buttons[i]->icon().pixmap(50, 50).toImage() != before, type == PlayerType::easy || type == PlayerType::human);
      }
    }
    // The game uses these
    buttons[0]->click();
    get_button(window, "Start")->click();
    click(get_board(window), {0, 0});
    QCOMPARE(get_board(window).get_game().get_square({0, 0}), Square::empty);
  }

  /// Tests R4.3: The board looks like it is drawn by hand with a black marker on white paper
  void board_is_black_on_white()
  {
    QtTicTacToeBoard board;
    board.resize(300, 300);
    board.start(humans);
    click(board, {0, 0});
    click(board, {1, 1});
    const QImage image{board.grab().toImage()};
    // The middle of the cross, of the circle and of an empty square
    QCOMPARE(image.pixelColor(50, 50), QColor(Qt::black));
    QCOMPARE(image.pixelColor(150, 150), QColor(Qt::white));
    QCOMPARE(image.pixelColor(150, 126), QColor(Qt::black));
    QCOMPARE(image.pixelColor(250, 250), QColor(Qt::white));
    QCOMPARE(image.pixelColor(2, 2), QColor(Qt::white));
    // The lines are crooked: that at the left goes from right to left
    const auto get_line_x = [&](const int y)
    {
      int x{80};
      while (image.pixelColor(x, y) != QColor(Qt::black)) ++x;
      return x;
    };
    QVERIFY(get_line_x(90) > get_line_x(285));
  }

  /// Tests R4.4: The board scales to the size of the window
  void board_scales()
  {
    for (const QSize& size: { QSize(100, 200), QSize(600, 300) })
    {
      QtTicTacToeBoard board;
      board.resize(size);
      board.start(humans);
      click(board, {2, 2});
      QCOMPARE(board.get_game().get_square({2, 2}), Square::cross);
      QCOMPARE(board.grab().toImage().pixelColor(size.width() * 5 / 6, size.height() * 5 / 6), QColor(Qt::black));
    }
  }

  /// Tests R4.5: At the end, the game shows who has won or that it is a draw. Then, one can play again or go back to the menu
  void game_shows_who_has_won()
  {
    QtTicTacToeWindow window;
    window.show();
    get_button(window, "Start")->click();
    std::set<qint64> pictures;
    for (const std::vector<Move>& moves: { cross_wins, circle_wins, draw })
    {
      for (const Move& move: moves) click(get_board(window), move);
      QVERIFY(!get_board(window).isVisible());
      const bool is_draw{moves.size() == draw.size()};
      QVERIFY(get_text(window).contains(is_draw ? "Draw" : "Victory!"));
      for (const QLabel * const label: window.findChildren<QLabel *>())
      {
        if (label->isVisible() && !label->pixmap().isNull()) pictures.insert(label->pixmap().cacheKey());
      }
      get_button(window, "Again")->click();
      QVERIFY(get_board(window).isVisible());
      QCOMPARE(static_cast<int>(get_board(window).get_game().get_moves().size()), 9);
    }
    // A cross and a circle
    QCOMPARE(static_cast<int>(pictures.size()), 2);
    for (const Move& move: cross_wins) click(get_board(window), move);
    get_button(window, "Menu")->click();
    QVERIFY(get_button(window, "Start"));
  }

  /// Tests R4.6: Pressing Escape goes back to the menu
  void escape_goes_back_to_the_menu()
  {
    QtTicTacToeWindow window;
    window.show();
    for (const QString page: { "Start", "About" })
    {
      get_button(window, page)->click();
      QTest::keyClick(&window, Qt::Key_X);
      QVERIFY(!get_button(window, page));
      QTest::keyClick(&window, Qt::Key_Escape);
      QVERIFY(get_button(window, page));
    }
  }

  /// Tests R4.7: 'About' shows the version of the game, its history and its license
  void about_shows_the_version()
  {
    QtTicTacToeWindow window;
    window.show();
    get_button(window, "About")->click();
    const QString text{get_text(window)};
    const QString version{QtTicTacToeWindow::get_version()};
    QVERIFY(text.contains("Tic-Tac-Toe " + version));
    QVERIFY(text.contains(": " + version + ":"));
    QVERIFY(text.contains("1.0: initial version"));
    QVERIFY(text.contains("GPL 3.0"));
    get_button(window, "Back")->click();
    QVERIFY(get_button(window, "About"));
  }

  /// Tests R5.1: The code is at <https://github.com/richelbilderbeek/TicTacToe>
  void code_is_on_github()
  {
    QVERIFY(read("zensical.toml").contains("repo_url = \"https://github.com/richelbilderbeek/TicTacToe\""));
  }

  /// Tests R5.2: Written in C++17
  void code_is_cpp17()
  {
    QCOMPARE(__cplusplus / 100, 2017L);
  }

  /// Tests R5.3: The game uses Qt 6
  void game_uses_qt6()
  {
    QCOMPARE(QT_VERSION_MAJOR, 6);
    QVERIFY(read("TicTacToe.pro").contains("lessThan(QT_MAJOR_VERSION, 6): error"));
  }

  /// Tests R5.4: The game is free software, with the GPL 3.0 license
  void license_is_gpl3()
  {
    QVERIFY(read("LICENSE").contains("GNU GENERAL PUBLIC LICENSE"));
    QVERIFY(read("LICENSE").contains("Version 3"));
  }

  /// Tests R5.5: Tic-Tac-Toe has a 100% code coverage
  void code_coverage_is_complete()
  {
    // No line of the code is excluded from being measured
    QDir folder{QDir::current()};
    while (!folder.exists("docs/requirements.md")) QVERIFY(folder.cdUp());
    for (const QString& filename: folder.entryList({"*.cpp", "*.h"}))
    {
      if (filename.endsWith("_test.cpp")) continue;
      QVERIFY2(!read(filename).contains("_EXCL_"), qPrintable(filename));
      QVERIFY2(!read(".github/workflows/check_build.yaml").contains(filename), qPrintable(filename));
    }
    const QString script{read(".github/workflows/check_build.yaml")};
    for (const QString text: { "--fail-under-line 100", "--fail-under-branch 100", "start_and_close_game.sh" })
    {
      QVERIFY2(script.contains(text), qPrintable(text));
    }
  }

  /// Tests R5.6: The proof of a requirement that is tested by code is a direct link to its test
  void requirements_link_to_their_test()
  {
    const auto tests = find_requirement_tests();
    for (const requirement& r: read_requirements())
    {
      if (r.status != "Done" || untestable_requirements.count(r.id)) continue;
      const auto test = tests.find(r.id);
      QVERIFY2(test != tests.end(), qPrintable(r.id));
      // If this fails, run 'scripts/update_requirements_proof.py'
      QVERIFY2(r.proof.contains("/blob/main/" + test->second + ")"), qPrintable(r.id));
    }
  }

  /// Tests R6.1: The game is cross-platform: it runs on Linux and Windows
  void game_runs_on_linux_and_windows()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_desktop:"));
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_windows:"));
  }

  /// Tests R6.2: The Windows version can be downloaded and runs without installing Qt
  void windows_version_is_self_contained()
  {
    QVERIFY(read("docs/README.md").contains("tictactoe_windows.zip"));
    QVERIFY(read(".github/workflows/build_game.yaml").contains("keep running without Qt being installed"));
  }

  /// Tests R6.3: The game can be played in a web browser
  void game_can_be_played_in_a_browser()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_wasm:"));
    QVERIFY(read("docs/play.md").contains("<iframe src=\"game/tictactoe.html\""));
  }

  /// Tests R6.4: The game can be played on itch.io
  void game_is_on_itch()
  {
    QVERIFY(read("docs/README.md").contains("https://richelbilderbeek.itch.io/tictactoe"));
  }

  /// Tests R6.5: Every change to the game is uploaded to itch.io automatically
  void game_is_uploaded_to_itch()
  {
    QVERIFY(read(".github/workflows/release_itch.yaml").contains("workflow_run:"));
    QVERIFY(read(".github/workflows/release_itch.yaml").contains("butler push"));
  }

  /// Tests R6.6: The game can be downloaded as a Debian package
  void game_is_a_debian_package()
  {
    QVERIFY(read("docs/README.md").contains("https://richelbilderbeek.github.io/TicTacToe/tictactoe.deb"));
    QVERIFY(read("debian/control").contains("Package: tic-tac-toe"));
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("name: tictactoe_debian"));
  }

  /// Tests R7.1: A CI script checks that the game builds and that its tests pass
  void ci_builds_and_tests()
  {
    QVERIFY(read(".github/workflows/check_build.yaml").contains("qmake6 TicTacToe.pro"));
    QVERIFY(read(".github/workflows/check_build.yaml").contains("./tictactoe_test"));
  }

  /// Tests R7.2: A CI script checks that the code coverage is 100%
  void ci_checks_coverage()
  {
    QVERIFY(read(".github/workflows/check_build.yaml").contains("Measure code coverage, fail if below 100%"));
  }

  /// Tests R7.3: A CI script checks that the desktop versions start and keep running
  void ci_starts_the_desktop_versions()
  {
    QCOMPARE(read(".github/workflows/build_game.yaml").count("The game must start and keep running"), 2);
  }

  /// Tests R7.4: A CI script checks that the browser version works, by playing it in a browser
  void ci_plays_the_browser_version()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("python scripts/test_play_page.py"));
  }

  /// Tests R7.5: A CI script checks the style of all Markdown files
  void ci_checks_markdown()
  {
    QVERIFY(read(".github/workflows/check_markdown.yaml").contains("markdownlint"));
  }

  /// Tests R7.6: A CI script checks the spelling of all Markdown files
  void ci_checks_spelling()
  {
    QVERIFY(read(".github/workflows/check_spelling.yaml").contains("pyspelling"));
  }

  /// Tests R7.7: A CI script checks for broken links
  void ci_checks_links()
  {
    QVERIFY(read(".github/workflows/check_links.yaml").contains("link-check"));
  }

  /// Tests R7.8: A CI script checks that the Debian package installs, runs and uninstalls
  void ci_checks_the_debian_package()
  {
    const QString script{read(".github/workflows/build_game.yaml")};
    for (const QString text: { "\"debian:13\"", "\"ubuntu:24.04\"", "The package must install",
      "The installed game must run on a screen", "The package must uninstall" })
    {
      QVERIFY2(script.contains(text), qPrintable(text));
    }
  }

  /// Tests R7.9: The game's code coverage is displayed as a badge in the root `README.md` file
  void readme_shows_code_coverage_badge()
  {
    const QString readme{read("README.md")};
    QVERIFY(readme.contains("codecov.io/gh/richelbilderbeek/"));
    QVERIFY(readme.contains("badge.svg"));
  }

  /// Tests R8.1: There is a Zensical website about the game, that is updated by a CI script
  void website_is_updated_by_ci()
  {
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("zensical build"));
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("actions/deploy-pages"));
  }

  /// Tests R8.2: The 'Play' page has the game, playable in the browser
  void play_page_has_the_game()
  {
    QVERIFY(read("zensical.toml").contains("\"play.md\""));
    QVERIFY(read("docs/play.md").contains("<iframe"));
  }

  /// Tests R8.3: The 'Devlog' page has the posts of the devlog on itch.io, newest first
  void devlog_is_newest_first()
  {
    const QStringList dates{find_all(read("docs/devlog.md"), R"(^(\d{4}-\d{2}-\d{2})\. )")};
    QVERIFY(!dates.isEmpty());
    QVERIFY(std::is_sorted(dates.rbegin(), dates.rend()));
  }

  /// Tests R8.4: The visitors of each page are counted with GoatCounter, without using cookies
  void visitors_are_counted()
  {
    QVERIFY(read("zensical.toml").contains("javascripts/goatcounter.js"));
    QVERIFY(read("docs/javascripts/goatcounter.js").contains("goatcounter.com"));
  }

  /// Tests R8.5: The 'Screenshots' page shows screenshots of new features in later releases
  void screenshots_page_shows_new_features()
  {
    QVERIFY(read("zensical.toml").contains("{ \"Screenshots\" = \"screenshots.md\" }"));
    const QString page{read("docs/screenshots.md")};
    const QStringList versions{find_all(page, R"(^## (Next version|Version \d+\.\d+)$)")};
    QVERIFY(versions.size() > 1);
    // Each version says what is new and shows it
    for (const QString& section: page.split("\n## ").mid(1))
    {
      QVERIFY2(section.contains("\nNew: "), qPrintable(section));
      const QStringList pictures{find_all(section, R"(!\[[^\]]+\]\(([^)]+)\))")};
      QVERIFY2(!pictures.isEmpty(), qPrintable(section));
      for (const QString& picture: pictures) QVERIFY(!read_bytes("docs/" + picture).isEmpty());
    }
  }

  /// Tests R8.6: The website matches the theme of the game and uses in-game sprites
  void website_uses_in_game_sprites()
  {
    QVERIFY(read("zensical.toml").contains("\"stylesheets/tictactoe.css\""));
    const QString style{read("docs/stylesheets/tictactoe.css")};
    for (const QString sprite: { "X_big.png", "O_big.png" })
    {
      QVERIFY2(style.contains("../pics/" + sprite), qPrintable(sprite));
      QVERIFY2(read_bytes("docs/pics/" + sprite) == read_bytes(sprite), qPrintable(sprite));
    }
    // The gradient of the menu
    QVERIFY(read("qttictactoewindow.cpp").contains("stop: 0 #808080, stop: 1 #ffffff"));
    QVERIFY(style.contains("linear-gradient(to bottom right, #808080, #ffffff)"));
  }
};

QTEST_MAIN(tictactoe_test)
#include "tictactoe_test.moc"
