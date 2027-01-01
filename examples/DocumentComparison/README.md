# RibbonUI document comparison

The QML and Widgets executables open the same editable document with Home and Insert tabs, clipboard commands, font formatting, a color palette, a date picker and theme settings. Select text before applying a format, or place the cursor inside a word.

## Build and run

Use a Qt 6 SDK with Qt Quick and Qt Widgets. Build and run both applications with the same Qt SDK.

```sh
cmake -S . -B build/document-quick -DCMAKE_BUILD_TYPE=Release \
  -DRIBBONUI_BUILD_EXAMPLES=OFF \
  -DRIBBONUI_QML_PLUGIN_DIRECTORY="$PWD/build/document-quick/qml/RibbonUIQML"
cmake --build build/document-quick --config Release

cmake -S examples/DocumentComparison -B build/document-apps -DCMAKE_BUILD_TYPE=Release \
  -DRIBBONUI_IMPORT_ROOT="$PWD/build/document-quick/qml"
cmake --build build/document-apps --config Release
build/document-apps/document_qml
build/document-apps/document_widgets
```

## Measure on X11

The measuring script requires Python, NumPy, Pillow built with XCB support, and libXtst. Run from the repository root on an isolated Xvfb display with one logical pixel per device pixel. The script moves the pointer, sends clicks, and samples the screen at the two windows' fixed initial position.

```sh
xvfb-run -a -s '-screen 0 1280x900x24' dbus-run-session -- \
  env QT_QPA_PLATFORM=xcb QT_QUICK_CONTROLS_STYLE=Basic QSG_RENDER_LOOP=basic \
  QSG_RHI_BACKEND=opengl LIBGL_ALWAYS_SOFTWARE=1 QT_SCALE_FACTOR=1 \
  python3 examples/DocumentComparison/measure.py \
  build/document-apps/document_qml build/document-apps/document_widgets build/document-results
```

One warm-up launch per executable precedes seven measured launches. Order alternates between trials. Startup ends when the document area contains text. RSS is sampled after a short idle period. The Insert measurement ends when the toolbar region first visibly changes after the click. It includes the cost of screen polling and does not time the completion of the tab animation. The output contains screenshots and raw samples.
