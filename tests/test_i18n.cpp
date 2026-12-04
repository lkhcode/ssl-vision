#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QLineEdit>
#include <QLocale>
#include <QPushButton>
#include <QSettings>
#include <QString>
#include <QTreeView>

#include <cstdio>
#include <cstdlib>

#include "VarTreeModel.h"
#include "VarTreeView.h"
#include "VarTypes.h"
#include "VarXML.h"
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
  const QMetaObject::Connection conn =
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

  QObject::disconnect(conn);

  // Cleanup test settings
  {
    QSettings s(testOrg, testApp);
    s.clear();
    s.sync();
  }
}

void testVarTreeTranslationAndXmlInvariance() {
  auto &mgr = LanguageManager::instance();
  mgr.setLanguage(Language::English, false);
  QCoreApplication::processEvents();

  VarTypes::VarList root("Vision System");
  auto *trigger = new VarTypes::VarTrigger("Save Settings", "Save Settings!");
  auto *thread0 = new VarTypes::VarList("Thread 0");
  root.addChild(trigger);
  root.addChild(thread0);

  VarTypes::VarTreeModel model;
  VarTypes::VarTreeView view(&model);
  model.setRootItem(&root);

  QTreeView *tw = view.findChild<QTreeView *>();
  CHECK(tw != nullptr);

  QStandardItem *rootItem = model.invisibleRootItem()->child(0, 0);
  CHECK(rootItem != nullptr);
  QStandardItem *triggerCol0 = rootItem->child(0, 0);
  QStandardItem *triggerCol1 = rootItem->child(0, 1);
  QStandardItem *thread0Col0 = rootItem->child(1, 0);
  CHECK(triggerCol0 != nullptr);
  CHECK(triggerCol1 != nullptr);
  CHECK(thread0Col0 != nullptr);

  if (tw != nullptr && triggerCol1 != nullptr) {
    if (tw->indexWidget(triggerCol1->index()) == nullptr) {
      tw->openPersistentEditor(triggerCol1->index());
    }
  }
  QPushButton *triggerBtn =
      (tw != nullptr && triggerCol1 != nullptr)
          ? qobject_cast<QPushButton *>(tw->indexWidget(triggerCol1->index()))
          : nullptr;
  CHECK(triggerBtn != nullptr);

  QLineEdit *searchEdit = view.findChild<QLineEdit *>();
  CHECK(searchEdit != nullptr);

  // Switch to Chinese Simplified
  CHECK(mgr.setLanguage(Language::ChineseSimplified, false));
  QCoreApplication::processEvents();

  CHECK(model.horizontalHeaderItem(0) != nullptr &&
        model.horizontalHeaderItem(0)->text() == QString::fromUtf8("变量"));
  CHECK(model.horizontalHeaderItem(1) != nullptr &&
        model.horizontalHeaderItem(1)->text() == QString::fromUtf8("值"));

  CHECK(rootItem->text() == QString::fromUtf8("视觉系统"));
  CHECK(root.getName() == "Vision System");
  CHECK(triggerCol0->text() == QString::fromUtf8("保存设置"));
  CHECK(trigger->getName() == "Save Settings");
  CHECK(thread0Col0->text() == QStringLiteral("Thread 0"));
  CHECK(thread0->getName() == "Thread 0");

  CHECK(triggerBtn != nullptr && triggerBtn->text() == QString::fromUtf8("保存设置"));
  CHECK(trigger->getLabel() == "Save Settings!");

  CHECK(searchEdit != nullptr &&
        searchEdit->placeholderText() == QString::fromUtf8("搜索设置..."));

  // Bilingual search: both English key and translated Chinese display name find root
  QList<VarTypes::VarItem *> enHits = model.findItems(QStringLiteral("Vision"), false);
  QList<VarTypes::VarItem *> zhHits = model.findItems(QString::fromUtf8("视觉"), false);
  CHECK(enHits.size() == 1 && enHits[0]->getVarType() == &root);
  CHECK(zhHits.size() == 1 && zhHits[0]->getVarType() == &root);

  // XML invariance check while in Chinese
  const QString tmpXmlPath =
      QDir::temp().filePath(QStringLiteral("ssl_vision_test_i18n_vartree.xml"));
  QFile::remove(tmpXmlPath);
  VarTypes::VarXML::write(&root, tmpXmlPath.toStdString());
  {
    QFile xmlFile(tmpXmlPath);
    CHECK(xmlFile.open(QIODevice::ReadOnly | QIODevice::Text));
    const QString xmlContent = QString::fromUtf8(xmlFile.readAll());
    CHECK(xmlContent.contains(QStringLiteral("name='Vision System'")) ||
          xmlContent.contains(QStringLiteral("name=\"Vision System\"")));
    CHECK(xmlContent.contains(QStringLiteral("name='Save Settings'")) ||
          xmlContent.contains(QStringLiteral("name=\"Save Settings\"")));
  }
  QFile::remove(tmpXmlPath);

  // Switch back to English
  CHECK(mgr.setLanguage(Language::English, false));
  QCoreApplication::processEvents();

  CHECK(model.horizontalHeaderItem(0) != nullptr &&
        model.horizontalHeaderItem(0)->text() == QStringLiteral("Variable"));
  CHECK(model.horizontalHeaderItem(1) != nullptr &&
        model.horizontalHeaderItem(1)->text() == QStringLiteral("Value"));
  CHECK(rootItem->text() == QStringLiteral("Vision System"));
  CHECK(triggerCol0->text() == QStringLiteral("Save Settings"));
  CHECK(triggerBtn != nullptr && triggerBtn->text() == QStringLiteral("Save Settings!"));
  CHECK(searchEdit != nullptr &&
        searchEdit->placeholderText() == QStringLiteral("Search settings..."));
}

bool containsChineseChar(const QString &s) {
  for (const QChar ch : s) {
    const ushort u = ch.unicode();
    if (u >= 0x4E00 && u <= 0x9FFF) {
      return true;
    }
  }
  return false;
}

void testTranslationCatalogCoverage() {
  auto &mgr = LanguageManager::instance();
  CHECK(mgr.setLanguage(Language::ChineseSimplified, false));
  QCoreApplication::processEvents();

  struct Sample {
    const char *context;
    const char *source;
  };

  // Representative key strings across all contexts in vision_zh_CN.ts
  // (Note: LUTWidget translates channel labels via the LUTColor context.)
  const Sample samples[] = {
      {"MainWindow", "Language"},
      {"VideoWidget", "Video Display"},
      {"VideoWidget", "Toggle Fullscreen (Ctrl-f)"},
      {"VideoWidget", "Capture: %1 fps | Display: %2 fps | %3 its/s"},
      {"GLWidget", "Save Image... (Ctrl-s)"},
      {"GLWidget", "Zoom to Fit (Space)"},
      {"GLLUTWidget", "Display Background"},
      {"GLLUTWidget", "Exclusive Channel Mode"},
      {"AutomatedColorCalibWidget", "Calibration Steps"},
      {"AutomatedColorCalibWidget", "Initialize LUT"},
      {"PluginAutoColorCalibration", "Samples Captured: %1"},
      {"MaskWidget", "Clear mask"},
      {"MaskWidget", "Vision Mask"},
      {"CameraCalibrationWidget", "Do full calibration"},
      {"CameraCalibrationWidget", "Root Mean Squared Error (RMSE): "},
      {"CameraIntrinsicCalibrationWidget", "Pattern Configuration"},
      {"CameraIntrinsicCalibrationWidget", "Load saved images"},
      {"PluginDVRWidget", "DVR Recorder Mode"},
      {"PluginDVRWidget", "Record and Playback"},
      {"PluginDVR", "Warning! FPS limiter not enabled!"},
      {"PluginDVR", "Running Playback at Frame %1/%2 (%3%)."},
      {"TimeWidget", "TimeControl"},
      {"PluginName", "Camera Calibration"},
      {"PluginName", "YUV Calibration"},
      {"PluginName", "DetectBalls"},
      {"PluginName", "DetectRobots"},
      {"PluginName", "Visualization"},
      {"LUTColor", "Field Green"},
      {"LUTColor", "Orange"},
      {"LUTColor", "Yellow"},
      {"LUTColor", "Blue"},
      {"LUTColor", "<Clear>"},
      {"VarTypes", "Vision System"},
      {"VarTypes", "Field Configuration"},
      {"VarTypes", "Capture Settings"},
      {"VarTypes", "Camera Parameters"},
      {"VarTypes", "Intrinsic Parameters"},
      {"VarTypes", "Extrinsic Parameters"},
      {"VarTypes", "HikMvCam"},
      {"VarTypes", "Daheng"},
      {"VarTypes", "Blue Team"},
      {"VarTypes", "Yellow Team"},
      {"VarTypes", "Save Settings"},
      {"VarTypes", "Save Settings!"},
  };

  for (const Sample &s : samples) {
    const QString translated = QCoreApplication::translate(s.context, s.source);
    const QString sourceStr = QString::fromUtf8(s.source);
    if (translated.isEmpty() || translated == sourceStr || !containsChineseChar(translated)) {
      std::fprintf(stderr, "FAIL [catalog coverage]: [%s] '%s' -> '%s'\n",
                   s.context, s.source, translated.toUtf8().constData());
      ++g_failures;
    }
  }

  // Dynamic thread names and kept-English product names must remain untranslated
  CHECK(QCoreApplication::translate("VarTypes", "Thread 0") == QStringLiteral("Thread 0"));
  CHECK(QCoreApplication::translate("VarTypes", "Distributor Thread") ==
        QStringLiteral("Distributor Thread"));
  CHECK(QCoreApplication::translate("MainWindow", "SSL-Vision System, released as GPLv3") ==
        QStringLiteral("SSL-Vision System, released as GPLv3"));
  CHECK(QCoreApplication::translate("VarTypes", "RoboCup SSL Multi-Cam") ==
        QStringLiteral("RoboCup SSL Multi-Cam"));

  // Verify user-specified terminology
  CHECK(QCoreApplication::translate("VarTypes", "HikMvCam") ==
        QString::fromUtf8("海康威视 (HikMvCam)"));
  CHECK(QCoreApplication::translate("PluginName", "DetectBalls") ==
        QString::fromUtf8("球检测"));
  CHECK(QCoreApplication::translate("VarTypes", "Ball Detection") ==
        QString::fromUtf8("球检测"));
  CHECK(QCoreApplication::translate("PluginName", "Mask") ==
        QString::fromUtf8("遮罩(Mask)"));
  CHECK(QCoreApplication::translate("VarTypes", "Camera Calibrator") ==
        QString::fromUtf8("相机标定"));

  // Restore English
  CHECK(mgr.setLanguage(Language::English, false));
  QCoreApplication::processEvents();
}

}  // namespace

int main(int argc, char **argv) {
  QApplication app(argc, argv);

  testParseLanguageCode();
  testDetectSystemLanguage();
  testResolveStartupLanguage();
  testRuntimeSwitchingAndPersistence();
  testVarTreeTranslationAndXmlInvariance();
  testTranslationCatalogCoverage();

  if (g_failures == 0) {
    std::printf("ALL test_i18n CHECKS PASSED\n");
    return EXIT_SUCCESS;
  }
  std::fprintf(stderr, "test_i18n FAILED with %d failure(s)\n", g_failures);
  return EXIT_FAILURE;
}
