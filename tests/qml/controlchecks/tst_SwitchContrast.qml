import QtQuick 2.15
import QtTest 1.2
import RibbonUIQML 1.3

Item {
    id: scene
    width: 160
    height: 80
    Component { id: button; RibbonSwitchButton {} }
    TestCase {
        name: "SwitchContrast"
        when: windowShown
        property var toggle
        property var label
        function init() {
            RibbonTheme.themeMode = RibbonThemeType.Light
            RibbonTheme.resetColors()
            toggle = createTemporaryObject(button, scene)
            label = findChild(toggle, "switchStateLabel")
            verify(!!label && label.visible)
        }
        function cleanup() { RibbonTheme.resetColors() }
        function check(checked, fill, ink) {
            toggle.checked = checked
            tryVerify(function() { return Qt.colorEqual(label.parent.color, fill) })
            const value = checked ? toggle.grabberTextCheckedColor : toggle.grabberTextUncheckedColor
            verify(typeof value === "string" && Qt.colorEqual(value, ink), String(fill))
            verify(Qt.colorEqual(label.color, ink), String(fill))
        }
        function test_themeAndLocalColors() {
            check(true, "#2850a4", "white")
            RibbonTheme.themeMode = RibbonThemeType.Dark
            check(true, "#8aaaeb", "black")
            verify(RibbonTheme.applyAccent("#007e83"))
            check(true, "#007e83", "white")
            toggle.grabberCheckedColor = "orange"
            toggle.grabberUncheckedColor = "indigo"
            RibbonTheme.resetColors()
            check(true, "orange", "black")
            check(false, "indigo", "white")
            toggle.grabberCheckedColor = "blue"
            toggle.grabberUncheckedColor = "yellow"
            check(true, "blue", "white")
            check(false, "yellow", "black")
        }
        function test_translucentTrack() {
            toggle.grabberUncheckedColor = "transparent"
            check(false, "transparent", "black")
            RibbonTheme.themeMode = RibbonThemeType.Dark
            check(false, "transparent", "white")
            toggle.grabberUncheckedColor = "#40ffffff"
            toggle.contrastBaseColor = "black"
            check(false, "#40ffffff", "white")
            toggle.contrastBaseColor = "white"
            check(false, "#40ffffff", "black")
        }
        function test_thresholdAndOverrides() {
            for (const fill of ["#757575", "#767676", "#777777"]) {
                toggle.grabberCheckedColor = fill
                check(true, fill, fill === "#757575" ? "white" : "black")
            }
            toggle.grabberTextCheckedColor = "#ffeedd"
            toggle.grabberTextUncheckedColor = "#123456"
            check(true, "#777777", "#ffeedd")
            check(false, "white", "#123456")
        }
        function test_transition() {
            toggle.grabberCheckedColor = "black"
            check(false, "white", "black")
            let midFrames = 0
            let interpolated = false
            label.parent.colorChanged.connect(function() {
                const r = label.parent.color.r
                if (r > 0 && r < 1) ++midFrames
            })
            label.colorChanged.connect(function() {
                if (!Qt.colorEqual(label.color, "white") && !Qt.colorEqual(label.color, "black"))
                    interpolated = true
            })
            check(true, "black", "white")
            verify(midFrames > 0 && !interpolated)
        }
    }
}
