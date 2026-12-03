#include <QCoreApplication>
#include <QLocale>
#include <QSettings>
#include <QString>

#include <cstdio>
#include <cstdlib>

#include "language_manager.h"

namespace {

int g_failures = 0;

void check(bool cond, const char *expr, int line) {
  if (!cond) {
    std::fprintf(stderr, "FAIL [line %d]: %s\n", line, expr);
    ++g_failures;
  }
}

#define CHECK(expr) check((expr), #expr, __LINE__)

void testParseLanguageCode() {
  bool ok = false;

  CHECK(LanguageManager::parseLanguageCode(QStringLiteral("en"), &ok) == Language::English);
  CHECK(ok);
  CHECK(LanguageManager::parseLanguageCode(QStringLiteral("EN"), &ok) == Language::English);
  CHECK(ok);
  CHECK(LanguageManager::parseLanguageCode(QStringLiteral("en_US"), &ok) == Language::English);
  CHECK(ok);
  CHECK(LanguageManager::parseLanguageCode(QStringLiteral("en-US"), &ok) == Language::English);
  CHECK(ok);

  CHECK(LanguageManager::parseLanguageCode(QStringLiteral("zh"), &ok) == Language::ChineseSimplified);
  CHECK(ok);
  CHECK(LanguageManager::parseLanguageCode(QStringLiteral("ZH"), &ok) == Language::ChineseSimplified);
  CHECK(ok);
  CHECK(LanguageManager::parseLanguageCode(QStringLiteral("zh_CN"), &ok) == Language::ChineseSimplified);
  CHECK(ok);
  CHECK(LanguageManager::parseLanguageCode(QStringLiteral("zh-CN"), &ok) == Language::ChineseSimplified);
  CHECK(ok);
  CHECK(LanguageManager::parseLanguageCode(QStringLiteral("zh_Hans"), &ok) == Language::ChineseSimplified);
  CHECK(ok);
  CHECK(LanguageManager::parseLanguageCode(QStringLiteral("zh-Hans"), &ok) == Language::ChineseSimplified);
  CHECK(ok);

  LanguageManager::parseLanguageCode(QStringLiteral(""), &ok);
  CHECK(!ok);
  LanguageManager::parseLanguageCode(QStringLiteral("fr"), &ok);
  CHECK(!ok);
  LanguageManager::parseLanguageCode(QStringLiteral("invalid"), &ok);
  CHECK(!ok);

  CHECK(LanguageManager::languageCode(Language::English) == QStringLiteral("en"));
  CHECK(LanguageManager::languageCode(Language::ChineseSimplified) == QStringLiteral("zh_CN"));
}

void testDetectSystemLanguage() {
  const QLocale zhCN(QLocale::Chinese, QLocale::China);
  const QLocale enUS(QLocale::English, QLocale::UnitedStates);
  const QLocale deDE(QLocale::German, QLocale::Germany);

  CHECK(LanguageManager::detectSystemLanguage(zhCN) == Language::ChineseSimplified);
  CHECK(LanguageManager::detectSystemLanguage(enUS) == Language::English);
  CHECK(LanguageManager::detectSystemLanguage(deDE) == Language::English);
}

void testResolveStartupLanguage() {
  const QLocale zhCN(QLocale::Chinese, QLocale::China);
  const QLocale enUS(QLocale::English, QLocale::UnitedStates);
  bool cliValid = false;

  // CLI overrides saved and system locale
  CHECK(LanguageManager::resolveStartupLanguage(
            QStringLiteral("en"), QStringLiteral("zh_CN"), zhCN, &cliValid) == Language::English);
  CHECK(cliValid);

  CHECK(LanguageManager::resolveStartupLanguage(
            QStringLiteral("zh-CN"), QStringLiteral("en"), enUS, &cliValid) == Language::ChineseSimplified);
  CHECK(cliValid);

  // Saved overrides system locale when CLI is empty
  CHECK(LanguageManager::resolveStartupLanguage(
            QString(), QStringLiteral("zh_CN"), enUS, &cliValid) == Language::ChineseSimplified);
  CHECK(cliValid);

  CHECK(LanguageManager::resolveStartupLanguage(
            QString(), QStringLiteral("en"), zhCN, &cliValid) == Language::English);
  CHECK(cliValid);

  // System locale fallback when both CLI and saved are empty
  CHECK(LanguageManager::resolveStartupLanguage(
            QString(), QString(), zhCN, &cliValid) == Language::ChineseSimplified);
  CHECK(cliValid);

  CHECK(LanguageManager::resolveStartupLanguage(
            QString(), QString(), enUS, &cliValid) == Language::English);
  CHECK(cliValid);

  // Invalid CLI falls back to saved, and sets cliValid = false
  CHECK(LanguageManager::resolveStartupLanguage(
            QStringLiteral("fr"), QStringLiteral("zh_CN"), enUS, &cliValid) == Language::ChineseSimplified);
  CHECK(!cliValid);

  // Invalid CLI with empty saved falls back to system locale
  CHECK(LanguageManager::resolveStartupLanguage(
            QStringLiteral("xx"), QString(), zhCN, &cliValid) == Language::ChineseSimplified);
  CHECK(!cliValid);

  // Empty CLI with invalid saved falls back to system locale
  CHECK(LanguageManager::resolveStartupLanguage(
            QString(), QStringLiteral("bad"), zhCN, &cliValid) == Language::ChineseSimplified);
  CHECK(cliValid);
}

void testRuntimeSwitchingAndPersistence() {
  const QString testOrg = QStringLiteral("RoboCupTest");
  const QString testApp = QStringLiteral("ssl-vision-test-i18n");

  {
    QSettings s(testOrg, testApp);
    s.clear();
    s.sync();
  }

  auto &mgr = LanguageManager::instance();
  mgr.setSettingsScope(testOrg, testApp);

  int signalCount = 0;
  Language lastSignalLang = Language::English;
  QObject::connect(&mgr, &LanguageManager::languageChanged, [&](Language lang) {
    ++signalCount;
    lastSignalLang = lang;
  });

  // Start in English via initialize("en") (persist=false)
  mgr.initialize(QStringLiteral("en"));
  CHECK(mgr.currentLanguage() == Language::English);
  CHECK(QCoreApplication::translate("MainWindow", "Language") == QStringLiteral("Language"));
  {
    QSettings s(testOrg, testApp);
    CHECK(!s.contains(QStringLiteral("UI/language")));
  }

  // Switch to Chinese without persisting
  signalCount = 0;
  CHECK(mgr.setLanguage(Language::ChineseSimplified, false));
  CHECK(mgr.currentLanguage() == Language::ChineseSimplified);
  CHECK(signalCount == 1);
  CHECK(lastSignalLang == Language::ChineseSimplified);
  CHECK(QCoreApplication::translate("MainWindow", "Language") == QString::fromUtf8("语言"));
  CHECK(QCoreApplication::translate("VarTypes", "Variable") == QString::fromUtf8("变量"));
  CHECK(QCoreApplication::translate("VarTypes", "Value") == QString::fromUtf8("值"));
  {
    QSettings s(testOrg, testApp);
    CHECK(!s.contains(QStringLiteral("UI/language")));
  }

  // Redundant switch to Chinese with persist=true should persist without re-emitting signal
  signalCount = 0;
  CHECK(mgr.setLanguage(Language::ChineseSimplified, true));
  CHECK(signalCount == 0);
  {
    QSettings s(testOrg, testApp);
    CHECK(s.value(QStringLiteral("UI/language")).toString() == QStringLiteral("zh_CN"));
  }

  // Switch back to English with persist=true
  signalCount = 0;
  CHECK(mgr.setLanguage(Language::English, true));
  CHECK(mgr.currentLanguage() == Language::English);
  CHECK(signalCount == 1);
  CHECK(lastSignalLang == Language::English);
  CHECK(QCoreApplication::translate("MainWindow", "Language") == QStringLiteral("Language"));
  {
    QSettings s(testOrg, testApp);
    CHECK(s.value(QStringLiteral("UI/language")).toString() == QStringLiteral("en"));
  }

  // initialize() reads persisted "en"
  mgr.setLanguage(Language::ChineseSimplified, false);
  CHECK(mgr.currentLanguage() == Language::ChineseSimplified);
  mgr.initialize();
  CHECK(mgr.currentLanguage() == Language::English);
  CHECK(QCoreApplication::translate("MainWindow", "Language") == QStringLiteral("Language"));

  // Cleanup test settings
  {
    QSettings s(testOrg, testApp);
    s.clear();
    s.sync();
  }
}

}  // namespace

int main(int argc, char **argv) {
  QCoreApplication app(argc, argv);

  testParseLanguageCode();
  testDetectSystemLanguage();
  testResolveStartupLanguage();
  testRuntimeSwitchingAndPersistence();

  if (g_failures == 0) {
    std::printf("ALL test_i18n CHECKS PASSED\n");
    return EXIT_SUCCESS;
  }
  std::fprintf(stderr, "test_i18n FAILED with %d failure(s)\n", g_failures);
  return EXIT_FAILURE;
}
