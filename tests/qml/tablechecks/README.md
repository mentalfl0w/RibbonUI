# RibbonTableView checks

Use the Qt SDK that built the shared RibbonUI plugin. The SDK needs Qt Quick Test, QtTest, the QML modules used by RibbonUI and `qmltestrunner`. Set `QT_ROOT` to the SDK prefix and `IMPORT_ROOT` to the directory containing `RibbonUIQML/qmldir`.

```sh
"$QT_ROOT/bin/qmltestrunner" -import "$IMPORT_ROOT" -input tests/qml/tablechecks/tst_RibbonTableView.qml
```

For CTest, configure a separate directory for each Qt version. No compilation is needed.

```sh
cmake -S tests/qml/tablechecks -B build/tablechecks \
    -DQMLTESTRUNNER="$QT_ROOT/bin/qmltestrunner" \
    -DRIBBONUI_IMPORT_ROOT="$IMPORT_ROOT"
ctest --test-dir build/tablechecks --output-on-failure
```

For headless Linux runs, set `QT_QPA_PLATFORM=offscreen` and `QT_QUICK_BACKEND=software`. Include the matching Qt and plugin libraries in the loader search path if needed.

The four tests check schema reuse during row updates, clearing and appending with and without a header, dynamic columns, and geometry changes with a custom component cell. A failed assertion or module import returns a nonzero exit status.
