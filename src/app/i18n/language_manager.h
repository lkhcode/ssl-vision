#ifndef LANGUAGE_MANAGER_H
#define LANGUAGE_MANAGER_H

#include <QLocale>
#include <QObject>
#include <QString>
#include <QTranslator>

enum class Language {
  English,
  ChineseSimplified
};

Q_DECLARE_METATYPE(Language)

class LanguageManager : public QObject {
  Q_OBJECT

 public:
  static LanguageManager &instance();

  static Language parseLanguageCode(const QString &code, bool *ok = nullptr);
  static QString languageCode(Language lang);
  static Language detectSystemLanguage(const QLocale &locale = QLocale::system());
  static Language resolveStartupLanguage(const QString &cliLang,
                                         const QString &savedLang,
                                         const QLocale &systemLocale = QLocale::system(),
                                         bool *cliValid = nullptr);

  void setSettingsScope(const QString &org, const QString &app);
  void initialize(const QString &cliLang = QString());
  bool setLanguage(Language lang, bool persist = true);
  Language currentLanguage() const;

 signals:
  void languageChanged(Language lang);

 private:
  explicit LanguageManager(QObject *parent = nullptr);
  ~LanguageManager() override = default;
  LanguageManager(const LanguageManager &) = delete;
  LanguageManager &operator=(const LanguageManager &) = delete;

  QString settings_org_;
  QString settings_app_;
  Language current_language_;
  bool initialized_;
  bool app_translator_installed_;
  bool qt_translator_installed_;
  QTranslator app_translator_;
  QTranslator qt_translator_;
};

#endif  // LANGUAGE_MANAGER_H
