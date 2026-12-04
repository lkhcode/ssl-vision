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
  \file    mainwindow.cpp
  \brief   C++ Implementation: MainWindow
  \author  Stefan Zickler, (C) 2008
*/
//========================================================================

#include "mainwindow.h"
#include "language_manager.h"
#include "upright_tab_bar.h"
#include <QCoreApplication>

MainWindow::MainWindow(bool start_capture, bool enforce_affinity, int num_cameras)
{

  affinity=0;
  if (enforce_affinity) affinity=new AffinityManager();
  //opt=new GetOpt();
  settings=0;
  language_menu = nullptr;
  action_lang_en = nullptr;
  action_lang_zh = nullptr;
  setupUi((QMainWindow *)this);
  setupLanguageMenu();

  tree_view=new VarTreeView();
  tmodel=new VarTreeModel();

  splitter = new QSplitter(Qt::Horizontal,this);
  cam_tabs = new QTabWidget();

  root=new VarList("Vision System");

  save_settings_trigger = new VarTrigger("Save Settings", "Save Settings!");
  root->addChild(save_settings_trigger);

  opts=new RenderOptions();
  right_tab=0;

  QString stack_id="";

  //opt->addArgument("stack",&stack_id);
  //opt->parse();

  //load RoboCup SSL stack by default:
  multi_stack= new MultiStackRoboCupSSL(opts, num_cameras);

  VarExternal * stackvar;
  root->addChild(stackvar= new VarExternal((multi_stack->getSettingsFileName() + ".xml").c_str(),multi_stack->getName()));
  stackvar->addChild(multi_stack->getSettings());
  //create tabs, GL visualizations and tool-panes for each capture thread in the multi-stack:
  for (unsigned int i=0;i<multi_stack->threads.size();i++) {
    VisionStack * s = multi_stack->threads[i]->getStack();
    if (affinity!=0) multi_stack->threads[i]->setAffinityManager(affinity);

    GLWidget * gl=new GLWidget(0,false);
    gl->setRingBuffer(multi_stack->threads[i]->getFrameBuffer());
    gl->setVisionStack(s);
    QString label = "Thread " + QString::number(i);
#ifdef CAMERA_SPLITTER
    if(i == multi_stack->threads.size() - 1)
    {
      label = "Distributor Thread";
    }
#endif

    VarList * threadvar = new VarList(label.toStdString());

    threadvar->addChild(s->getSettings());
    //iterate through plugin variables

    QSplitter * stack_widget = new QSplitter(Qt::Horizontal);
    stack_widgets.push_back(stack_widget);
    QSplitter * stack_vis_splitter = new QSplitter(Qt::Vertical);
    stack_widget->addWidget(stack_vis_splitter);
    QTabWidget * stack_control_tab = new UprightVerticalTabWidget();
    stack_control_tab->setTabPosition(QTabWidget::East);
    stack_widget->addWidget(stack_control_tab);

    VideoWidget * w=new VideoWidget(label,gl);
    display_widgets.push_back(gl);
    threadvar->addChild(multi_stack->threads[i]->getSettings());

    stack_vis_splitter->addWidget(w);
    //iterate through all plugins
    unsigned int n=s->stack.size();
    for (unsigned int j=0;j<n;j++) {
      VisionPlugin * p=s->stack[j];
      if (p->isSharedAmongStacks()) {
        if (i==0) {
          //this is a shared global plugin...
          //add it to global pane
          if (p->getSettings()!=0) stackvar->addChild(p->getSettings());

          QWidget * tmp_control = p->getControlWidget();
          if (tmp_control!=0) {
            if (right_tab==0) {
              right_tab=new UprightVerticalTabWidget();
              right_tab->setTabPosition(QTabWidget::East);
            }
            int tab_idx = right_tab->addTab(
                tmp_control,
                QCoreApplication::translate("PluginName", p->getName().c_str()));
            plugin_tabs_.push_back({right_tab, tab_idx, p->getName()});
          }
        }

      } else {
        if (p->getSettings()!=0) threadvar->addChild(p->getSettings());
        //this is a local plugin relating only to a single thread
        //add it to the context.
        QWidget * tmp_control = p->getControlWidget();
        if (tmp_control!=0) {
          int tab_idx = stack_control_tab->addTab(
              tmp_control,
              QCoreApplication::translate("PluginName", p->getName().c_str()));
          plugin_tabs_.push_back({stack_control_tab, tab_idx, p->getName()});
        }

        QWidget * tmp_vis = p->getVisualizationWidget();
        if (tmp_vis!=0) stack_vis_splitter->addWidget(tmp_vis);
      }
    }
    stackvar->addChild(threadvar);

    cam_tabs->addTab(stack_widget, label);
  }

  if (affinity!=0) affinity->demandCore(multi_stack->threads.size());

  // Set position and size of main window:
  QSettings window_settings("RoboCup", "ssl-vision");
  window_settings.beginGroup("MainWindow");
  QPoint pos = window_settings.value("pos", QPoint(100, 100)).toPoint();
  QSize size = window_settings.value("size", QSize(800, 600)).toSize();
  window_settings.endGroup();
  resize(size);
  move(pos);

  //FINISHED STRUCTURAL TREE
  //NOW LOAD DATA:

  world.push_back(root);
  world=VarXML::read( world,"settings.xml");

  //update network output settings from xml file
  ((MultiStackRoboCupSSL*)multi_stack)->RefreshNetworkOutput();
  ((MultiStackRoboCupSSL*)multi_stack)->RefreshLegacyNetworkOutput();
  multi_stack->start();

  if (start_capture==true) {
    for (unsigned int i = 0; i < multi_stack->threads.size(); i++) {
      CaptureThread * ct = multi_stack->threads[i];
      ct->init();
    }
  }

  tree_view->setModel(tmodel);
  tmodel->setRootItems(world);
  tree_view->expandAndFocus(stackvar);
  tree_view->fitColumns();

  left_tab=new QTabWidget();
  left_tab->setTabPosition(QTabWidget::West);

  splitter->addWidget(left_tab);
  splitter->addWidget(cam_tabs);
  if (right_tab!=0) splitter->addWidget(right_tab);

  left_tab->addTab(tree_view,"Data-Tree");

  setCentralWidget(splitter); //was splitter

  startTimer(10);

  // connection must be queued as the data tree is locked
  // by a mutex when the signal is triggered
  connect(save_settings_trigger, SIGNAL(signalTriggered()),
          this, SLOT(slotSaveSettings()), Qt::QueuedConnection);

  retranslateCustomUi();
}

void MainWindow::setupLanguageMenu() {
  language_menu = menuBar()->addMenu(QString());

  QActionGroup * lang_group = new QActionGroup(this);
  lang_group->setExclusive(true);

  action_lang_en = new QAction(QStringLiteral("English"), this);
  action_lang_en->setCheckable(true);

  action_lang_zh = new QAction(QString::fromUtf8("简体中文"), this);
  action_lang_zh->setCheckable(true);

  lang_group->addAction(action_lang_en);
  lang_group->addAction(action_lang_zh);
  language_menu->addAction(action_lang_en);
  language_menu->addAction(action_lang_zh);

  const Language current = LanguageManager::instance().currentLanguage();
  action_lang_en->setChecked(current == Language::English);
  action_lang_zh->setChecked(current == Language::ChineseSimplified);

  connect(action_lang_en, &QAction::triggered, this, []() {
    LanguageManager::instance().setLanguage(Language::English, true);
  });
  connect(action_lang_zh, &QAction::triggered, this, []() {
    LanguageManager::instance().setLanguage(Language::ChineseSimplified, true);
  });
  connect(&LanguageManager::instance(), &LanguageManager::languageChanged,
          this, [this](Language lang) {
            action_lang_en->setChecked(lang == Language::English);
            action_lang_zh->setChecked(lang == Language::ChineseSimplified);
          });
}

void MainWindow::retranslateCustomUi() {
  if (language_menu) {
    language_menu->setTitle(tr("Language"));
  }
  for (const auto &entry : plugin_tabs_) {
    entry.tabs->setTabText(
        entry.index,
        QCoreApplication::translate("PluginName", entry.plugin_name.c_str()));
  }
  for (const auto &entry : plugin_tabs_) {
    if (entry.tabs && entry.tabs->tabBar()) {
      entry.tabs->tabBar()->updateGeometry();
      entry.tabs->tabBar()->update();
    }
  }
}

void MainWindow::changeEvent(QEvent * event) {
  QMainWindow::changeEvent(event);
  if (event->type() == QEvent::LanguageChange) {
    Ui_MainWindow::retranslateUi(this);
    retranslateCustomUi();
  }
}

void MainWindow::timerEvent( QTimerEvent * e) {
  (void)e;
  unsigned int n = display_widgets.size();
  RealTimeDisplayWidget * w;
  bool frame_changed;
  FrameBuffer * fb;

  for (unsigned int i=0;i<n;i++) {
    w = display_widgets[i];
    frame_changed=false;
    fb=w->getRingBuffer();
    if (fb!=0) {
      fb->lockRead();
      int cur=fb->curRead();
      if (fb->nextRead(true) != cur) frame_changed=true;
      fb->unlockRead();
    }
    w->displayLoopEvent(frame_changed,opts);
  }
}

void MainWindow::slotSaveSettings()
{
    VarXML::write(world,"settings.xml");
}

void MainWindow::init() {

}

void MainWindow::closeEvent(QCloseEvent * event ) {
  (void)event;
  //Save window configuration before deleting:
  {
    QSettings window_settings("RoboCup", "ssl-vision");
    window_settings.beginGroup("MainWindow");
    window_settings.setValue("pos", pos());
    window_settings.setValue("size", size());
    window_settings.endGroup();
  }
}

MainWindow::~MainWindow() {
  if (affinity!=0) delete affinity;
  //FIXME: right now we don't clean up anything
  VarXML::write(world,"settings.xml");

  // Stop stack:
  multi_stack->stop();
  delete multi_stack;
  exit(0);
}
