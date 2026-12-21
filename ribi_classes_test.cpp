// Tests for the shared classes in ribi_classes
#include <iostream>
#include <sstream>
#include <stdexcept>

#include <boost/test/unit_test.hpp>

#include "about.h"
#include "help.h"
#include "menudialog.h"

using namespace ribi;

namespace {

///A minimal menu, to test the default command-line options
struct TestMenuDialog final : public MenuDialog
{
  About GetAbout() const noexcept override
  {
    return About("Author", "Title", "Description", "Today", "2026", "https://example.com", GetVersion(), GetVersionHistory());
  }
  Help GetHelp() const noexcept override
  {
    return Help("Title", "Description", { Help::Option('x', "extra", "an extra option") }, { "Title -x" });
  }
  std::string GetVersion() const noexcept override { return "1.0"; }
  std::vector<std::string> GetVersionHistory() const noexcept override { return { "2026-01-01: version 1.0" }; }
  int m_n_specific{0};
  private:
  int ExecuteSpecific(const std::vector<std::string>&) noexcept override { ++m_n_specific; return 42; }
};

///Collects std::cout
struct CoutCatcher
{
  CoutCatcher() : m_out{}, m_old{std::cout.rdbuf(m_out.rdbuf())} {}
  CoutCatcher(const CoutCatcher&) = delete;
  CoutCatcher& operator=(const CoutCatcher&) = delete;
  ~CoutCatcher() { std::cout.rdbuf(m_old); }
  std::string Get() const { return m_out.str(); }
  private:
  std::ostringstream m_out;
  std::streambuf * const m_old;
};

} //~namespace

BOOST_AUTO_TEST_CASE(ribi_about_creates_texts)
{
  About a{TestMenuDialog().GetAbout()};
  a.AddLibrary("Test library version: 1.0");
  BOOST_CHECK(!a.CreateAboutText().empty());
  BOOST_CHECK_EQUAL(a.CreateLibrariesUsedText().size(), 5);
  BOOST_CHECK(!a.CreateLicenceText().empty());
  BOOST_CHECK_EQUAL(a.CreateVersionHistory().size(), 3);
  BOOST_CHECK_EQUAL(a.GetAuthor(), "Author");
  BOOST_CHECK_EQUAL(a.GetDefaultAuthor(), "Richel Bilderbeek");
  BOOST_CHECK_EQUAL(a.GetFileDescription(), "Description");
  BOOST_CHECK_EQUAL(a.GetFileTitle(), "Title");
  BOOST_CHECK_EQUAL(a.GetProgrammedAt(), "Today");
  BOOST_CHECK_EQUAL(a.GetUrl(), "https://example.com");
  BOOST_CHECK_EQUAL(a.GetYears(), "2026");
  BOOST_CHECK_EQUAL(a.GetVersion(), "1.0");
  BOOST_CHECK_EQUAL(a.GetVersionHistory().size(), 1);
}

BOOST_AUTO_TEST_CASE(ribi_help_rejects_bad_options)
{
  //Too long to fit on a line
  BOOST_CHECK_THROW(Help::Option('x', "extra", std::string(100, 'x')), std::invalid_argument);
  //Same short option as a default one
  BOOST_CHECK_THROW(Help("T", "D", { Help::Option('a', "extra", "x") }, {}), std::invalid_argument);
  //Same long option as a default one
  BOOST_CHECK_THROW(Help("T", "D", { Help::Option('x', "about", "x") }, {}), std::invalid_argument);
  std::stringstream s;
  s << TestMenuDialog().GetHelp();
  BOOST_CHECK(s.str().find("--extra") != std::string::npos);
}

BOOST_AUTO_TEST_CASE(ribi_menu_dialog_handles_default_options)
{
  TestMenuDialog d;
  const char * const argv[] = { "test", "--about" };
  BOOST_CHECK_EQUAL(MenuDialog::ConvertArguments(2, argv).size(), 2);
  for (const char * const arg: { "--about", "--help", "--history", "--licence", "--version" })
  {
    CoutCatcher c;
    BOOST_CHECK_EQUAL(d.Execute({ "test", arg }), 0);
    BOOST_CHECK(!c.Get().empty());
  }
  BOOST_CHECK_EQUAL(d.m_n_specific, 0);
  BOOST_CHECK_EQUAL(d.Execute({ "test" }), 42);
  BOOST_CHECK_EQUAL(d.Execute({ "test", "--nonsense" }), 42);
  BOOST_CHECK_EQUAL(d.m_n_specific, 2);
}
