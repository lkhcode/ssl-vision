//========================================================================
//  This software is free: you can redistribute it and/or modify
//  it under the terms of the GNU General Public License Version 3,
//  as published by the Free Software Foundation.
//
//  This software is distributed in the hope that it will be useful,
//  but WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  GNU General Public License for more details.
//
//  You should have received a copy of the GNU General Public License
//  Version 3 in the file COPYING that came with this distribution.
//  If not, see <http://www.gnu.org/licenses/>.
//========================================================================
/*!
  \file    main.cpp
  \brief   The ssl-vision application entry point.
  \author  Stefan Zickler, (C) 2008
*/
//========================================================================

#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QString>
#include <QTimer>
#include <atomic>
#include "language_manager.h"
#include "mainwindow.h"
#include <signal.h>
#include <stdio.h>
#include <iostream>
#include "qgetopt.h"

static std::atomic<bool> stopRequested{false};
static_assert(std::atomic<bool>::is_always_lock_free);

// Signal handler for breaks (Ctrl-C)
void HandleStop(int) {
  stopRequested.store(true, std::memory_order_relaxed);
}

// Print a path warning if the running directory is NOT one level above the binary directory
void printPathWarning() {
  const QDir expectedBin(QDir::current().filePath("bin"));
  QDir executableDir(QCoreApplication::applicationDirPath());
  if (executableDir == expectedBin) return;
  // Multi-configuration generators place the executable in bin/<config>.
  if (executableDir.cdUp() && executableDir == expectedBin) return;
  const char *warningMsg = "[WARNING] You are running vision from a non-standard directory.\n"
    "Please launch vision from the root of the repository so it can find its configuration and assets.\n";

  std::cout << std::endl << warningMsg << std::endl;
  QMessageBox msgBox;
  msgBox.setText(QCoreApplication::translate(
      "MainWindow",
      "[WARNING] You are running vision from a non-standard directory.\n"
      "Please launch vision from the root of the repository so it can find its configuration and assets.\n"));
  msgBox.exec();
}

int main(int argc, char *argv[])
{
  signal(SIGINT,HandleStop);
#ifdef _WIN32
  QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#if QT_VERSION >= QT_VERSION_CHECK(5, 14, 0)
  QApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
#endif
  QApplication::setAttribute(Qt::AA_UseDesktopOpenGL);
#else
  QApplication::setAttribute(Qt::AA_DisableHighDpiScaling);
#endif
  QApplication app(argc, argv);

  GetOpt opts(argc, argv);
  bool help=false;
  bool start=false;
  bool enforce_affinity=false;
  QString camera_count;
  QString lang_opt;
  int ecode=0;
  opts.addSwitch("help",&help);
  opts.addShortOptSwitch( 'a',QString("Enforce Processor Affinity"),&enforce_affinity, false);
  opts.addShortOptSwitch( 's',QString("Start Capturing Immediately"),&start, false);
  opts.addOptionalOption( 'c',QString("Camera Count"),&camera_count, QString("4"));
  opts.addOptionalOption("lang", &lang_opt, QString(""));
  if (!opts.parse()) {
    fprintf(stderr,"Invalid command line parameters!\n");
    help=true;
    ecode=1;
  }

  bool camera_count_ok = false;
  int num_cameras = camera_count.toInt(&camera_count_ok);
  if(!camera_count_ok) {
    fprintf(stderr,"Invalid number of cameras!\n");
    help=true;
    ecode=1;
  }

  if (help) {
    printf("SSL-Vision command line options:\n");
    printf(" -s                 Start capture immediately\n");
    printf(" -a                 Set Processor Affinity\n");
    printf(" -c <n>             Set Number of Cameras\n");
    printf(" --lang <en|zh_CN>  Set UI language (en, zh_CN)\n");
    printf(" --help             Show this help\n");
    exit(ecode);
  }

  LanguageManager::instance().initialize(lang_opt);

  printPathWarning();

  MainWindow mainWin(start, enforce_affinity, num_cameras);
  mainWin.show();
  mainWin.init();

  QTimer stopTimer;
  QObject::connect(&stopTimer, &QTimer::timeout, &mainWin, [&mainWin] {
    if (stopRequested.load(std::memory_order_relaxed)) mainWin.Quit();
  });
  stopTimer.start(100);

  int retval = app.exec();

  return retval;
}
