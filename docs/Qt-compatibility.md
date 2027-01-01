# RibbonUI 1.3.0 开发版

Qt 6 使用 `import RibbonUI`，Qt 5.15 使用带版本的 `import RibbonUI 1.3`。既有的 `import RibbonUI 1.0` 和 `import RibbonUI 1.1` 可继续使用。QML 的组件名沿用原名，`RibbonUI.version` 返回发行版本。1.3 版升级时应重编使用 C++ 头文件的程序，并将旧的 `Ribbon::` 引用迁移到 `RibbonUICore::` 或 `RibbonUIWidget::`。

## RibbonTemplate 迁移

[RibbonTemplate](https://github.com/mentalfl0w/RibbonTemplate) 的 1.3 模板通过 `RIBBON_TEMPLATE_BACKEND` 选择 Qt Quick 或原生 Widgets。Quick 对 Qt 5 和 Qt 6 分别使用独立的 QML 源目录。迁移旧模板时核对下列入口。

| 位置 | 1.3.0 接入 |
| --- | --- |
| Git 子模块 | 公开发布时将 `3rdparty/RibbonUI` 固定到对应 1.3 提交。开发时用 `RIBBONUI_CHECKOUT` 指定本地源码。QWindowKit 由 RibbonUI 的子模块管理。 |
| CMake | Quick 链接 `RibbonUI::QML`，Qt 6 静态构建另链接 `RibbonUIQMLplugin`。原生模板链接 `RibbonUI::Widget`。 |
| QML | 模块 URI 沿用 `RibbonUI`，库资源仍位于 `qrc:/qt/qml/RibbonUI/`。 |
| C++ | 引入 `<RibbonUIQML/ribbonqml.h>`，在 `QGuiApplication` 前调用 `RibbonUIQML::initialize()`，加载窗口前调用 `RibbonUIQML::registerWindowTypes()`。静态模块使用 `RibbonUIPlugin`，Qt 5 的静态注册函数为 `qml_static_register_types_RibbonUI()`。 |
| 部署 | 配置 QML 导入根目录以便查找 `RibbonUI/qmldir`。Windows 自定义复制逻辑对应 `RibbonUIQML.dll`；模块安装、应用打包及 Debug 后缀要和当前 SDK 及构建配置一致。 |

应用资源前缀与库模块 URI 各自管理。模板自己的主场景 URL 跟随其 `qt_add_qml_module` 资源前缀；库内资源使用 `/qt/qml/RibbonUI/`。接入细节和静态启动顺序可对照 [RibbonUIAPP 的 C++ 入口](../apps/RibbonUIAPP/qml/source/example.cpp)和 [CMake 配置](../apps/RibbonUIAPP/qml/CMakeLists.txt)。

## 主题与控件

- `RibbonTheme.palette` 随明暗模式更新。`lightPalette` 和 `darkPalette` 可供局部设置 `isDarkMode` 的控件选择。保留原有颜色属性，应用显式传入的值优先。原示例默认勾选 Custom colors，展示 1.1.1 中的彩色开关和复选框。取消勾选可查看统一主题色。
- 面板、输入背景、选中态、悬停态、按压态与前景色分别取自 `panel`、`field`、`checked`、`hover`、`pressed` 与 `ink`。强调色使用 `accent`，其上文字用 `onAccent`。
- `RibbonTheme.metrics` 以逻辑像素计量，默认值见[外观与交互](#外观与交互)。组合按钮的接缝保留直角。圆形手柄、胶囊开关和系统窗框按自身几何处理。
- 系统颜色方案未知时按应用调色板判断。Linux 无原生模糊时使用实色画布。

## 渲染和启动

- `RibbonRectangle.clipToRadius` 默认开启。需要裁切子内容的圆角仍使用蒙版，明确不需要时可关闭。Qt 6.7 以上可用原生逐角半径，较早版本采用统一圆角 Rectangle 或非对称 Canvas。Qt Quick 纯软件后端无法执行着色器，子项退回矩形裁切，模糊退回色块。
- `RibbonBlur` 关闭或不透明遮罩完全覆盖时释放采样对象。工具栏、底栏不与正文相交时跳过正文采样。纸张和功能区阴影只绘制轮廓。
- `RibbonSplashScreen.delayMS` 默认 0，原库默认 2000，原示例显式指定 3000。正数表示从开始加载到启动主窗口实例化的最短等待。可见窗口优先在首次交换画面后触发 `finished`，受遮挡时有 1 秒兜底。隐藏窗口完成创建即可触发。主窗口仍须继承 Window。
- `RibbonTabPage.animationsActive` 供页内动画绑定，预加载的邻页不需要播放动画。示例同步考虑折叠状态。表格换列时重建模型和委托，同一列结构下替换行复用委托。无列时 `model` 和委托为空，建议通过 `modelRows`、`modelColumns` 和 `appendRow` 访问。

### 启动顺序和新版 Qt

- 原示例通过 `RibbonSplashScreen.homeArgs` 将 `deferShowUntilIncubated` 传给 `RibbonWindow`。主窗口对象创建完成后，先监听首帧交换，再显示主窗口。其他程序默认仍在原来的时机显示。普通隐藏窗口仍由应用自行显示。
- 首页分组加载完成后，示例才开放输入页的相邻预加载。直接选中输入页会立即请求加载。页内容全部就绪后，`Qt.callLater` 合并通知，回调只识别当次 Loader 的实例。引导支持延后到达的目标和多个步骤共用同一目标。
- 后台菜单等所有页签加入 SwipeView 后再定位首页，保留已选页面的重新打开行为。消息列表合并批量更新，折叠时不预取屏外条目，展开时仍可滚动浏览全部消息。
- `RibbonUI.ensureTranslator()` 仅在引擎还没有翻译器时初始化默认翻译器。应用可以显式调用 `setTranslator` 切换翻译器，或用 `initTranslator` 重新扫描翻译。
- Qt 6.12 原生 `Color.transparent` 计算阴影透明度。组合按钮菜单可通过原生 `separatorsCollapsible` 隐藏多余分隔线。Qt 5 和较早 Qt 6 继续使用兼容实现。组件表格单元格显式识别 Component，避免受对象字符串格式影响。
- Qt 6.12 的 Windows 构建使用 MSVC 2022 或 MinGW 15.1，Linux 发布构建使用 Ubuntu 24.04。使用与 Qt SDK 匹配的部署工具，macOS 最低部署版本由所选 Qt SDK 和工具链决定。RibbonUI 直接链接公开的 Quick API，QWindowKit 仍需要与 Qt 匹配的私有开发模块。

## 共享 C++ 接口和 Widgets 接入

`RibbonUI::Core` 只依赖 Qt Core 和 Gui，使用 C++17。C++ 和 QML 的图标枚举由核心目录里的公共码位表生成。现有项目可直接 `add_subdirectory(path/to/RibbonUI/src/RibbonUICore)` 再链接 `RibbonUI::Core`。也可将顶层选项 `RIBBONUI_BUILD_QUICK` 设为 OFF 跳过 Quick、QWindowKit 和原示例。

- `RibbonUICore::Palette` 与 `RibbonUICore::Metrics` 提供和 QML 一致的颜色与尺寸。
- `RibbonUICore::Icon`、`RibbonUICore::FilledIcon` 提供对应字形编号。宿主仍负责加载字体或提供 QIcon。
- `RibbonUICore::Command` 提供命令描述和 `QAction` 状态转换。实时状态、快捷键与生命周期归宿主所有。应用通过信号保持同步。
- 多引擎应用应从目标引擎取单例。旧的无参数 C++ 访问器适用于单引擎。应用级的语言翻译器仍由 Qt 全局管理。
- [Widgets 接入样例](../examples/WidgetHost/README.md) 使用一个 QQuickWidget 承载现有功能区，正文用 QTextEdit。运行这个样例需要 Quick 和共享 QML 插件。原示例的构建目标和启动入口未变。

## 外观与交互

沿用 1.1.1 的分组方式、字重与控件密度。浅色功能区用近白底和深色文字，深色模式将功能区、输入区、纸面分别着色。选中的页签加粗并显示短蓝线，仍可用 `highlight` 显式强调特殊页签。浅色经典模式保留蓝色标题栏。纸页恢复原有圆角，深色模式下用浅色轮廓光。自定义强调色和窗口边框见[主题中心](Theme-center.md)。

| 角色 | 共享属性 | 逻辑像素 |
| --- | --- | --- |
| 现代纸页、经典纸页 | pageRadius、controlRadius | 10、5 |
| 分体按钮外侧 | splitRadius | 3 |
| 复选框 | indicatorRadius | 3 |
| 输入框、菜单项与无底按钮 | fieldRadius | 4 |
| 带底普通按钮 | controlRadius | 5 |
| 菜单 | menuRadius | 4 |
| 功能区 | panelRadius | 10 |

- `ribbon` 区分功能区与文档，`fieldStroke` 用于编辑框。无底按钮使用 `flatHover` 和 `flatPressed`，分体按钮另一半使用 `buddyHover`。菜单独立使用 `menuHighlight`。滑块的前段、轨道与手柄分别使用 `sliderFill`、`sliderTrack` 和 `sliderThumb`。
- 鼠标悬停、按下与键盘焦点各有反馈。分体按钮支持 Space、Enter、向下方向键、Alt+下方向键、F4 和 Esc。可以传入 `iconSourceFilled` 指定填充图标，未指定时保留常规字形。菜单锚定在触发按钮下方。
- 功能区为折叠按钮保留独立点击区域。数字框让 Qt 原生 SpinBox 处理命中、连按和按键，编辑区避开上下箭头。滑块用局部渐变和小圆绘制投影，纸页与功能区的轮廓阴影不采样整个内容层。
- `RibbonUICore::Palette` 和 `RibbonUICore::Metrics` 新增字段。替换本地开发版后请重编插件与使用这些头文件的应用。

## 减少未使用的对象

- `RibbonText`、`RibbonLineEdit`、`RibbonTextEdit` 在第一次允许的右键点击时创建菜单。菜单由对应的编辑器持有，后续点击复用。仅展示的标签和密码模式下的单行输入框不会应右键请求创建菜单。
- `RibbonButton`、`RibbonPushButton` 和 `RibbonMenuItem` 在首次满足提示条件时创建提示框。等待、移出、按下和禁用仍由原有提示组件处理。
- `RibbonTabPage` 内的分组由各自的内容宽度决定，避免异步创建时把临时的零宽度写回分组。读取分组对象请等到 `containerItemUpdated` 发出，再调用 `getItem(index)`。
- 新属性 `RibbonTabPage.preloadDelay` 单位为毫秒。默认值 0 保留邻页立即异步预加载。原示例只给进度页设置 250。用户很快返回时取消等待，直接选中时跳过等待并同步完成尚未结束的加载。自定义页面较重时，请先检查首次选中的响应时间。
- `RibbonSplashScreen.releaseContentOnFinish` 默认关闭。示例中设为 `true`，在主窗就绪、启动窗隐藏后卸载启动内容，保留主窗和启动窗对象。重新显示会重新创建内容，依赖内容内部状态的应用请保持默认值。

### 图形资源和可见区域

- 功能区内部列表的空白高亮项不再执行尺寸动画，切页移动仍为 250 ms。页签的选中线独立绘制。
- 对设有正 `preloadDelay` 的页面，标准功能区仍提前创建分组。若页面位于启用裁切的 ListView 内部且完全在视口外，则暂时隐藏其加载内容。直接选中、滑动中进入视口或尚未完全滑出时照常显示。请在 `containerItemUpdated` 后访问组对象，避免以可见性判断是否完成加载。
- 引导关闭会取消挂起的刷新，断开高亮采样，并阻止退出回调在关闭后重新显示遮罩。重新打开时再进入当前步骤。
- 没有改变应用全局纹理图集大小。首次实际显示进度环时，Qt 仍可按需创建并保留图集。

## 验证

每套 SDK 使用独立构建目录。Qt 5.15.2 需 Qt Graphical Effects。Qt 6 的构建与 CI 基线为 6.12.1 LTS。需安装 Qt 5 Compatibility、Shader Tools 和 Image Formats 模块。原版的 QWindowKit 和 Qt5QMLPlugin 子模块应按仓库记录的提交检出。

```sh
git submodule update --init --recursive
cmake -S . -B build -DCMAKE_PREFIX_PATH="$QT_ROOT" -DCMAKE_BUILD_TYPE=Release \
  -DRIBBONUI_QML_PLUGIN_DIRECTORY="$PWD/build/qml/RibbonUI"
cmake --build build --config Release
cmake -S src/RibbonUICore -B build/core-tests -DCMAKE_PREFIX_PATH="$QT_ROOT" -DCMAKE_BUILD_TYPE=Release
cmake --build build/core-tests --config Release
ctest --test-dir build/core-tests -C Release --output-on-failure
```

控件键鼠测试见 [交互回归](../tests/qml/controlchecks/README.md)。其他测试分别见 [圆角和模糊](../tests/qml/renderchecks/README.md)、[表格](../tests/qml/tablechecks/README.md) 与 [双引擎](../tests/qml/widgetchecks/README.md)。图形测试需要支持着色器的显示环境。

## 选择器与原生 Widgets

完整的组件映射、独立构建和示例见 [原生 Widgets](NativeWidgets.md)。

Qt 5.15 和 Qt 6 共用三个选择器，统一从 `RibbonUI` 模块导入。

| 组件 | 可读写属性 | 用户操作 |
| --- | --- | --- |
| RibbonSwatchColorPicker | currentColor、colors | 默认六行十列主题色，支持键盘和鼠标 |
| RibbonColorPicker | currentColor、colors | 主题颜色、标准色和当前颜色预览，展开“其他颜色”可编辑 RGBA |
| RibbonDatePicker | currentDate | 支持日历弹层和年月日输入，换月时超出月末的日期自动回退到最后一天 |

颜色面板用 QML 的 `expanded` 或 C++ 的 `setExpanded(true)` 展开通道编辑区。

三个选择器均提供 `activated(value)`。程序设置选中值时只触发属性变化通知。日期按本地日历处理，年份输入范围为 1 到 9999。

### 使用 C++ 组件

在顶层打开 `RIBBONUI_BUILD_WIDGETS` 并链接 `RibbonUI::Widget`。仅使用原生组件时可以关闭 Quick。下列命令同时构建并运行原生测试。

```sh
cmake -S . -B build/native -DRIBBONUI_BUILD_QUICK=OFF -DRIBBONUI_WIDGET_TESTS=ON
cmake --build build/native
ctest --test-dir build/native --output-on-failure
```

```cpp
#include <ribbonpickers.h>
#include <ribboncontrols.h>

auto *picker = new RibbonUIWidget::RibbonColorPicker(parent);
picker->swatchPicker()->setColors({QColor(Qt::red), QColor(Qt::blue)});
picker->setCurrentColor(QColor(44, 89, 183));
auto *date = new RibbonUIWidget::RibbonDatePicker(parent);
date->setCurrentDate(QDate(2024, 2, 29));
```

`ribbonpickers.h` 还提供 `RibbonSpinBox` 和独立的 `RibbonSwatchColorPicker`。
`ribboncontrols.h` 提供 `RibbonCheckBox`、`RibbonRadioButton`、`RibbonSwitchButton` 和 `RibbonLineEdit`。这些组件从 QWidget 调色板判断明暗模式，使用 Core 的默认颜色。QML 的运行时主题覆盖不会自动传给 Widgets。

### 对比依赖升级前后的窗口

分别构建基线和升级后的共享插件。Linux 基线需加 `-DCMAKE_POSITION_INDEPENDENT_CODE=ON`。在同一显示器、字体、DPI 和 Qt SDK 下，分别指定插件目录的父目录，使用独立的测试构建目录。以下命令以 Linux 为例。

```sh
for version in before after; do
    root="$PWD/build/$version/qml"
    out="$PWD/build/visual-$version"
    cmake -S tests/parity -B "$out" -DRIBBONUI_IMPORT_ROOT="$root"
    cmake --build "$out"
    scene="$PWD/tests/parity/tst_scene.qml"
    (cd "$out" && ./ribbon_visualchecks -input "$scene" -import "$root")
done
cmp build/visual-{before,after}/light.png
cmp build/visual-{before,after}/dark.png
```

场景通过 `RibbonUIQML::registerWindowTypes()` 注册 QWindowKit，在 RibbonWindow 中展示五个控件，包含应用绘制的标题栏。测试会采样四边和四角，并检查最大化与还原时的边框宽度。截图不包含操作系统合成的阴影和外框。
