# SSL-Vision (`vision`) Internationalization (i18n) Design

Date: 2026-12-03
Target: `vision` application (Simplified Chinese `zh_CN` & English `en`)

## 1. Goals & Scope

### In Scope
- Add Simplified Chinese (`zh_CN`) and English (`en`, source language) UI support to the `vision` executable.
- Translate **standard Qt GUI** surfaces:
  - `MainWindow` (window title, Language menu, plugin tab labels in `right_tab` and `stack_control_tab`, dialogs).
  - `VideoWidget` (`videowidget.ui` + dynamic labels/tooltips/status text).
  - Custom widgets in `src/app/gui/`: `CameraCalibrationWidget`, `CameraIntrinsicCalibWidget`, `LUTWidget`, `AutomatedColorCalibWidget`, `MaskWidget`, `GLWidget`, `GLLUTWidget`, `ColorPicker`.
  - UI-producing plugins in `src/app/plugins/`: `PluginDVR` toolbar/dialogs and `QMessageBox` / `QFileDialog` prompts in calibration/mask/color plugins.
  - Startup path warning dialog in `src/app/main.cpp` (`printPathWarning()`).
- Translate the **left-side `VarTreeView` parameter tree** at the display layer:
  - Tree headers (`Variable`, `Value`), `VarItem` node labels and tooltips, and `VarTrigger` push button labels.
  - Keep `VarType::getName()`, `VarTrigger::getLabel()`, and `VarXML` serialization keys strictly in English so existing `settings.xml`, `robocup-ssl.xml`, and `robocup-ssl-teams.xml` remain 100% compatible.
- Support **live language switching** without restarting `vision`, persisted in `QSettings`, with system-locale auto-detection on first launch and `--lang` CLI override.

### Out of Scope
- `graphicalClient` and `client` binaries.
- Thread tab labels such as `"Thread 0"` and `"Distributor Thread"` (kept in English as requested).
- Command-line `--help` output and stdout/stderr console logs (kept in English).
- Modifying XML configuration schemas or saved enum values.

---

## 2. Core i18n Architecture & Build Pipeline

### 2.1 Files & Build Integration
- `src/app/i18n/language_manager.h` / `src/app/i18n/language_manager.cpp`: Central manager for language resolution, persistence, and `QTranslator` lifecycle.
- `src/app/i18n/vision_zh_CN.ts`: Qt Linguist XML translation source for Simplified Chinese (checked into git).
- `src/app/i18n/vartypes_strings.cpp`: Catalog of `QT_TRANSLATE_NOOP("VarTypes", ...)` and `QT_TRANSLATE_NOOP("PluginName", ...)` entries so `lupdate` can extract `VarTypes` and plugin tab strings cleanly without runtime overhead.
- `CMakeLists.txt`:
  - Add `find_package(Qt5LinguistTools REQUIRED)`.
  - Compile `src/app/i18n/vision_zh_CN.ts` to `${CMAKE_CURRENT_BINARY_DIR}/vision_zh_CN.qm` via `qt5_add_translation`.
  - Generate `${CMAKE_CURRENT_BINARY_DIR}/translations.qrc` mapping `vision_zh_CN.qm` to resource path `:/i18n/vision_zh_CN.qm` and embed it into `vision` via `qt5_add_resources`.
  - Provide a manual `update_translations` custom target invoking `lupdate` over `src/app` and `src/shared/vartypes/gui` to refresh `src/app/i18n/vision_zh_CN.ts`.

### 2.2 `LanguageManager` Design
```cpp
enum class Language {
  English,
  ChineseSimplified,
};
```
Responsibilities:
1. **Code Parsing & Normalization**:
   - Accept `"en"`, `"en_US"`, `"zh"`, `"zh_CN"`, `"zh-CN"` (case-insensitive) via `parseLanguageCode(const QString &code, bool *ok = nullptr)`.
   - Canonical persisted codes: `"en"` and `"zh_CN"`.
2. **Startup Resolution Order** (executed in `main.cpp` right after `QApplication` construction and CLI parsing, before `printPathWarning()` and `MainWindow` construction):
   1. CLI option `--lang <code>` (does **not** overwrite saved `QSettings`; invalid values print a warning to `stderr` and fall through).
   2. `QSettings("RoboCup", "ssl-vision")` key `UI/language` (if present and valid).
   3. `QLocale::system()`: if `locale.language() == QLocale::Chinese`, choose `Language::ChineseSimplified`; otherwise `Language::English`.
3. **Runtime Switching** (`setLanguage(Language lang, bool persist = true)`):
   - Remove previously installed app translator and Qt base translator from `QCoreApplication`.
   - When switching to `Language::ChineseSimplified`:
     - Load `:/i18n/vision_zh_CN.qm` into `app_translator_` and install it.
     - Best-effort load `qtbase_zh_CN.qm` from `QLibraryInfo::location(QLibraryInfo::TranslationsPath)` into `qt_translator_` (silently skipped if absent so standard dialogs degrade gracefully without failing startup).
   - When switching to `Language::English`:
     - Leave translators uninstalled so source English strings are displayed directly.
   - Qt's `installTranslator` / `removeTranslator` automatically dispatches `QEvent::LanguageChange` to all widgets.
   - If `persist` is `true`, save canonical code to `QSettings("RoboCup", "ssl-vision")` under `UI/language`.
   - Emit `languageChanged(Language)` signal.

### 2.3 CLI & Startup Warning
- Add optional `--lang` option to `GetOpt` in `src/app/main.cpp`.
- Keep `--help` output in English, documenting `--lang <en|zh_CN>`.
- Initialize `LanguageManager` before `printPathWarning()` so the warning `QMessageBox` displays localized text while `std::cout` remains English.

---

## 3. Qt GUI Widgets & Live Switching

### 3.1 `MainWindow`
- **Language Menu**:
  - Add a top-level menu in `menubar`: `tr("Language")` (shows `Language` in English, `语言` in Chinese).
  - Add an exclusive `QActionGroup` with two checkable actions whose labels stay in their native language so users can always recover from an unintended switch:
    - `English`
    - `简体中文`
  - Connect action triggers to `LanguageManager::instance().setLanguage(...)`, and connect `LanguageManager::languageChanged` to keep the checked state synchronized.
- **Tab Titles**:
  - `cam_tabs`: Keep `"Thread 0"`, `"Thread 1"`, ..., `"Distributor Thread"` in English (untranslated).
  - `right_tab` and each thread's `stack_control_tab`: Store each tab's original plugin name (`std::string`, from `VisionPlugin::getName()`) alongside the `(QTabWidget*, int)` reference. Display via `QCoreApplication::translate("PluginName", name.c_str())` and refresh all plugin tab titles inside `retranslateCustomUi()`.
- **Event Handling**:
  - Override `MainWindow::changeEvent(QEvent *event)`: on `QEvent::LanguageChange`, call `Ui_MainWindow::retranslateUi(this)` and `retranslateCustomUi()`.

### 3.2 `VideoWidget` & Custom Control Widgets
Apply one uniform pattern across all widgets:
- Extract all user-visible text assignments (`setText`, `setTitle`, `setWindowTitle`, `setToolTip`, `setStatusTip`, combo/tab labels) into a `retranslateUi()` method.
- Keep member pointers for any labels, buttons, group boxes, checkboxes, or actions that are currently constructed as local variables.
- Call `retranslateUi()` at the end of the constructor and on `QEvent::LanguageChange` in `changeEvent(QEvent *event)`.

Target widgets & UI plugins:
- `src/app/gui/videowidget.{ui,h,cpp}` (`Ui_VideoWidget::retranslateUi(this)` + dynamic title/status labels)
- `src/app/gui/cameracalibwidget.{h,cpp}`
- `src/app/gui/camera_intrinsic_calib_widget.{h,cpp}`
- `src/app/gui/lutwidget.{h,cpp}`
- `src/app/gui/automatedcolorcalibwidget.{h,cpp}`
- `src/app/gui/maskwidget.{h,cpp}`
- `src/app/gui/glwidget.{h,cpp}`, `src/app/gui/glLUTwidget.{h,cpp}`, `src/app/gui/colorpicker.{h,cpp}`
- `src/app/plugins/plugin_dvr.{h,cpp}` (DVR toolbar actions/tooltips/file dialogs)
- `src/app/plugins/plugin_cameracalib.cpp`, `plugin_camera_intrinsic_calib.cpp`, `plugin_colorcalib.cpp`, `plugin_auto_color_calibration.cpp`, `plugin_mask.cpp` (dialog titles/messages)

---

## 4. `VarTreeView` Display-Layer Translation

### 4.1 XML Compatibility Invariant
- `VarType::getName()`, `VarType::getTypeName()`, `VarTrigger::getLabel()`, and `VarXML::read/write` are never modified.
- All XML files (`settings.xml`, `robocup-ssl.xml`, etc.) continue to serialize and deserialize exclusively with English keys.

### 4.2 Display-Layer Translation Points
1. **`VarTreeModel::updateHeader()`** (`src/shared/vartypes/gui/VarTreeModel.cpp`):
   - Translate `"Variable"` and `"Value"` via `QCoreApplication::translate("VarTypes", ...)`.
2. **`VarItem::update()`** (`src/shared/vartypes/gui/VarItem.cpp`):
   - Column 0 (`GUI_COLUMN_FLAG_TREE_NODE`): display `QCoreApplication::translate("VarTypes", dt->getName().c_str())`.
   - Tooltip: `<translated_name> (<type_name>)`.
   - Untranslated names (such as `"Thread 0"`, `"Distributor Thread"`, or user-defined custom names) automatically fall back to their original English string.
3. **`VarTrigger`** (`src/shared/vartypes/primitives/VarTrigger.h`):
   - In `createEditor()` and `setEditorData()`, set the `QPushButton` text to `QCoreApplication::translate("VarTypes", label.c_str())`.
4. **Search Compatibility** (`VarTreeModel::findItems()`):
   - Match against either the currently displayed (possibly Chinese) item text OR the underlying `VarType::getName()` so users can search by either Chinese or English parameter names in Chinese mode.
5. **Live Refresh** (`VarTreeView::changeEvent(QEvent *event)`):
   - On `QEvent::LanguageChange`:
     1. Call `model->updateHeader()`.
     2. Recursively refresh all existing `VarItem` nodes in-place (`update(...)`) without rebuilding the tree, preserving expansion and selection state.
     3. Refresh open persistent editors (e.g., `VarTrigger` buttons) by invoking `VarType::setEditorData()` on the editor widget (or updating via delegate).

---

## 5. Error Handling & Edge Cases

- Missing `qtbase_zh_CN.qm` on target machine: log nothing to user UI, continue with `vision_zh_CN.qm` active.
- Invalid `--lang` argument: print a clear warning to `stderr` and fall back to `QSettings` / system locale.
- Corrupted/unknown `UI/language` value in `QSettings`: ignore and fall back to system locale.
- Switching to the already-active language: no-op (avoid redundant `LanguageChange` broadcasts).
- Thread safety: `LanguageManager::setLanguage()` runs strictly on the Qt GUI thread.

---

## 6. Testing & Verification Plan

### Automated Unit Tests (`test_i18n`)
Add a lightweight Qt5 test executable (`tests/test_i18n.cpp`, wired via CMake/CTest) covering:
1. **`LanguageManager` resolution & persistence**:
   - Priority order: `--lang` override > `QSettings` > `QLocale::system()`.
   - Invalid `--lang` fallback; persistence round-trip (`setLanguage(..., true)` vs `persist = false`).
2. **Embedded `.qm` loading & translation coverage**:
   - Load `:/i18n/vision_zh_CN.qm` and verify non-empty Chinese translations across `MainWindow`, `VideoWidget`, `VarTypes`, and `PluginName` contexts.
3. **`VarTreeView` live switching & XML invariance**:
   - Build a sample `VarList` with child `VarInt`, `VarBool`, and `VarTrigger`.
   - Switch `English -> ChineseSimplified -> English` and verify `VarItem::text()`, header labels, `VarTrigger` button text, and bilingual search (`findItems`) all update dynamically.
   - Verify `VarType::getName()` and `VarXML` output remain strictly English after switching to Chinese.

### Manual & Build Verification
- Build `vision` and `test_i18n` with Ninja in `cmake-build-windows`.
- Run `test_i18n` and confirm all tests pass.
- Launch `vision` with `--lang zh_CN` and `--lang en`, switch live via the `Language` / `语言` menu, verify `VarTreeView` and control tabs update immediately, and verify `Save Settings` preserves English XML keys.
