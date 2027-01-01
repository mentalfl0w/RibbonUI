# 原生 Widgets

使用 `RibbonUI::Widget` 构建 C++17 桌面程序。目标只链接 RibbonUI::Core 和 Qt Widgets 及其传递依赖。字体和启动图标由资源文件打包。原有的 [WidgetHost](../examples/WidgetHost) 仍可用于嵌入 Quick。

## 运行文档示例

```sh
cmake -S examples/NativeWidgets -B build/document -DCMAKE_PREFIX_PATH="$QT_ROOT"
cmake --build build/document --config Release
```

运行构建目录内的 `native_ribbon`。选中文字后可改变字号、字体、字形与颜色。“Insert”页可以插入日期，左上角的设置按钮打开主题中心。传入 `--snapshot` 可将当前窗口保存为工作目录下的 `document.png` 并退出。详见 [main.cpp](../examples/NativeWidgets/main.cpp)。

## 集成到已有工程

```cmake
set(RIBBONUI_BUILD_QUICK OFF)
set(RIBBONUI_BUILD_WIDGETS ON)
add_subdirectory(path/to/RibbonUI)
target_link_libraries(myapp PRIVATE RibbonUI::Widget)
```

如需在同一项目中同时构建 QML 模块，保留 `RIBBONUI_BUILD_QUICK=ON` 并初始化子模块。Quick 的窗口由 QWindowKit 管理，原生窗口使用 QWidget 和 QWindow 的系统拖动与缩放接口。

```cpp
#include <RibbonUIWidget/ribbonwidgets.h>
#include <QApplication>

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    RibbonUIWidget::RibbonWindow window;
    auto *tabs = new RibbonUIWidget::RibbonTabBar;
    auto *page = new RibbonUIWidget::RibbonTabPage;
    page->setTitle(QObject::tr("Home"));
    auto *group = new RibbonUIWidget::RibbonTabGroup;
    group->setText(QObject::tr("Color"));
    group->contentLayout()->addWidget(new RibbonUIWidget::RibbonSwatchColorPicker);
    page->addGroup(group);
    tabs->addPage(page);
    window.setTabBar(tabs);
    window.setView(new RibbonUIWidget::RibbonPaperView);
    window.setBottomBar(new RibbonUIWidget::RibbonBottomBar);
    RibbonUIWidget::setWidgetTheme(&window, false, true);
    window.show();
    return app.exec();
}
```

`setWidgetTheme(scope, dark, modern, accent)` 设置一个窗口或子树的主题。省略最后一个参数使用默认色板。可用 `widgetPalette(widget)` 读取实际颜色。QML 引擎中的主题单例和各个原生窗口分别保存主题状态。

## 组件映射

以下 59 个类型均与 QML 组件同名，位于 C++ 命名空间 `RibbonUIWidget`。引入 `ribbonwidgets.h` 或对应的独立头文件。带界面的类型继承 QWidget 或其子类，属性容器、引导步骤、表格委托与阴影分别使用对应的原生 Qt 基类。

### [窗口、功能区和后台导航](../src/RibbonUIWidget/include/RibbonUIWidget/ribbonshell.h)

| 组件 | C++ 基类 |
| --- | --- |
| `RibbonTabButton` | `QAbstractButton` |
| `RibbonTabGroup` | `QWidget` |
| `RibbonTabPage` | `QScrollArea` |
| `RibbonTabBar` | `QWidget` |
| `RibbonView` | `QWidget` |
| `RibbonTitleBar` | `QWidget` |
| `RibbonBottomBar` | `QWidget` |
| `RibbonWindow` | `QWidget` |
| `RibbonBackStageGroup` | `QWidget` |
| `RibbonBackStagePage` | `RibbonBackStageGroup` |
| `RibbonBackStageMenuItem` | `QAbstractButton` |
| `RibbonBackStageView` | `QWidget` |

### [按钮、菜单、输入和滚动](../src/RibbonUIWidget/include/RibbonUIWidget/ribboninputs.h)

| 组件 | C++ 基类 |
| --- | --- |
| `RibbonButton` | `QToolButton` |
| `RibbonMenuItem` | `RibbonButton` |
| `RibbonMenuSeparator` | `QWidget` |
| `RibbonMenu` | `QMenu` |
| `RibbonPushButton` | `RibbonButton` |
| `RibbonTextBoxMenu` | `RibbonMenu` |
| `RibbonComboBox` | `QComboBox` |
| `RibbonTextEdit` | `QPlainTextEdit` |
| `RibbonSlider` | `QSlider` |
| `RibbonScrollBar` | `QScrollBar` |
| `RibbonScrollIndicator` | `QWidget` |

### [选择与单行编辑](../src/RibbonUIWidget/include/RibbonUIWidget/ribboncontrols.h)

| 组件 | C++ 基类 |
| --- | --- |
| `RibbonCheckBox` | `QCheckBox` |
| `RibbonRadioButton` | `QRadioButton` |
| `RibbonSwitchButton` | `QCheckBox` |
| `RibbonLineEdit` | `QLineEdit` |

### [数字、颜色和日期](../src/RibbonUIWidget/include/RibbonUIWidget/ribbonpickers.h)

| 组件 | C++ 基类 |
| --- | --- |
| `RibbonSpinBox` | `QSpinBox` |
| `RibbonSwatchColorPicker` | `QWidget` |
| `RibbonColorPicker` | `QWidget` |
| `RibbonDatePicker` | `QWidget` |

### [消息、弹窗、提示、引导和启动屏](../src/RibbonUIWidget/include/RibbonUIWidget/ribbonoverlays.h)

| 组件 | C++ 基类 |
| --- | --- |
| `RibbonMessage` | `QWidget` |
| `RibbonMessageListView` | `QScrollArea` |
| `RibbonMessageBar` | `QWidget` |
| `RibbonMessageBarGroup` | `QWidget` |
| `RibbonToolTip` | `QLabel` |
| `RibbonPopup` | `QWidget` |
| `RibbonPopupDialog` | `RibbonPopup` |
| `RibbonTourContent` | `QWidget` |
| `RibbonTourItem` | `QObject` |
| `RibbonTour` | `RibbonPopup` |
| `RibbonSplashScreenContent` | `QWidget` |
| `RibbonSplashScreen` | `QWidget` |

### [文本、图标、形状和效果](../src/RibbonUIWidget/include/RibbonUIWidget/ribbonvisuals.h)

| 组件 | C++ 基类 |
| --- | --- |
| `RibbonObject` | `QObject` |
| `RibbonIcon` | `QWidget` |
| `RibbonText` | `QTextEdit` |
| `RibbonSurface` | `QWidget` |
| `RibbonRectangle` | `RibbonSurface` |
| `RibbonBlur` | `RibbonRectangle` |
| `RibbonShadow` | `QGraphicsDropShadowEffect` |

### [纸张视图](../src/RibbonUIWidget/include/RibbonUIWidget/ribbonpaper.h)

| 组件 | C++ 基类 |
| --- | --- |
| `RibbonPaperView` | `RibbonView` |

### [进度、等待和分页](../src/RibbonUIWidget/include/RibbonUIWidget/ribbonprogress.h)

| 组件 | C++ 基类 |
| --- | --- |
| `RibbonBusyBar` | `RibbonAnimation` |
| `RibbonBusyRing` | `RibbonAnimation` |
| `RibbonProgressBar` | `RibbonAnimation` |
| `RibbonProgressRing` | `RibbonProgressBar` |
| `RibbonPageIndicator` | `QWidget` |

### [表格与委托](../src/RibbonUIWidget/include/RibbonUIWidget/ribbontable.h)

| 组件 | C++ 基类 |
| --- | --- |
| `RibbonDelegateChoice` | `QStyledItemDelegate` |
| `RibbonTableView` | `QTableView` |

### [主题](../src/RibbonUIWidget/include/RibbonUIWidget/ribbonwidgettheme.h)

| 组件 | C++ 基类 |
| --- | --- |
| `RibbonThemeCenter` | `QWidget` |

## 交互和生命周期

- 对按钮调用 `setDefaultAction()` 可绑定现有 QAction。分栏按钮用 `ribbonMenu()` 管理菜单。文本框的右键菜单按需创建。
- 用 `RibbonTabPage::addGroupFactory()` 延迟加载分组，用 `RibbonBackStageView::addPageFactory()` 延迟加载后台页。将内容交给窗口、布局或弹层时按 Qt 的父子对象规则转移所有权。
- 普通现代窗口绘制一圈边框，最大化和全屏时移除。Windows 11 的窗口圆角为 7 个逻辑像素。Widgets 的普通窗口不套用 Quick 的系统顶部补偿。
- `RibbonSurface` 支持四角分别设置半径。`RibbonRectangle::contentItem()` 容纳需要裁切的子控件。将 `RibbonShadow` 传给目标的 `setGraphicsEffect()` 应用阴影。
- 表格用 `setColumnsData()` 设置列名，`setRowsData()` 接收由 QVariantMap 组成的 QVariantList。列的可编辑性由 `setColumnsReadability()` 控制。通过 `setCellFactory()` 创建可见行中的自定义控件。表头和行号参与模型索引，工厂接收从 0 开始的数据行号。
- `RibbonPaperView::pageLayout()` 用于排版页面内容。进度值范围为 0 到 1。等待动画与不确定进度在隐藏时暂停刷新。
- `RibbonBlur` 通过 QWidget 抓取和 QGraphicsBlurEffect 生成背景。父级捕获会跳过包含自身的子树，避免反馈。嵌套遮罩的实时刷新、半透明效果以及系统合成的窗口外框可能与 Qt Quick 不同。

## 验证

```sh
cmake -S . -B build/native -DRIBBONUI_BUILD_QUICK=OFF -DRIBBONUI_WIDGET_TESTS=ON
cmake --build build/native --config Release
ctest --test-dir build/native -C Release --output-on-failure
```

`ribbon_native_coverage` 从 QML 模块的构建清单生成实例化检查。可视类型在浅色经典和深色现代主题下分别绘制，另外五组测试验证输入、窗口、弹层、选择器、表格、绘制和动画。覆盖检查不衡量像素误差。

用同一 Qt 版本、缩放、字体和显示服务器运行下列命令，分别生成两组浅色和深色截图。Linux 无显示器时可使用 Xvfb 和 OpenGL。QML 端需先构建共享插件。

```sh
build/native/tests/widget/ribbon_native_gallery
"$QT_ROOT/bin/qmltestrunner" -import "$PWD/build/qml" -input tests/parity/tst_widgets.qml
```

输出文件为 `widgets-controls-{light,dark}.png` 与 `qml-controls-{light,dark}.png`。参考场景比较正常状态的选择器、表格、图标、圆角、进度、输入与分页。字形栅格化、阴影、圆角抗锯齿、系统菜单与日期弹层仍可能存在差异。窗口边框的单独检查见 [Qt 兼容性说明](Qt-compatibility.md)。
