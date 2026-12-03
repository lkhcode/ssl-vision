#include "language_manager.h"

#include <QCoreApplication>
#include <QLibraryInfo>
#include <QSettings>

#include <cstdio>

LanguageManager::LanguageManager(QObject *parent)
    : QObject(parent),
      settings_org_(QStringLiteral("RoboCup")),
      settings_app_(QStringLiteral("ssl-vision")),
      current_language_(Language::English),
      initialized_(false),
      app_translator_installed_(false),
      qt_translator_installed_(false) {}

LanguageManager &LanguageManager::instance() {
  static LanguageManager mgr;
  return mgr;
}

Language LanguageManager::parseLanguageCode(const QString &code, bool *ok) {
  const QString normalized = code.trimmed().toLower();
  if (normalized == QLatin1String("en") ||
      normalized == QLatin1String("en_us") ||
      normalized == QLatin1String("en-us")) {
    if (ok) {
      *ok = true;
    }
    return Language::English;
  }
  if (normalized == QLatin1String("zh") ||
      normalized == QLatin1String("zh_cn") ||
      normalized == QLatin1String("zh-cn") ||
      normalized == QLatin1String("zh_hans") ||
      normalized == QLatin1String("zh-hans")) {
    if (ok) {
      *ok = true;
    }
    return Language::ChineseSimplified;
  }
  if (ok) {
    *ok = false;
  }
  return Language::English;
}

QString LanguageManager::languageCode(Language lang) {
  switch (lang) {
    case Language::ChineseSimplified:
      return QStringLiteral("zh_CN");
    case Language::English:
    default:
      return QStringLiteral("en");
  }
}

Language LanguageManager::detectSystemLanguage(const QLocale &locale) {
  if (locale.language() == QLocale::Chinese) {
    return Language::ChineseSimplified;
  }
  return Language::English;
}

Language LanguageManager::resolveStartupLanguage(const QString &cliLang,
                                                 const QString &savedLang,
                                                 const QLocale &systemLocale,
                                                 bool *cliValid) {
  const QString trimmedCli = cliLang.trimmed();
  if (!trimmedCli.isEmpty()) {
    bool ok = false;
    const Language parsed = parseLanguageCode(trimmedCli, &ok);
    if (cliValid) {
      *cliValid = ok;
    }
    if (ok) {
      return parsed;
    }
  } else {
    if (cliValid) {
      *cliValid = true;
    }
  }

  const QString trimmedSaved = savedLang.trimmed();
  if (!trimmedSaved.isEmpty()) {
    bool ok = false;
    const Language parsed = parseLanguageCode(trimmedSaved, &ok);
    if (ok) {
      return parsed;
    }
  }

  return detectSystemLanguage(systemLocale);
}

void LanguageManager::setSettingsScope(const QString &org, const QString &app) {
  settings_org_ = org;
  settings_app_ = app;
}

void LanguageManager::initialize(const QString &cliLang) {
  QSettings settings(settings_org_, settings_app_);
  const QString savedLang = settings.value(QStringLiteral("UI/language")).toString();

  bool cliValid = true;
  const Language resolved =
      resolveStartupLanguage(cliLang, savedLang, QLocale::system(), &cliValid);

  if (!cliLang.trimmed().isEmpty() && !cliValid) {
    std::fprintf(stderr,
                 "Warning: unsupported language '%s', falling back to '%s'\n",
                 cliLang.toLocal8Bit().constData(),
                 languageCode(resolved).toLocal8Bit().constData());
  }

  initialized_ = false;
  setLanguage(resolved, false);
}

bool LanguageManager::setLanguage(Language lang, bool persist) {
  const bool translatorsMatch =
      (lang == Language::ChineseSimplified)
          ? app_translator_installed_
          : (!app_translator_installed_ && !qt_translator_installed_);

  if (initialized_ && lang == current_language_ && translatorsMatch) {
    if (persist) {
      QSettings settings(settings_org_, settings_app_);
      settings.setValue(QStringLiteral("UI/language"), languageCode(lang));
      settings.sync();
    }
    return true;
  }

  if (app_translator_installed_) {
    if (QCoreApplication::instance()) {
      QCoreApplication::removeTranslator(&app_translator_);
    }
    app_translator_installed_ = false;
  }
  if (qt_translator_installed_) {
    if (QCoreApplication::instance()) {
      QCoreApplication::removeTranslator(&qt_translator_);
    }
    qt_translator_installed_ = false;
  }

  if (lang == Language::ChineseSimplified) {
    if (!app_translator_.load(QStringLiteral(":/i18n/vision_zh_CN.qm"))) {
      current_language_ = Language::English;
      return false;
    }
    if (QCoreApplication::instance()) {
      QCoreApplication::installTranslator(&app_translator_);
      app_translator_installed_ = true;
    }

    const QString qtTranslationsPath =
        QLibraryInfo::location(QLibraryInfo::TranslationsPath);
    if (qt_translator_.load(QStringLiteral("qtbase_zh_CN"), qtTranslationsPath)) {
      if (QCoreApplication::instance()) {
        QCoreApplication::installTranslator(&qt_translator_);
        qt_translator_installed_ = true;
      }
    }
  }

  current_language_ = lang;
  initialized_ = true;

  if (persist) {
    QSettings settings(settings_org_, settings_app_);
    settings.setValue(QStringLiteral("UI/language"), languageCode(lang));
    settings.sync();
  }

  emit languageChanged(lang);
  return true;
}

Language LanguageManager::currentLanguage() const {
  return current_language_;
}
