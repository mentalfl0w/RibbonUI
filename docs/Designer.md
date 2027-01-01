# RibbonUI 1.3 的设计工具

`RibbonUICore` 提供公共类型、主题数据和图标。`RibbonUIQML` 是 QML 模块，入口是 `import RibbonUIQML 1.3`。`RibbonUIWidget` 是原生 C++ 控件库，入口是 `RibbonUI::Widget` 和 `<RibbonUIWidget/ribbonwidgets.h>`。

## Qt Widgets Designer

用运行 Designer 的同一套 Qt SDK、编译器和架构构建。下面以 Linux 和单配置构建为例。

```sh
cmake -S . -B build/designer -DCMAKE_PREFIX_PATH="$QT_ROOT" \
  -DRIBBONUI_BUILD_QUICK=OFF -DRIBBONUI_BUILD_DESIGNER=ON
cmake --build build/designer
QT_PLUGIN_PATH="$PWD/build/designer/plugins" "$QT_ROOT/bin/designer" \
  "$PWD/tests/designer/RibbonDesignerPreview.ui"
```

在 Widget Box 的 `RibbonUIWidget` 分类里可找到按钮、输入、进度、消息栏和 Ribbon 容器。示例表单包含 Basic、Input、Progress、Indicator、Views 和 Others 六个页签。它们复用 QWidget 版 App 的演示组件和交互。每个示例页在编辑器里以 `RibbonGalleryPage` 整体显示，独立使用的原生组件仍可从 Widget Box 拖入表单。项目内的 `RibbonUIWidgetPreview` 目标会为示例表单链接演示页实现。安装插件时，将 `plugins/designer` 下的插件放到同一 Qt SDK 的 Designer 插件目录。

### 打开独立预览窗口

在 Qt Widgets Designer 打开表单后，点 **Form → Preview…**（`Ctrl+R`）。可在 **Progress** 拖动滑块联动进度条和进度环，在 **Indicator** 翻页，在 **Views** 打开消息列表或表格，在 **Others** 打开菜单和弹窗、生成或清空通知。若 Widget Box 里没有 `RibbonUIWidget`，检查 `QT_PLUGIN_PATH` 是否指向上面命令中的 `plugins` 根目录，并确认插件与 Designer 使用相同的 Qt 版本、架构和构建配置。使用独立 Qt Designer 时，从该环境下启动 Designer，插件路径才会传入进程。

也可以直接运行同一张表单的 QWidget 预览程序。它随 Designer 选项构建，运行时可直接启动。

```sh
cmake --build build/designer --target RibbonUIWidgetPreview --config Release
./build/designer/app/release/RibbonUIWidgetPreview
```

## Qt Quick 六页交互预览

用与 Qt Creator 的 QML 设计进程或 Qt Design Studio 兼容的 Qt SDK 构建共享模块。

```sh
cmake -S . -B build/quick-design -DCMAKE_PREFIX_PATH="$QT_ROOT" \
  -DRIBBONUI_BUILD_QML_DESIGN_PREVIEW=ON
cmake --build build/quick-design
ctest --test-dir build/quick-design -R ribbon_qml_design_preview --output-on-failure
```

在 Qt Creator 中用对应的 Desktop Qt Kit 打开 `build/quick-design/design/RibbonUIQML/RibbonDesignPreview.qmlproject`。设计页面是 `RibbonGalleryPreviewForm.ui.qml`。按 **Run（Ctrl+R）** 打开原生交互窗口，依次切换 Basic、Input、Progress、Indicator、Views 和 Others。运行预览会加载 App 原有的页签和视图示例，支持编辑输入、拖动滑块、分页、操作表格和消息列表，以及打开菜单、弹窗和增删通知。

也可使用同一套 Qt 的 `qml` 直接打开该预览场景：

```sh
"$QT_ROOT/bin/qml" -I "$PWD/build/quick-design/qml" \
  "$PWD/build/quick-design/design/RibbonUIQML/RibbonGalleryPreview.qml"
```

设计画布可以检查表单结构和尺寸。完整的动态页内容和弹窗以运行预览为准。画布与运行预览应使用默认图形后端，强制软件渲染可能使 Modern 阴影和模糊区域发黑。
