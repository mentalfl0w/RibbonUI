# Qt Widgets 编辑器示例

`QMainWindow` 通过 `setMenuWidget()` 承载一个 `QQuickWidget`。功能区直接使用
`RibbonTabBar`、`RibbonTabPage`、`RibbonTabGroup`、`RibbonPushButton` 和
`RibbonButton`。正文是原生 `QTextEdit`，可编辑、排版、插入表格并另存为 HTML。
在「开始」页可调整字体、字号、列表和对齐方式。点选样式会应用到选区，
未选中文字时则应用到当前段落。「插入」页提供日期、时间和表格命令。

## 构建与运行

在仓库根目录运行以下命令。把 `QT_ROOT` 设为所用 Qt SDK 的路径，例如
`/opt/Qt/6.12.1/gcc_64`。构建插件和示例时使用同一个 SDK，Qt 5 和 Qt 6
请使用不同的构建目录。示例依赖 Qt Widgets、Quick Widgets 和 RibbonUI 动态 QML 插件。

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH="$QT_ROOT" \
  -DRIBBONUI_BUILD_EXAMPLES=OFF -DRIBBONUI_BUILD_STATIC_LIB=OFF \
  -DRIBBONUI_QML_PLUGIN_DIRECTORY="$PWD/build/qml/RibbonUIQML"
cmake --build build --config Release

cmake -S examples/WidgetHost -B build/host -DCMAKE_PREFIX_PATH="$QT_ROOT" \
  -DRIBBONUI_IMPORT_ROOT="$PWD/build/qml"
cmake --build build/host --config Release
build/host/ribbon_widgethost
```

已有动态插件时可跳过第一组命令。`--import-root` 可以在启动时覆盖插件父目录，
该目录下应有 `RibbonUIQML/qmldir`。多配置生成器的可执行文件通常在 `Release` 子目录中。

```sh
build/host/ribbon_widgethost --dark --import-root "$PWD/build/qml"
build/host/ribbon_widgethost --smoke "$PWD/widget-host.png"
```

`--smoke` 启动真实窗口，触发加粗和还原、切换标签和主题，然后通过
`QWidget::grab()` 保存窗口截图并退出。退出码 0 表示上述检查和 PNG 写入成功。
该模式直接触发控件的点击信号，不覆盖鼠标命中测试和外部弹窗。

## 接入要点

- `RibbonUICore::Command` 提供图标编号、文本和快捷键，`QAction` 持有实时状态并执行操作。
  选区、文字样式和撤销状态发生变化时，编辑器会把状态同步到功能区。
- 两个 `RibbonComboBox` 读取光标处的字体和字号。用户选定新值后，通过
  `QTextEdit` 的槽更新文字格式并将焦点交还编辑器。
- 宿主让引擎和命令的生命周期覆盖整个视图。折叠时，QML 的 `implicitHeight`
  变化会同步到 `QQuickWidget`，把空间还给编辑器。
- `RibbonUICore::Palette` 与 `RibbonTheme` 共享颜色。功能区关闭背景采样，窗口框架、
  文件对话框和状态栏由 Qt Widgets 负责。

## 主题中心

点击右上角「主题」可打开 [主题中心](../../docs/Theme-center.md)。弹窗和功能区共用一个 QML 引擎。
变更主题时同步当前窗口和 QTextEdit 的 QPalette，包括选区和选中文字。窗口外框由系统绘制，
因此隐藏自绘边框开关。示例只在当前会话内使用所选颜色。`--smoke` 也会检查选区换色与还原。
