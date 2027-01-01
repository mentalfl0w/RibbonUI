# RibbonUIAPP with Qt Widgets

This executable follows the layout of the original RibbonUIAPP gallery and uses native RibbonUI Widgets. It includes the Basic, Input, Progress, Indicator, Views and Others tabs, the RibbonUI artwork and paper view, the backstage menu, notifications, and a tour.

Build from the repository root with Qt 5 or Qt 6 available to CMake.

```sh
cmake -S . -B build/app-widgets -DCMAKE_BUILD_TYPE=Release \
  -DRIBBONUI_BUILD_QUICK=OFF -DRIBBONUI_BUILD_WIDGET_APP=ON
cmake --build build/app-widgets --config Release
build/app-widgets/app/release/RibbonUI-APP-Widgets
```

For a side-by-side comparison, build the original `RibbonUIAPP` target with `RIBBONUI_BUILD_EXAMPLES=ON`. Both executables accept `--modern --no-tour` to start in the modern theme with the Basic tab ready for comparison. The tour remains available from the title bar.
