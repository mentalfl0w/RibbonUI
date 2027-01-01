import QtQuick 2.15
import QtTest 1.2
import RibbonUIQML 1.3

Item {
    width: 700
    height: 410
    RibbonThemeCenter { id: panel; width: parent.width }
    RibbonLineEdit { id: editor; y: 300; focus: false }
    RibbonTabButton { id: tab; text: "Office"; checked: true; y: 340 }
    RibbonSwitchButton { id: local; x: 200; y: 300; grabberCheckedColor: "orange" }
    RibbonButton { id: normal; visible: false }
    RibbonButton { id: custom; visible: false; pressedColor: "#ef942f" }
    RibbonButton { id: both; visible: false; pressedColor: "#ef942f"; checkedColor: "#976231" }
    RibbonButton { id: triangle; visible: false; checked: true; iconSource: RibbonIcons.TriangleDown }
    RibbonIcon { id: glyph; visible: false; filled: true; iconSource: RibbonIcons.ArrowCircleLeft }
    TestCase {
        name: "ThemeCenter"
        when: windowShown
        SignalSpy { id: changes; target: RibbonTheme; signalName: "configurationChanged" }
        function init() {
            RibbonTheme.themeMode = RibbonThemeType.Light
            RibbonTheme.resetColors()
            changes.clear()
        }
        function cleanup() { RibbonTheme.resetColors() }
        function widget(name) {
            const item = findChild(panel, name)
            verify(!!item, name)
            return item
        }
        function test_filledGlyphs() {
            compare(triangle.ribbonIcon.text.charCodeAt(0), RibbonIcons_Filled.TriangleDown)
            compare(glyph.text.charCodeAt(0), RibbonIcons_Filled.ArrowCircleLeft)
            glyph.iconSource = RibbonIcons.PresenceOffline
            compare(glyph.text.charCodeAt(0), RibbonIcons.PresenceOffline)
            glyph.iconSource = 65
            compare(glyph.text, "A")
            glyph.iconSourceFilled = RibbonIcons_Filled.Save
            compare(glyph.text.charCodeAt(0), RibbonIcons_Filled.Save)
            glyph.filled = false
            compare(glyph.text, "A")
        }
        function test_buttonOverrides() {
            verify(RibbonTheme.applyAccent("#217346"))
            for (const dark of [false, true]) {
                RibbonTheme.themeMode = dark ? RibbonThemeType.Dark : RibbonThemeType.Light
                const colors = RibbonTheme.palette
                for (const raised of [false, true]) {
                    normal.showBg = custom.showBg = both.showBg = raised
                    compare(normal.checkedColor, String(raised ? colors.checked : colors.flatChecked))
                    compare(custom.checkedColor, "#ef942f")
                    compare(both.checkedColor, "#976231")
                }
            }
        }
        function test_live() {
            const light = RibbonTheme.lightPalette
            const dark = RibbonTheme.darkPalette
            mouseClick(widget("themePreset2"))
            compare(String(light.windowBorder), "#217346")
            verify(String(dark.windowBorder) !== "#7a7a7a")
            compare(tab.underlineCheckedColor, String(light.accent))
            compare(editor.selectionColor, light.selection)
            compare(local.grabberCheckedColor, "orange")
            verify(RibbonTheme.applyAccent("#217346"))
            compare(changes.count, 1)
            RibbonTheme.themeMode = RibbonThemeType.Dark
            compare(tab.underlineCheckedColor, String(dark.accent))
            compare(editor.selectionColor, dark.selection)
            compare(RibbonTheme.lightPalette, light)
            compare(RibbonTheme.darkPalette, dark)
            mouseClick(widget("followWindowBorder"))
            compare(String(dark.windowBorder), "#7a7a7a")
            compare(String(light.windowBorder), "#2c59b7")
            verify(String(light.accent) !== "#2e4c93")
            mouseClick(widget("restoreWord"))
            verify(!RibbonTheme.customAccent && RibbonTheme.borderFollowsAccent)
            verify(widget("followWindowBorder").checked)
            compare(String(dark.selection), "#4f5e7f")
            compare(String(light.selection), "#becde8")
        }
        function test_custom() {
            const f = widget("themeHex")
            f.text = "#FFFFFF00"
            mouseClick(widget("applyThemeColor"))
            verify(widget("themeError").visible)
            verify(!RibbonTheme.customAccent)
            verify(!RibbonTheme.applyAccent("tomato"))
            compare(changes.count, 0)
            f.text = "#a93875"
            f.forceActiveFocus()
            keyClick(Qt.Key_Return)
            tryCompare(RibbonTheme, "customAccent", true)
            compare(String(RibbonTheme.accentColor), "#a93875")
            compare(f.text, "#A93875")
            verify(!widget("themeError").visible)
            mouseClick(widget("themePreset0"))
            compare(String(RibbonTheme.palette.windowBorder), "#2c59b7")
        }
    }
}
