import QtQuick 2.15
import QtTest 1.2
import RibbonUI 1.1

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
        function test_capture() {
            RibbonTheme.themeMode = RibbonThemeType.Light
            wait(500)
            grabImage(scene.contentItem).save("light.png")
            RibbonTheme.themeMode = RibbonThemeType.Dark
            wait(500)
            grabImage(scene.contentItem).save("dark.png")
        }
    }
}
