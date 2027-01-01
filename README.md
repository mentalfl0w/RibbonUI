# RibbonUI

**English** · [简体中文](README%28zh-cn%29.md)

A Ribbon-style desktop UI library for **Qt 5.15 and Qt 6**, with a collapsible ribbon, document views, and **59 component types** for **Qt Quick (QML)** and **native Qt Widgets**.

[RibbonDocs](https://doc.ourdocs.cn/docs/) · [Component catalog](#59-component-types) · [Design previews](#visual-design-previews) · [RibbonTemplate](#start-with-a-template)

![RibbonUIAPP walkthrough with ribbon navigation, themes, pickers, document controls and notifications](pictures/showcase/app-demo.gif)

[Original demo GIF](pictures/demo.gif) · [Demo video on Bilibili](https://www.bilibili.com/video/BV1ES411P78Q/)

| Modern · Light | Modern · Dark |
| --- | --- |
| ![RibbonUIAPP in Modern light mode](pictures/showcase/modern-light.webp) | ![RibbonUIAPP in Modern dark mode](pictures/showcase/modern-dark.webp) |

| Classic · Light | Classic · Dark |
| --- | --- |
| ![RibbonUIAPP in Classic light mode](pictures/showcase/classic-light.webp) | ![RibbonUIAPP in Classic dark mode](pictures/showcase/classic-dark.webp) |

## 59 component types

| Category | Highlights |
| --- | --- |
| [Window and ribbon](https://doc.ourdocs.cn/docs/menu_page/#window-and-ribbon) | Ribbon window, title bar, collapsible ribbon, and backstage navigation |
| [Buttons and input](https://doc.ourdocs.cn/docs/menu_page/#buttons-and-input) | [Buttons](https://doc.ourdocs.cn/docs/buttons/), toggles, text fields, sliders, and color and date pickers |
| [Progress and pagination](https://doc.ourdocs.cn/docs/menu_page/#progress-and-pagination) | Progress bars and rings, busy indicators, and pagination |
| [Tables and views](https://doc.ourdocs.cn/docs/menu_page/#tables-and-views) | Table view, document view, and message list |
| [Notifications and overlays](https://doc.ourdocs.cn/docs/menu_page/#notifications-and-overlays) | Message bars, menus, dialogs, guided tours, and splash screens |
| [Themes and effects](https://doc.ourdocs.cn/docs/menu_page/#themes-and-effects) | Theme center, icons, shadows, and blur |

## Visual design previews

Open the sample forms and explore **Basic, Input, Progress, Indicator, Views, and Others**.

| [Qt Creator · QML Form Editor](https://doc.ourdocs.cn/docs/design-tools/#qt-creator) | [Qt Designer · Widgets Form Preview](https://doc.ourdocs.cn/docs/design-tools/#qt-widgets-designer) |
| --- | --- |
| ![Qt Creator Form Editor showing the QML RibbonUI Progress tab](pictures/showcase/qt-creator.webp) | ![Qt Widgets Designer showing the native RibbonUI Progress tab in Form Preview](pictures/showcase/qt-widgets-designer.webp) |

Use **Design → Form Editor** for QML and **Form → Preview** for Widgets. In Qt Creator, run the preview with **Ctrl+R** to try animations, tab switching, and popup interactions. [Build and open the previews](docs/Designer.md)

## Quick start

Clone with submodules using `git clone --recursive https://github.com/mentalfl0w/RibbonUI.git`. Use Qt 5.15 or Qt 6 with CMake 3.21+ and C++17. From the checkout, build `RibbonUIAPP` for the Qt Quick gallery or `RibbonUIAPPWidgets` for the native gallery. [Build and integration guide](https://doc.ourdocs.cn/docs/getting-started/)

### Qt Quick

Link your CMake target to `RibbonUI::QML`. In Qt 6, use `import RibbonUI`. On Qt 5.15, use the versioned form `import RibbonUI 1.3`. Existing `import RibbonUI 1.0` lines still work.

```qml
import QtQuick 2.15
import RibbonUI

RibbonButton {
    text: qsTr("Save")
    iconSource: RibbonIcons.Save
}
```

### Native Qt Widgets

Link your CMake target to `RibbonUI::Widget`. The native frontend works in a C++ Widgets project without a Qt Quick dependency.

```cpp
#include <RibbonUIWidget/ribbonwidgets.h>

auto *save = new RibbonUIWidget::RibbonButton(parent);
save->setText(QObject::tr("Save"));
```

[RibbonUIWidget integration](docs/NativeWidgets.md) · [Standalone Widgets example](examples/NativeWidgets)

Both frontends share `RibbonUICore` for palettes, metrics, icons and C++ command types. Its CMake target is `RibbonUI::Core`.

## Start with a template

[RibbonTemplate](https://github.com/mentalfl0w/RibbonTemplate) provides a ready-to-build desktop application in either frontend. Set `RIBBON_TEMPLATE_BACKEND=QML` for Qt Quick or `RIBBON_TEMPLATE_BACKEND=Widgets` for native Widgets. [Template guide](https://doc.ourdocs.cn/docs/template/)

## License and credits

RibbonUI is distributed under the [GNU GPL v3](LICENSE). It uses [QWindowKit](https://github.com/stdware/qwindowkit) and [Fluent System Icons](https://github.com/microsoft/fluentui-system-icons). Thanks to [FramelessHelper](https://github.com/wangwenx190/framelesshelper) for earlier window integration and [FluentUI](https://github.com/zhuzichu520/FluentUI) for inspiration.

[Issues](https://github.com/mentalfl0w/RibbonUI/issues) · [Author’s blog](https://blog.ourdocs.cn) · [Email](mailto:mentalflow@ourdocs.cn)
