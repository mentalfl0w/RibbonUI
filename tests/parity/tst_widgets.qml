import QtQuick 2.15
import QtTest 1.2
import RibbonUIQML 1.3

Rectangle {
    id: scene
    width: 800
    height: 480
    color: RibbonTheme.palette.canvas
    RibbonColorPicker { x: 16; y: 16; expanded: true }
    RibbonDatePicker { x: 16; y: 390; currentDate: new Date(2024, 1, 29) }
    RibbonTableView {
        x: 340; y: 18; width: 330; height: 120
        columnsData: ["Name", "Qty", "Status"]
        rowsData: [
            {"Name": "Paper", "Qty": "12", "Status": "Ready"},
            {"Name": "Ink", "Qty": "8", "Status": "Ready"},
            {"Name": "Envelopes", "Qty": "24", "Status": "Ready"}
        ]
    }
    RibbonRectangle {
        x: 698; y: 18; width: 80; height: 80
        color: RibbonTheme.palette.panel
        topLeftRadius: 24; bottomRightRadius: 24
        borderWidth: 1; borderColor: RibbonTheme.palette.stroke
        RibbonIcon { anchors.centerIn: parent; iconSource: RibbonIcons.Save; iconSize: 32 }
    }
    RibbonProgressBar { x: 340; y: 174; value: 0.64; showText: false }
    RibbonProgressRing { x: 585; y: 152; value: 0.64; showText: false }
    RibbonCheckBox { x: 340; y: 232; checked: true; text: "Show toolbar" }
    RibbonRadioButton { x: 504; y: 236; checked: true; text: "Landscape" }
    RibbonSwitchButton { x: 680; y: 230; checked: true }
    RibbonLineEdit { x: 340; y: 290; width: 194; height: 30; text: "RibbonUI"; showClearBtn: false }
    RibbonSpinBox { x: 562; y: 290; width: 96; height: 30; value: 42 }
    RibbonPageIndicator { x: 334; y: 362; count: 5; currentIndex: 2 }
    RibbonText { x: 340; y: 425; text: "Page 3 of 5"; viewOnly: true }

    TestCase {
        when: windowShown
        function test_widgetReference() {
            RibbonTheme.modernStyle = true
            scene.forceActiveFocus()
            mouseMove(scene, 799, 479)
            for (const mode of ["light", "dark"]) {
                RibbonTheme.themeMode = mode === "light" ? RibbonThemeType.Light : RibbonThemeType.Dark
                wait(450)
                grabImage(scene).save("qml-controls-" + mode + ".png")
            }
        }
    }
}
