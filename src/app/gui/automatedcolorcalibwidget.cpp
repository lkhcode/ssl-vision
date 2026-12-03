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
  \file    automatedcolorcalibwidget.cpp
  \brief   C++ Implementation: AutomatedColorCalibWidget
  \author  Mark Geiger, (C) 2017
*/
//========================================================================


#include "automatedcolorcalibwidget.h"
#include <QCheckBox>
#include <QCoreApplication>
#include <QVBoxLayout>
#include <QGroupBox>
#include <QPushButton>
#include <algorithm>

AutomatedColorCalibWidget::AutomatedColorCalibWidget(const LUT3D *lut) : _lut(lut) {

  calibrationStepsBox = new QGroupBox();

  resetLUTButton = new QPushButton();
  connect(resetLUTButton, SIGNAL(clicked()), SLOT(resetLut()));

  resetCalibrationButton = new QPushButton();
  connect(resetCalibrationButton, SIGNAL(clicked()), SLOT(reset()));

  initialCalibrationButton = new QPushButton();
  connect(initialCalibrationButton, SIGNAL(clicked()), SLOT(initialize()));

  updateCalibrationButton = new QPushButton();
  connect(updateCalibrationButton, SIGNAL(clicked()), SLOT(update()));

  list = new QListWidget(this);
  list->setGeometry(QRect(50, 40, 120, 200));
  updateList(lut);
  connect(list, SIGNAL(currentRowChanged(int)), this, SLOT(selectChannel(int)));
  list->setFixedWidth(list->sizeHintForColumn(0) + 5);
  list->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
  list->setFocusPolicy(Qt::NoFocus);
  setFocusPolicy(Qt::StrongFocus);

  samples_hint_label = new QLabel();

  auto *samplesLayout = new QHBoxLayout;
  samplesLayout->addWidget(list);
  samplesLayout->addWidget(samples_hint_label);
  auto* samplesBox = new QGroupBox();
  samplesBox->setLayout(samplesLayout);

  auto *vBox = new QVBoxLayout;
  vBox->addWidget(resetLUTButton);
  vBox->addWidget(resetCalibrationButton);
  vBox->addWidget(samplesBox);
  vBox->addWidget(initialCalibrationButton);
  vBox->addWidget(updateCalibrationButton);

  auto *vBoxWrapper = new QVBoxLayout;
  vBoxWrapper->addLayout(vBox, 1);
  calibrationStepsBox->setLayout(vBoxWrapper);

  status_label = new QLabel("/");

  statusBox = new QGroupBox();
  status_title_label = new QLabel();
  auto *statusGrid = new QGridLayout;
  statusGrid->addWidget(status_title_label, 0, 0, 1, 1);
  statusGrid->addWidget(status_label, 0, 1, 1, 2);
  statusGrid->setColumnStretch(1, 1);
  statusBox->setLayout(statusGrid);

  // Overall layout:
  auto *vbox2 = new QVBoxLayout;
  vbox2->addWidget(calibrationStepsBox);
  vbox2->addStrut(5);
  vbox2->addStretch(1);
  vbox2->addWidget(statusBox);
  this->setLayout(vbox2);

  retranslateUi();
}

void AutomatedColorCalibWidget::selectChannel(int c) {
  if (c != -1) {
    currentChannel = c;
  }
}

void AutomatedColorCalibWidget::updateList(const LUT3D *lut) {
  _lut = lut;
  QListWidgetItem *item;
  for (const auto &channel : lut->channels) {
    item = new QListWidgetItem(QCoreApplication::translate("LUTColor", channel.label.c_str()));
    QPixmap p(16, 16);
    p.fill(QColor(channel.draw_color.r, channel.draw_color.g, channel.draw_color.b));
    QPainter painter(&p);
    painter.setPen(QPen(QColor(0, 0, 0), 1));
    painter.drawRect(0, 0, 15, 15);

    item->setIcon(p);
    list->addItem(item);
  }
}

void AutomatedColorCalibWidget::retranslateUi() {
  calibrationStepsBox->setTitle(tr("Calibration Steps"));
  resetLUTButton->setText(tr("Clear LUT"));
  resetCalibrationButton->setText(tr("Remove all samples"));
  initialCalibrationButton->setText(tr("Initialize LUT"));
  updateCalibrationButton->setText(tr("Update LUT"));
  samples_hint_label->setText(tr(
      "Select color and collect samples in image\nYou can find the collected samples in the config tree on the left"));
  statusBox->setTitle(tr("Status"));
  status_title_label->setText(tr("Status: "));

  if (_lut != nullptr) {
    const int count = std::min<int>(list->count(), static_cast<int>(_lut->channels.size()));
    for (int i = 0; i < count; ++i) {
      list->item(i)->setText(QCoreApplication::translate("LUTColor", _lut->channels[i].label.c_str()));
    }
    if (list->count() > 0) {
      list->setFixedWidth(list->sizeHintForColumn(0) + 5);
    }
  }
}

void AutomatedColorCalibWidget::changeEvent(QEvent *event) {
  if (event->type() == QEvent::LanguageChange) {
    retranslateUi();
  }
  QWidget::changeEvent(event);
}

void AutomatedColorCalibWidget::focusInEvent(QFocusEvent *event) {
  (void) event;
}

void AutomatedColorCalibWidget::reset() {
  pending_reset = true;
}

void AutomatedColorCalibWidget::resetLut() {
  pending_reset_lut = true;
}

void AutomatedColorCalibWidget::initialize() {
  pending_reset_lut = true;
  pending_update = true;
}

void AutomatedColorCalibWidget::update() {
  pending_update = true;
}

void AutomatedColorCalibWidget::set_status(const QString &status) {
  status_label->setText(status);
}
