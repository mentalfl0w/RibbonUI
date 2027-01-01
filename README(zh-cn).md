# RibbonUI

[English](README.md) · **简体中文**

面向 **Qt 5.15 和 Qt 6** 的功能区界面库，提供可折叠功能区、纸张视图，以及 **Qt Quick（QML）** 和 **原生 Qt Widgets** 共有的 **59 个组件类型**。

[RibbonDocs](https://doc.ourdocs.cn/zh-cn/docs/) · [组件目录](#59-个组件类型) · [可视化设计预览](#可视化设计预览) · [RibbonTemplate](#从应用模板开始)

![RibbonUIAPP 演示，包含启动引导、功能区、主题、选择器、文档控件和通知](pictures/showcase/app-demo.gif)

[原版演示动图](pictures/demo.gif) · [B 站演示视频](https://www.bilibili.com/video/BV1ES411P78Q/)

| Modern · 浅色 | Modern · 深色 |
| --- | --- |
| ![RibbonUIAPP 的 Modern 浅色界面](pictures/showcase/modern-light.webp) | ![RibbonUIAPP 的 Modern 深色界面](pictures/showcase/modern-dark.webp) |

| Classic · 浅色 | Classic · 深色 |
| --- | --- |
| ![RibbonUIAPP 的 Classic 浅色界面](pictures/showcase/classic-light.webp) | ![RibbonUIAPP 的 Classic 深色界面](pictures/showcase/classic-dark.webp) |

## 59 个组件类型

| 分类 | 常用组件 |
| --- | --- |
| [窗口与功能区](https://doc.ourdocs.cn/zh-cn/docs/menu_page/#window-and-ribbon) | Ribbon 窗口、标题栏、可折叠功能区、后台导航 |
| [按钮与输入](https://doc.ourdocs.cn/zh-cn/docs/menu_page/#buttons-and-input) | [按钮](https://doc.ourdocs.cn/zh-cn/docs/buttons/)、开关、输入框、滑块、颜色与日期选择器 |
| [进度与分页](https://doc.ourdocs.cn/zh-cn/docs/menu_page/#progress-and-pagination) | 进度条、进度环、忙碌指示器、分页控件 |
| [表格与视图](https://doc.ourdocs.cn/zh-cn/docs/menu_page/#tables-and-views) | 表格、纸张视图、消息列表 |
| [通知与弹层](https://doc.ourdocs.cn/zh-cn/docs/menu_page/#notifications-and-overlays) | 消息栏、菜单、对话框、引导、启动屏 |
| [主题与特效](https://doc.ourdocs.cn/zh-cn/docs/menu_page/#themes-and-effects) | 主题中心、图标、阴影、模糊 |

## 可视化设计预览

示例表单包含 **Basic、Input、Progress、Indicator、Views、Others** 六个页签。

| [Qt Creator · QML 设计画布](https://doc.ourdocs.cn/zh-cn/docs/design-tools/#qt-creator) | [Qt Designer · Widgets 表单预览](https://doc.ourdocs.cn/zh-cn/docs/design-tools/#qt-widgets-designer) |
| --- | --- |
| ![Qt Creator Form Editor 中的 QML 进度页](pictures/showcase/qt-creator.webp) | ![Qt Widgets Designer 表单预览中的原生进度页](pictures/showcase/qt-widgets-designer.webp) |

在 Qt Creator 中通过 **Design → Form Editor** 查看 QML 画布，在 Qt Designer 中通过 **Form → Preview** 查看原生表单。在 Qt Creator 按 **Ctrl+R** 运行预览，可切换页签、播放动画和操作弹窗。 [构建并打开预览](docs/Designer.md)

## 快速接入

使用 `git clone --recursive https://github.com/mentalfl0w/RibbonUI.git` 检出源码及子模块。构建需要 Qt 5.15 或 Qt 6、CMake 3.21+ 和 C++17 编译器。构建 `RibbonUIAPP` 可运行 Qt Quick 演示，构建 `RibbonUIAPPWidgets` 可运行原生演示。 [构建与接入指南](https://doc.ourdocs.cn/zh-cn/docs/getting-started/)

### Qt Quick

CMake 目标链接 `RibbonUI::QML`。Qt 6 使用 `import RibbonUI`，Qt 5.15 使用带版本的 `import RibbonUI 1.3`。旧项目的 `import RibbonUI 1.0` 可以继续使用。

```qml
import QtQuick 2.15
import RibbonUI

RibbonButton {
    text: qsTr("保存")
    iconSource: RibbonIcons.Save
}
```

### 原生 Qt Widgets

CMake 目标链接 `RibbonUI::Widget`。原生端可直接用于 C++ Widgets 工程，无需引入 Qt Quick。

```cpp
#include <RibbonUIWidget/ribbonwidgets.h>

auto *save = new RibbonUIWidget::RibbonButton(parent);
save->setText(QObject::tr("保存"));
```

[原生 Widgets 接入](docs/NativeWidgets.md) · [独立 Widgets 示例](examples/NativeWidgets)

两端共用 `RibbonUICore` 的色板、尺寸、图标与 C++ 命令类型，CMake 目标为 `RibbonUI::Core`。

## 从应用模板开始

[RibbonTemplate](https://github.com/mentalfl0w/RibbonTemplate) 提供可直接构建的桌面应用起点。Qt Quick 使用 `RIBBON_TEMPLATE_BACKEND=QML`，原生 Widgets 使用 `RIBBON_TEMPLATE_BACKEND=Widgets`。 [模板使用指南](https://doc.ourdocs.cn/zh-cn/docs/template/)

## 许可与鸣谢

RibbonUI 采用 [GNU GPL v3](LICENSE)。项目使用 [QWindowKit](https://github.com/stdware/qwindowkit) 和 [Fluent System Icons](https://github.com/microsoft/fluentui-system-icons)。感谢 [FramelessHelper](https://github.com/wangwenx190/framelesshelper) 对早期窗口实现的支持，以及 [FluentUI](https://github.com/zhuzichu520/FluentUI) 提供的灵感。

[问题反馈](https://github.com/mentalfl0w/RibbonUI/issues) · [作者博客](https://blog.ourdocs.cn) · [邮件](mailto:mentalflow@ourdocs.cn)
