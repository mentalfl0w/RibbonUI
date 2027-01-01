import QtQuick 2.15
import QtQuick.Window 2.15
import QtTest 1.2
import RibbonUIQML 1.3

Item {
    width: 1
    height: 1
    RibbonWindow {
        title: "RibbonUI"
        id: scene
        width: 600
        height: 320

        Column {
            x: 20
            y: 20
            spacing: 12
            RibbonSpinBox { value: 42; width: 120; height: 30 }
            RibbonCheckBox { text: "Show toolbar"; checked: true }
            RibbonRadioButton { text: "Landscape"; checked: true }
            RibbonSwitchButton { checked: true }
            RibbonLineEdit { width: 220; height: 32; text: "RibbonUI 1.2" }
        }
    }
    TestCase {
        when: windowShown
        function capture(name) {
            wait(500)
            const frame = grabImage(scene.contentItem)
            const x = Math.floor(scene.width / 2)
            const y = Math.floor(scene.height / 2)
            const top = scene.windowsTopFix
            const left = frame.pixel(0, y)
            compare(frame.pixel(scene.width - 1, y), left)
            compare(frame.pixel(x, top), left)
            compare(frame.pixel(x, scene.height - 1), left)
            verify(!Qt.colorEqual(left, frame.pixel(1, y)))
            if (scene.borderRadius > 0) {
                for (const edge of [0, scene.width - 1])
                    for (const row of [top, scene.height - 1])
                        verify(!Qt.colorEqual(frame.pixel(edge, row), left))
            }
            frame.save(name + ".png")
        }
        function test_capture() {
            RibbonTheme.modernStyle = true
            tryCompare(scene, "borderWidth", 1)
            RibbonTheme.themeMode = RibbonThemeType.Light
            capture("light")
            RibbonTheme.themeMode = RibbonThemeType.Dark
            capture("dark")
            scene.showMaximized()
            tryCompare(scene, "visibility", Window.Maximized)
            compare(scene.borderWidth, 0)
            compare(scene.borderRadius, 0)
            compare(scene.windowsTopFix, 0)
            tryCompare(scene.windowItems, "y", 0)
            scene.showNormal()
            tryCompare(scene, "borderWidth", 1)
            RibbonTheme.modernStyle = false
            tryCompare(scene, "borderWidth", 0)
        }
    }
}
