#pragma once

#include <QEvent>
#include <QGroupBox>
#include <QLabel>
#include <QPushButton>
#include <QWidget>

/*!
  \file    maskwidget.h
  \brief   A GUI for setting up a mask on the image
  \author  Rui Silva, (C) 2017
*/
class MaskWidget : public QWidget {
  Q_OBJECT
protected:
  QLabel *mask_label;
  QGroupBox *mask_group_box;
  void changeEvent(QEvent *event) override;

public:
  MaskWidget();
  ~MaskWidget() override = default;
  void retranslateUi();

  QPushButton *clear_mask_button;
};
