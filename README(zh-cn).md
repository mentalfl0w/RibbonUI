# RibbonUI

RibbonUI 是一个面向 Qt 桌面应用的 Ribbon 风格 UI 组件库，提供 Qt Quick 控件和原生 Qt Widgets 控件。组件涵盖功能区、窗口框架、表单输入、进度指示、表格、通知和弹窗，支持浅色与深色主题。

[English](README.md) · [组件一览](#组件一览) · [快速接入](#快速接入) · [设计工具](docs/Designer.md) · [应用模板](#应用模板)

![Modern 风格下的 RibbonUI 控件，左侧为 Qt Quick，右侧为原生 Qt Widgets](pictures/ribbon-controls.png)

## 选择模块

| 模块 | 接入入口 | 用途 |
| --- | --- | --- |
| `RibbonUIQML` | `import RibbonUIQML 1.3`，CMake `RibbonUI::QML` | Qt Quick 应用 |
| `RibbonUIWidget` | `<RibbonUIWidget/ribbonwidgets.h>`，CMake `RibbonUI::Widget` | C++ Qt Widgets 应用，无需 Qt Quick 或 QML |
| `RibbonUICore` | CMake `RibbonUI::Core` | 在 C++ 中使用共享的色板、尺寸、图标和命令 |

## 快速接入

需要 CMake 3.21+、支持 C++17 的编译器和 Qt SDK。新构建使用 Qt 6.12.1 LTS。Linux CI 同时覆盖 Qt 5.15.2。SDK 模块和平台细节见 [Qt 兼容性说明](docs/Qt-compatibility.md#验证)。每套 Qt SDK 使用独立构建目录。

```sh
git clone --recursive https://github.com/mentalfl0w/RibbonUI.git
cd RibbonUI
```

### Qt Quick

```sh
cmake -S . -B build/quick -DCMAKE_PREFIX_PATH="$QT_ROOT" -DCMAKE_BUILD_TYPE=Release
cmake --build build/quick --config Release --target RibbonUIAPP
```

运行 `build/quick/app/release` 下的 `RibbonUI-APP`，也可以在 Qt Creator 里构建和运行同一目标。

在 QML 场景中使用控件：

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

接入已有 CMake 工程：

```cmake
set(RIBBONUI_BUILD_EXAMPLES OFF)
add_subdirectory(path/to/RibbonUI)
target_link_libraries(myapp PRIVATE RibbonUI::QML)
```

动态模块的导入路径需指向包含 `RibbonUIQML` 的上级目录，默认是 `<build>/qml`。使用 `RibbonWindow` 时，启动顺序及 QWindowKit 注册见 [应用入口](apps/RibbonUIAPP/qml/source/example.cpp)。

### 原生 Qt Widgets

```sh
cmake -S . -B build/widgets -DCMAKE_PREFIX_PATH="$QT_ROOT" -DCMAKE_BUILD_TYPE=Release \
  -DRIBBONUI_BUILD_QUICK=OFF -DRIBBONUI_BUILD_WIDGET_APP=ON
cmake --build build/widgets --config Release --target RibbonUIAPPWidgets
```

运行 `build/widgets/app/release` 下的 `RibbonUI-APP-Widgets`。在已有 CMake 工程中接入：

```cmake
set(RIBBONUI_BUILD_QUICK OFF)
set(RIBBONUI_BUILD_WIDGETS ON)
add_subdirectory(path/to/RibbonUI)
target_link_libraries(myapp PRIVATE RibbonUI::Widget)
```

包含 `<RibbonUIWidget/ribbonwidgets.h>` 后，使用 `RibbonUIWidget` 命名空间。[原生 Widgets 指南](docs/NativeWidgets.md) 有完整的 Ribbon 窗口示例和组件映射。[NativeWidgets 示例](examples/NativeWidgets) 可作为独立的 CMake 下游工程构建。

## 组件一览

| 类别 | 常用组件 |
| --- | --- |
| 窗口与功能区 | `RibbonWindow`、`RibbonTabBar`、`RibbonTabPage`、`RibbonTabGroup`、`RibbonBottomBar` |
| 基础控件与输入 | `RibbonButton`、`RibbonPushButton`、`RibbonSlider`、`RibbonLineEdit`、`RibbonComboBox`、`RibbonSpinBox` 以及颜色、日期选择器 |
| 进度与数据 | `RibbonProgressBar`、`RibbonProgressRing`、`RibbonPageIndicator`、`RibbonTableView` |
| 反馈与浮层 | `RibbonMenu`、`RibbonPopupDialog`、`RibbonMessageBar`、`RibbonMessageListView` |
| 外观 | [主题、强调色与窗口边框](docs/Theme-center.md) |

## 文档与设计工具

- **1.3.0 开发版**的接入、迁移和原生组件用法见 [Qt 兼容性与迁移指南](docs/Qt-compatibility.md)和 [原生 Widgets 指南](docs/NativeWidgets.md)。
- [RibbonDocs](https://github.com/mentalfl0w/RibbonDocs) 维护[在线文档](https://doc.ourdocs.cn/docs/)的源码。1.3 文档提供中英文接入指南、组件映射、设计预览、主题和迁移说明。
- 两套交互预览均覆盖 Basic、Input、Progress、Indicator、Views、Others 六页。Qt Quick 在 Qt Creator 中运行预览项目，Widgets 在 Qt Designer 中使用 **表单 → 预览**。[构建并打开预览](docs/Designer.md)

## 应用模板

[RibbonTemplate](https://github.com/mentalfl0w/RibbonTemplate) 提供 1.3 的 Qt Quick 与原生 Qt Widgets 应用起点。配置新版模板时，将 `RIBBON_TEMPLATE_BACKEND` 设为 `QML` 或 `Widgets`。开发期间可通过 `RIBBONUI_CHECKOUT` 指定本地 RibbonUI 1.3 源码。[模板迁移清单](docs/Qt-compatibility.md#ribbontemplate-迁移)

## 许可与鸣谢

RibbonUI 采用 [GNU GPL v3](LICENSE)。项目使用 [QWindowKit](https://github.com/stdware/qwindowkit) 和 [Fluent System Icons](https://github.com/microsoft/fluentui-system-icons)。感谢 [FramelessHelper](https://github.com/wangwenx190/framelesshelper) 对早期窗口实现的支持，以及 [FluentUI](https://github.com/zhuzichu520/FluentUI) 提供的灵感。

[演示视频](https://www.bilibili.com/video/BV1ES411P78Q/) · [问题反馈](https://github.com/mentalfl0w/RibbonUI/issues) · [作者博客](https://blog.ourdocs.cn) · [邮件](mailto:mentalflow@ourdocs.cn)
