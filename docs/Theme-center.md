# 主题中心

在 RibbonUIAPP 顶部点「设置」，再点后台左下角的「设置」。主题中心支持 Word 原色、青碧、松绿、紫罗兰、莓红、赤铜和石板灰，也可以输入六位十六进制颜色，按 Enter 或点击「应用」。示例将颜色和边框跟随开关保存到现有配置的 Theme 组。明暗模式和经典、现代风格独立切换。

主界面「自定义颜色」按钮默认选中，保留示例给开关、复选框逐个指定的演示色。取消选中后可查看统一配色。应用自己显式指定的颜色仍然优先。

## 使用默认色与自定义色

原色模式直接使用 1.1.1 分别取样的明暗色值。下表中的颜色彼此独立。选择自定义色后，程序根据每个位置的背景和用途派生颜色。过亮或过暗时会调整亮度，主题中心显示实际采用的色值。普通悬停底色、分隔线和警示色保留原有含义。

| 用途 | C++ 与 QML 角色 | Word 浅色 | Word 深色 |
| --- | --- | --- | --- |
| 现代普通窗口边框 | windowBorder | #2C59B7 | #7A7A7A |
| 当前标签下划线 | accent | #2E4C93 | #8AAAEB |
| 输入焦点 | fieldFocus | #486495 | #869CCD |
| 文字选区 | selection | #BECDE8 | #4F5E7F |
| 功能区 | ribbon | #F4F5F3 | #2D2D2D |
| 输入框底色 | field | #FFFFFF | #383838 |

「恢复 Word 原色」还会将边框跟随选项恢复为开启。仅输入 #2C59B7 会把这个蓝色用作自定义色，其他位置仍会按算法派生。经典、最大化和全屏窗口延续原有处理，不叠加现代普通窗口的 1 像素边框。

## 开关内的文字

开关使用自己的底色 `switchFill`，自定义主题下按画布对比度调整，与标签下划线的提亮程度分开。明暗模式、主题或局部颜色变化时，开关会根据轨道正在显示的颜色选择黑字或白字。用线性 sRGB 的相对亮度 L 比较 (L + 0.05) / 0.05 和 1.05 / (L + 0.05)，较高者决定文字颜色。文字直接切换，滑块和轨道仍保留动画。

开关的 `grabberCheckedColor` 和 `grabberUncheckedColor` 可以单独设置。半透明轨道默认与当前功能区底色合成。若开关放在其他表面，可将 `contrastBaseColor` 绑定到承载它的实色背景。显式指定 `grabberTextCheckedColor` 或 `grabberTextUncheckedColor` 可覆盖相应状态的自动选色。外部标签仍使用 `textColor`。

其他控件可调用 QML 的 `RibbonTheme.contrastingText(fill, surface)` 或 C++ 的 `RibbonUICore::Palette::contrastingText(fill, surface)`。省略 surface 时默认按白底合成，不透明底色可直接传一个参数。

## 在其他项目中使用

Qt 5.15 和 Qt 6 均可直接嵌入主题编辑器。为便于窄窗口换行，可把它放进可垂直滚动的区域。纯原生窗框的应用可设置 `showWindowBorder: false`。

```qml
import QtQuick 2.15
import RibbonUIQML 1.3

RibbonThemeCenter {
    width: parent.width
}
```

也可直接操作所在引擎的 `RibbonTheme`。

```js
RibbonTheme.applyAccent("#007E83")  // 输入无效时返回 false，并保留现有配色
RibbonTheme.borderFollowsAccent = false  // 边框锁定为对应明暗模式的 Word 原色
RibbonTheme.resetColors()  // 退回原色模式
```

- 保存时监听 `configurationChanged`，同时保存 `customAccent`、`accentColor` 和 `borderFollowsAccent`，也可用空字符串表示原色。组件库本身不写设置。恢复时先设置颜色，再设置边框跟随选项。
- `palette` 表示当前模式。局部明暗覆盖使用 `lightPalette` 和 `darkPalette`。自定义色变更时两个对象一起更新，引用保持有效。多引擎宿主用各自的单例。
- C++ 使用 `RibbonUICore::Palette::forAccent(dark, seed, followBorder)`，传入无效的 `QColor{}` 读取原色。颜色表在 `core/include/ribbonstyle.h`。结构已扩展，需同时重编库、插件和使用该头文件的宿主。
- [Qt Widgets 示例](../examples/WidgetHost/README.md) 的原生编辑器与功能区共用同一套颜色。宿主自行决定是否跨会话保存。

## 模糊效果

组件内模糊由 `RibbonBlur` 对目标区域采样并执行高斯模糊。半径为 0 时显示清晰采样。切换样式、移动容器时，功能区、底栏及消息栏按当前坐标取样。功能区、底栏与正文无交集时跳过采样。不可见、效果关闭、完全不透明遮罩或无目标时释放采样层。纯软件 Qt Quick 场景图使用色块回退。Windows 或 macOS 的系统窗口材质另由窗口和平台负责。
