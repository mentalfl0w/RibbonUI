# RibbonUI

A Microsoft Ribbon–inspired UI library for Qt desktop applications, with Qt Quick controls and native Qt Widgets. It includes a ribbon and window shell, form inputs, progress indicators, tables, notifications, dialogs, and light and dark themes.

[简体中文](README%28zh-cn%29.md) · [Component guide](#components) · [Integration](#quick-start) · [Design tools](docs/Designer.md) · [Project template](#project-template)

![RibbonUI controls in Modern style, Qt Quick on the left and native Qt Widgets on the right](pictures/ribbon-controls.png)

## Choose a module

| Module | Entry point | Use it for |
| --- | --- | --- |
| `RibbonUIQML` | `import RibbonUIQML 1.3`, CMake `RibbonUI::QML` | Qt Quick applications |
| `RibbonUIWidget` | `<RibbonUIWidget/ribbonwidgets.h>`, CMake `RibbonUI::Widget` | C++ Qt Widgets applications, with no Qt Quick or QML dependency |
| `RibbonUICore` | CMake `RibbonUI::Core` | Shared palette, metrics, icons, and commands for C++ applications |

## Quick start

Build requirements are CMake 3.21+, a C++17 compiler, and a Qt SDK. Use Qt 6.12.1 LTS for new builds. Linux CI also covers Qt 5.15.2. See the [Qt compatibility guide](docs/Qt-compatibility.md#验证) for SDK modules and platform details. Use a separate build directory for each Qt SDK.

```sh
git clone --recursive https://github.com/mentalfl0w/RibbonUI.git
cd RibbonUI
```

### Qt Quick

```sh
cmake -S . -B build/quick -DCMAKE_PREFIX_PATH="$QT_ROOT" -DCMAKE_BUILD_TYPE=Release
cmake --build build/quick --config Release --target RibbonUIAPP
```

Run `RibbonUI-APP` from `build/quick/app/release`. Qt Creator can build and run the same target.

Use this in a QML scene:

```qml
import QtQuick 2.15
import RibbonUIQML 1.3

Item {
    width: 320
    height: 160

    RibbonButton {
        anchors.centerIn: parent
        text: qsTr("Save")
        iconSource: RibbonIcons.Save
    }
}
```

To add the library to an existing CMake project:

```cmake
set(RIBBONUI_BUILD_EXAMPLES OFF)
add_subdirectory(path/to/RibbonUI)
target_link_libraries(myapp PRIVATE RibbonUI::QML)
```

For a dynamic module, the import path must contain the `RibbonUIQML` directory. The default is `<build>/qml`. For `RibbonWindow` startup and QWindowKit registration, see the [application entry point](apps/RibbonUIAPP/qml/source/example.cpp).

### Native Qt Widgets

```sh
cmake -S . -B build/widgets -DCMAKE_PREFIX_PATH="$QT_ROOT" -DCMAKE_BUILD_TYPE=Release \
  -DRIBBONUI_BUILD_QUICK=OFF -DRIBBONUI_BUILD_WIDGET_APP=ON
cmake --build build/widgets --config Release --target RibbonUIAPPWidgets
```

Run `RibbonUI-APP-Widgets` from `build/widgets/app/release`. In an existing CMake project:

```cmake
set(RIBBONUI_BUILD_QUICK OFF)
set(RIBBONUI_BUILD_WIDGETS ON)
add_subdirectory(path/to/RibbonUI)
target_link_libraries(myapp PRIVATE RibbonUI::Widget)
```

Include `<RibbonUIWidget/ribbonwidgets.h>` and use the `RibbonUIWidget` namespace. The [native integration guide](docs/NativeWidgets.md) shows a complete ribbon window and component mapping. The [NativeWidgets example](examples/NativeWidgets) is a standalone CMake consumer.

## Components

| Area | Examples |
| --- | --- |
| Window and ribbon | `RibbonWindow`, `RibbonTabBar`, `RibbonTabPage`, `RibbonTabGroup`, `RibbonBottomBar` |
| Controls and input | `RibbonButton`, `RibbonPushButton`, `RibbonSlider`, `RibbonLineEdit`, `RibbonComboBox`, `RibbonSpinBox` and color/date pickers |
| Progress and data | `RibbonProgressBar`, `RibbonProgressRing`, `RibbonPageIndicator`, `RibbonTableView` |
| Feedback and overlays | `RibbonMenu`, `RibbonPopupDialog`, `RibbonMessageBar`, `RibbonMessageListView` |
| Styling | [Theme, accent color, and window border](docs/Theme-center.md) |

## Documentation and design tools

- For the **1.3.0 development tree**, start with the [Qt compatibility and migration guide](docs/Qt-compatibility.md) and [native Widgets guide](docs/NativeWidgets.md).
- [RibbonDocs](https://github.com/mentalfl0w/RibbonDocs) is the source for the [online documentation](https://doc.ourdocs.cn/docs/). The 1.3 documentation covers integration, component mapping, design previews, themes and migration in English and Simplified Chinese.
- Both interactive previews cover Basic, Input, Progress, Indicator, Views, and Others. Run the Qt Quick preview project from Qt Creator, or open the Widgets form through Qt Designer’s **Form → Preview**. [Build and open the previews](docs/Designer.md)

## Project template

[RibbonTemplate](https://github.com/mentalfl0w/RibbonTemplate) provides Qt Quick and native Qt Widgets application starters for 1.3. Use `RIBBON_TEMPLATE_BACKEND=QML` or `Widgets` when configuring the updated template. During development, `RIBBONUI_CHECKOUT` selects a local RibbonUI 1.3 checkout. [Template migration checklist](docs/Qt-compatibility.md#ribbontemplate-迁移)

## License and credits

RibbonUI is distributed under the [GNU GPL v3](LICENSE). It uses [QWindowKit](https://github.com/stdware/qwindowkit) and [Fluent System Icons](https://github.com/microsoft/fluentui-system-icons). Thanks to [FramelessHelper](https://github.com/wangwenx190/framelesshelper) for earlier window integration and [FluentUI](https://github.com/zhuzichu520/FluentUI) for inspiration.

[Demo video](https://www.bilibili.com/video/BV1ES411P78Q/) · [Issues](https://github.com/mentalfl0w/RibbonUI/issues) · [Author’s blog](https://blog.ourdocs.cn) · [Email](mailto:mentalflow@ourdocs.cn)
