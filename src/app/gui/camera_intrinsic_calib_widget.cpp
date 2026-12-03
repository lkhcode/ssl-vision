#include "camera_intrinsic_calib_widget.h"

#include <QGroupBox>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>

CameraIntrinsicCalibrationWidget::CameraIntrinsicCalibrationWidget(CameraParameters& camera_params)
    : camera_params{camera_params} {
  auto calibration_steps_layout = new QVBoxLayout;

  // pattern configuration
  {
    auto pattern_config_layout = new QVBoxLayout;

    // pattern select dropdown
    {
      pattern_selector_label = new QLabel();

      pattern_selector = new QComboBox();
      pattern_selector->addItems({"", "", ""});

      auto hbox = new QHBoxLayout;
      hbox->addWidget(pattern_selector_label);
      hbox->addWidget(pattern_selector);

      pattern_config_layout->addLayout(hbox);
    }

    // pattern size config
    {
      grid_dimensions_label = new QLabel();

      grid_width = new QSpinBox();
      grid_width->setMinimum(2);
      grid_width->setValue(camera_params.additional_calibration_information->grid_width->getInt());
      connect(grid_width, SIGNAL(valueChanged(int)), this, SLOT(grid_width_changed(int)));
      connect(camera_params.additional_calibration_information->grid_width, SIGNAL(hasChanged(VarType*)), this,
              SLOT(grid_width_vartype_changed(VarType*)));

      grid_dim_separator_label = new QLabel();

      grid_height = new QSpinBox();
      grid_height->setMinimum(2);
      grid_height->setValue(camera_params.additional_calibration_information->grid_height->getInt());
      connect(grid_height, SIGNAL(valueChanged(int)), this, SLOT(grid_height_changed(int)));
      connect(camera_params.additional_calibration_information->grid_height, SIGNAL(hasChanged(VarType*)), this,
              SLOT(grid_height_vartype_changed(VarType*)));

      auto hbox = new QHBoxLayout;
      hbox->addWidget(grid_dimensions_label);
      hbox->addStretch();
      hbox->addWidget(grid_width);
      hbox->addWidget(grid_dim_separator_label);
      hbox->addWidget(grid_height);

      pattern_config_layout->addLayout(hbox);
    }

    pattern_config_groupbox = new QGroupBox();
    pattern_config_groupbox->setLayout(pattern_config_layout);

    calibration_steps_layout->addWidget(pattern_config_groupbox);
  }

  // calibration instructions
  {
    auto calibration_instructions_layout = new QVBoxLayout;

    detect_instructions_label = new QLabel();
    calibration_instructions_layout->addWidget(detect_instructions_label);

    // detect pattern checkbox
    {
      detect_pattern_label = new QLabel();

      detect_pattern_checkbox = new QCheckBox();

      auto hbox = new QHBoxLayout;
      hbox->addWidget(detect_pattern_label);
      hbox->addWidget(detect_pattern_checkbox);

      calibration_instructions_layout->addLayout(hbox);
    }

    // do corner subpixel correction checkbox
    {
      corner_subpixel_label = new QLabel();

      corner_subpixel_correction_checkbox = new QCheckBox();
      corner_subpixel_correction_checkbox->setChecked(true);

      auto hbox = new QHBoxLayout;
      hbox->addWidget(corner_subpixel_label);
      hbox->addWidget(corner_subpixel_correction_checkbox);

      calibration_instructions_layout->addLayout(hbox);

      capture_instructions_label = new QLabel();
      calibration_instructions_layout->addWidget(capture_instructions_label);

      capture_button = new QPushButton();
      capture_button->setCheckable(true);
      connect(capture_button, SIGNAL(clicked()), this, SLOT(updateConfigurationEnabled()));
      calibration_instructions_layout->addWidget(capture_button);

      calibrate_button = new QPushButton();
      connect(calibrate_button, SIGNAL(clicked()), this, SLOT(calibrateClicked()));
      calibration_instructions_layout->addWidget(calibrate_button);

      saved_images_hint_label = new QLabel();
      calibration_instructions_layout->addWidget(saved_images_hint_label);

      load_images_button = new QPushButton();
      connect(load_images_button, SIGNAL(clicked()), this, SLOT(loadImagesClicked()));
      calibration_instructions_layout->addWidget(load_images_button);

      reset_model_button = new QPushButton();
      connect(reset_model_button, SIGNAL(clicked()), this, SLOT(resetModelClicked()));
      calibration_instructions_layout->addWidget(reset_model_button);
    }

    // images loaded
    {
      auto hbox = new QHBoxLayout;
      images_loaded_title_label = new QLabel();
      hbox->addWidget(images_loaded_title_label);

      images_loaded_label = new QLabel();
      hbox->addWidget(images_loaded_label);

      calibration_instructions_layout->addLayout(hbox);
    }

    calibration_instructions_groupbox = new QGroupBox();
    calibration_instructions_groupbox->setLayout(calibration_instructions_layout);

    calibration_steps_layout->addWidget(calibration_instructions_groupbox);
  }

  // capture control buttons
  {
    auto capture_control_layout = new QVBoxLayout;
    capture_control_groupbox = new QGroupBox();
    capture_control_groupbox->setLayout(capture_control_layout);

    // captured data info
    {
      auto hbox = new QHBoxLayout;
      num_data_points_title_label = new QLabel();
      hbox->addWidget(num_data_points_title_label);

      num_data_points_label = new QLabel();
      hbox->addWidget(num_data_points_label);

      capture_control_layout->addLayout(hbox);
    }

    // calibration RMS error
    {
      auto hbox = new QHBoxLayout;
      rms_title_label = new QLabel();
      hbox->addWidget(rms_title_label);

      rms_label = new QLabel();
      hbox->addWidget(rms_label);

      capture_control_layout->addLayout(hbox);
    }

    result_location_label = new QLabel();
    capture_control_layout->addWidget(result_location_label);

    capture_control_layout->addSpacing(50);

    // control buttons
    {
      clear_data_button = new QPushButton();
      connect(clear_data_button, SIGNAL(clicked()), this, SLOT(clearDataClicked()));

      auto hbox = new QHBoxLayout;
      hbox->addWidget(clear_data_button);

      capture_control_layout->addLayout(hbox);
    }

    calibration_steps_layout->addWidget(capture_control_groupbox);
  }

  // push widgets to top
  calibration_steps_layout->addStretch();

  this->setLayout(calibration_steps_layout);

  retranslateUi();
}

void CameraIntrinsicCalibrationWidget::retranslateUi() {
  pattern_selector_label->setText(tr("Pattern type:"));
  const int pattern_idx = pattern_selector->currentIndex();
  pattern_selector->setItemText(static_cast<int>(Pattern::CHECKERBOARD), tr("Checkerboard"));
  pattern_selector->setItemText(static_cast<int>(Pattern::CIRCLES), tr("Circles"));
  pattern_selector->setItemText(static_cast<int>(Pattern::ASYMMETRIC_CIRCLES), tr("Asymmetric Circles"));
  if (pattern_idx >= 0) {
    pattern_selector->setCurrentIndex(pattern_idx);
  }

  grid_dimensions_label->setText(tr("Grid Dimensions (width x height):"));
  grid_dim_separator_label->setText(tr("x"));
  pattern_config_groupbox->setTitle(tr("Pattern Configuration"));

  detect_instructions_label->setText(tr("Enable pattern detection here and enable display in the "
                                        "VisualizationPlugin.\n"
                                        "Verify that your pattern is detected properly.\nIf not "
                                        "detected double check the grid size and pattern type "
                                        "and verify that greyscale image has good contrast."));
  detect_pattern_label->setText(tr("Detect Pattern"));
  corner_subpixel_label->setText(tr("Do Corner Subpixel Correction:"));
  capture_instructions_label->setText(tr("When you can see a chessboard in the image, you can "
                                         "start capturing data.\n"
                                         "After each new sample, "
                                         "a calibration will be done and the "
                                         "calibration error will be shown as RMS.\n"
                                         "Make sure to capture enough images from different "
                                         "poses (like ~30)."));
  capture_button->setText(tr("Capture"));
  calibrate_button->setText(tr("Calibrate"));
  saved_images_hint_label->setText(tr("Images where a chessboard was detected "
                                      "are saved in 'test-data/intrinsic_calibration'.\n"
                                      "You can load all images again to redo or tune "
                                      "the calibration."));
  load_images_button->setText(tr("Load saved images"));
  reset_model_button->setText(tr("Reset model"));
  images_loaded_title_label->setText(tr("Images loaded: "));
  if (has_images_loaded_) {
    images_loaded_label->setText(tr("%1 / %2").arg(last_images_loaded_).arg(last_images_total_));
  } else {
    images_loaded_label->setText(tr("0 / 0"));
  }
  calibration_instructions_groupbox->setTitle(tr("Calibration Instructions"));

  capture_control_groupbox->setTitle(tr("Calibration Data"));
  num_data_points_title_label->setText(tr("Number of data points: "));
  num_data_points_label->setText(tr("%1").arg(last_num_data_points_));
  rms_title_label->setText(tr("Calibration RMS: "));
  if (has_rms_) {
    rms_label->setText(tr("%1").arg(last_rms_));
  } else {
    rms_label->setText(tr("-"));
  }
  result_location_label->setText(tr("The calibration result can be found under \n"
                                    "Camera Calibrator -> Camera Parameters -> Intrinsic Parameters"));
  clear_data_button->setText(tr("Clear Data"));
}

void CameraIntrinsicCalibrationWidget::changeEvent(QEvent* event) {
  if (event->type() == QEvent::LanguageChange) {
    retranslateUi();
  }
  QWidget::changeEvent(event);
}

void CameraIntrinsicCalibrationWidget::setNumDataPoints(int n) {
  last_num_data_points_ = n;
  num_data_points_label->setText(tr("%1").arg(n));
}

void CameraIntrinsicCalibrationWidget::clearDataClicked() {
  setImagesLoaded(0, 0);
  should_clear_data = true;
}

void CameraIntrinsicCalibrationWidget::calibrateClicked() {
  should_calibrate = true;
  updateConfigurationEnabled();
}

void CameraIntrinsicCalibrationWidget::updateConfigurationEnabled() {
  pattern_selector->setEnabled(isConfigurationEnabled());
  grid_width->setEnabled(isConfigurationEnabled());
  grid_height->setEnabled(isConfigurationEnabled());
  clear_data_button->setEnabled(isConfigurationEnabled());
  detect_pattern_checkbox->setEnabled(isConfigurationEnabled());
  corner_subpixel_correction_checkbox->setEnabled(isConfigurationEnabled());
  load_images_button->setEnabled(isConfigurationEnabled());
  calibrate_button->setEnabled(isConfigurationEnabled());
  reset_model_button->setEnabled(isConfigurationEnabled());
}

void CameraIntrinsicCalibrationWidget::loadImagesClicked() {
  setImagesLoaded(0, 0);
  should_load_images = true;
  updateConfigurationEnabled();
}

void CameraIntrinsicCalibrationWidget::resetModelClicked() const { camera_params.intrinsic_parameters->reset(); }

void CameraIntrinsicCalibrationWidget::setRms(double rms) {
  last_rms_ = rms;
  has_rms_ = true;
  rms_label->setText(tr("%1").arg(rms));
}

void CameraIntrinsicCalibrationWidget::grid_height_changed(int height) const {
  camera_params.additional_calibration_information->grid_height->setInt(height);
}

void CameraIntrinsicCalibrationWidget::grid_height_vartype_changed(VarType* varType) {
  grid_height->setValue(((VarInt*)varType)->getInt());
}

void CameraIntrinsicCalibrationWidget::grid_width_changed(int width) const {
  camera_params.additional_calibration_information->grid_width->setInt(width);
}

void CameraIntrinsicCalibrationWidget::grid_width_vartype_changed(VarType* varType) {
  grid_width->setValue(((VarInt*)varType)->getInt());
}

void CameraIntrinsicCalibrationWidget::setImagesLoaded(int n, int total) {
  last_images_loaded_ = n;
  last_images_total_ = total;
  has_images_loaded_ = true;
  images_loaded_label->setText(tr("%1 / %2").arg(n).arg(total));
}

void CameraIntrinsicCalibrationWidget::imagesLoaded() { updateConfigurationEnabled(); }
