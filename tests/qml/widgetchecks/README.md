# RibbonUI widget checks

Run these checks against a built shared RibbonUI plugin with the same Qt SDK.
The import root is the directory containing `RibbonUIQML/qmldir`. Use separate
build directories for Qt 5 and Qt 6.

```sh
cmake -S tests/qml/widgetchecks -B build/widgetchecks \
  -DCMAKE_PREFIX_PATH="$QT_ROOT" \
  -DRIBBONUI_IMPORT_ROOT="$PWD/build/qml"
cmake --build build/widgetchecks --config Release
ctest --test-dir build/widgetchecks -C Release --output-on-failure
```

To build inside the project, add `enable_testing()` and
`add_subdirectory(tests/qml/widgetchecks)` after the RibbonUI::QML and RibbonUI::Core
targets are available. Build the `ribbon_widgetchecks` target and run
`ctest --test-dir build -C Release -R ribbon_widgetchecks --output-on-failure`.

The test loads a real `RibbonButton` using `import RibbonUIQML 1.3` in two
independent QQuickWidget engines. It verifies QAction state and command
metadata, palette propagation, local overrides, theme isolation and destruction
in two rounds. A palette change is simulated when the OS has no explicit color
scheme. CTest uses the offscreen platform and software backend. The test
exercises bindings and lifecycle only. It does not measure GPU performance,
native popup placement or mouse hit testing.
