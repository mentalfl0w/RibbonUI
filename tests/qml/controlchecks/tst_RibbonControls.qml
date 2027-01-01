import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls 2.15
import QtTest 1.2
import RibbonUIQML 1.3

Item {
    id: scene
    width: 560
    height: 400

    RibbonButton { id: raised; x: 10; y: 10; text: "Raised" }
    RibbonButton { id: flat; x: 110; y: 10; text: "Flat"; showBg: false }
    RibbonLineEdit { id: field; x: 10; y: 60; width: 165; height: 28 }
    RibbonSpinBox { id: spin; x: 190; y: 60; width: 95; height: 28; value: 12 }
    RibbonTextEdit { id: multi; x: 300; y: 60 }
    RibbonRadioButton { id: radio; x: 310; y: 110; text: "Item" }
    RibbonPushButton {
        id: split
        x: 220
        y: 110
        iconSource: RibbonIcons.Save
        text: "Save"
        showTooltip: false
        RibbonMenuItem { id: first; text: "First" }
        RibbonMenuSeparator {}
        RibbonMenuItem { text: "Disabled"; enabled: false }
        RibbonMenuItem { id: last; text: "Last" }
    }
    RibbonSwitchButton { id: toggle; x: 12; y: 118; grabberCheckedColor: "#e89221" }
    RibbonCheckBox { id: box; x: 12; y: 168 }
    RibbonComboBox { id: combo; x: 10; y: 220; model: ["A", "B", "C"] }
    RibbonTabButton { id: tab; x: 315; y: 12; text: "Insert"; checked: true }
    RibbonSlider { id: slider; x: 214; y: 224; slideWidth: 120; showTooltip: false; value: 30 }

    TestCase {
        name: "RibbonControls"
        when: windowShown
        SignalSpy { id: primary; target: split; signalName: "clicked" }
        SignalSpy { id: selected; target: last; signalName: "triggered" }

        function init() {
            RibbonTheme.themeMode = RibbonThemeType.Light
            mouseMove(scene, 469, 294)
            primary.clear()
            selected.clear()
        }
        function cleanup() {
            first.menu.close()
            combo.popup.close()
            tryCompare(first.menu, "visible", false)
            tryCompare(combo.popup, "visible", false)
            split.enabled = true
            toggle.enabled = true
            box.checked = false
            radio.checked = false
            raised.enabled = true
            field.readOnly = false
            field.clear()
            scene.forceActiveFocus()
        }
        // QtTest crops grabImage(item) in logical units from a physical window
        // image. Sample from the scene origin to avoid an offset on HiDPI.
        function pixel(item, x, y) {
            const point = item.mapToItem(scene, x, y)
            const dpr = scene.Screen.devicePixelRatio
            return String(grabImage(scene).pixel(Math.floor(point.x * dpr), Math.floor(point.y * dpr)))
        }
        function test_roleSizesAndPalette() {
            compare(raised.background.radius, 5)
            compare(field.background.radius, 4)
            compare(combo.background.radius, 4)
            compare(first.menu.background.radius, 4)
            compare(RibbonTheme.metrics.panelRadius, 10)
            compare(RibbonTheme.metrics.splitRadius, 3)
            compare(tab.fontColor, String(RibbonTheme.palette.ink))
            verify(raised.hoverColor !== flat.hoverColor)
            verify(raised.pressedColor !== flat.pressedColor)
            verify(split.buddyHoverColor !== split.hoverColor)
            RibbonTheme.themeMode = RibbonThemeType.Dark
            compare(tab.fontColor, String(RibbonTheme.darkPalette.ink))
            compare(tab.underlineCheckedColor, String(RibbonTheme.darkPalette.accent))
            compare(toggle.grabberCheckedColor, "#e89221")
            compare(first.hoverColor, String(RibbonTheme.darkPalette.menuHighlight))
        }
        function test_windowBorder() {
            compare(String(RibbonTheme.palette.windowBorder), "#2c59b7")
            compare(String(RibbonTheme.palette.stroke), "#d1d1d0")
            RibbonTheme.themeMode = RibbonThemeType.Dark
            compare(String(RibbonTheme.palette.windowBorder), "#7a7a7a")
            compare(String(RibbonTheme.palette.stroke), "#595959")
        }
        function test_clearAndFocus() {
            field.forceActiveFocus(Qt.TabFocusReason)
            field.text = "Ribbon"
            tryCompare(field.background.border, "color", RibbonTheme.palette.fieldFocus)
            verify(field.clearBtn.visible)
            field.readOnly = true
            verify(!field.clearBtn.visible)
            field.readOnly = false
            mouseClick(field.clearBtn)
            compare(field.text, "")
            verify(field.activeFocus)
        }
        function test_darkFieldAndPopup() {
            compare(String(field.selectionColor), "#becde8")
            compare(String(combo.popup.background.maskBorderColor), "#b5b4b5")
            RibbonTheme.themeMode = RibbonThemeType.Dark
            for (const input of [field, multi.textedit, combo.contentItem, spin.contentItem]) {
                compare(String(input.selectionColor), "#4f5e7f")
                compare(String(input.selectedTextColor), "#ffffff")
            }
            compare(String(field.background.color), "#383838")
            field.forceActiveFocus(Qt.TabFocusReason)
            tryVerify(function() { return String(field.background.border.color) === "#869ccd" })
            compare(String(first.menu.background.color), "#303131")
            compare(String(first.menu.background.border.color), "#5c5d5d")
            compare(String(combo.popup.background.maskBorderColor), "#5c5d5d")
            compare(combo.popup.background.radius, 5)
            compare(first.hoverColor, "#2a4299")
        }
        function test_darkButtonFeedback() {
            RibbonTheme.themeMode = RibbonThemeType.Dark
            compare(String(raised.background.color), "#626262")
            compare(String(raised.background.border.color), "#7f7f7f")
            compare(flat.hoverColor, "#5e5d5d")
            compare(flat.pressedColor, "#5c5c5c")
            mouseMove(raised, 8, 6)
            tryVerify(function() { return pixel(raised, 8, 5) === "#818181" })
            mousePress(raised, 8, 6)
            try {
                tryVerify(function() { return pixel(raised, 8, 5) === "#424242" })
            } finally {
                mouseRelease(raised, 8, 6)
            }
            raised.enabled = false
            fuzzyCompare(raised.opacity, 0.3, 0.001)
        }
        function test_checkPreview() {
            RibbonTheme.themeMode = RibbonThemeType.Dark
            compare(box.iconFilledBgColor, "#2143ab")
            compare(box.iconColor, "#ffffff")
            // A label-free indicator stays centred regardless of style padding.
            // Probe between the check glyph and the top edge, outside the 60% preview.
            const cx = box.width / 2
            const cy = box.height / 2
            const top = cy - 0.375 * box.btnSize
            mouseMove(box, cx, cy)
            tryVerify(function() {
                return pixel(box, cx, cy) === "#2143ab" && pixel(box, cx, top) !== "#2143ab"
            })
            verify(!box.checked)
            mouseClick(box, cx, cy)
            verify(box.checked)
            mouseMove(scene, 469, 294)
            tryVerify(function() { return pixel(box, cx, top) === "#2143ab" })
        }
        function test_switchAndRadio() {
            const wasModern = RibbonTheme.modernStyle
            try {
                RibbonTheme.modernStyle = true
                radio.checked = true
                compare(String(radio.indicator.color), "#2c59b7")
                RibbonTheme.themeMode = RibbonThemeType.Dark
                compare(String(radio.indicator.color), "#658ee5")
                RibbonTheme.modernStyle = false
                compare(String(radio.indicator.color), "#2e4bb3")
                radio.checked = false
                compare(String(radio.indicator.color), "#000000")
            } finally {
                RibbonTheme.modernStyle = wasModern
            }
            toggle.checked = false
            verify(Qt.colorEqual(toggle.grabberUncheckedColor, "#292929"))
            verify(Qt.colorEqual(toggle.grabberColor, "white"))
            mousePress(toggle)
            try {
                verify(Qt.colorEqual(toggle.grabberColor, "#f8f8f8"))
            } finally {
                mouseRelease(toggle)
            }
            verify(toggle.checked)
            compare(toggle.grabberCheckedColor, "#e89221")
        }
        function test_splitDarkStates() {
            RibbonTheme.themeMode = RibbonThemeType.Dark
            const arrow = split.width - 6
            mouseMove(split, 8, 6)
            tryVerify(function() {
                return pixel(split, 8, 5) === "#414140" && pixel(split, arrow, 5) === "#383838"
            })
            mouseMove(split, arrow, 6)
            tryVerify(function() {
                return pixel(split, 8, 5) === "#383838" && pixel(split, arrow, 5) === "#414140"
            })
            mousePress(split, arrow, 6)
            try {
                tryVerify(function() { return pixel(split, arrow, 5) === "#5b5b5c" })
            } finally {
                mouseRelease(split, arrow, 6)
            }
            tryCompare(first.menu, "opened", true)
            compare(primary.count, 0)
        }
        function test_spinSingleStep() {
            spin.value = 12
            mouseClick(spin.up.indicator)
            compare(spin.value, 13)
            mouseClick(spin.down.indicator)
            compare(spin.value, 12)
            spin.forceActiveFocus(Qt.TabFocusReason)
            keyClick(Qt.Key_Up)
            compare(spin.value, 13)
        }
        function test_splitMouse() {
            mouseClick(split, 12, 12)
            compare(primary.count, 1)
            verify(!first.menu.visible)
            mouseClick(split, split.width - 5, 12)
            tryCompare(first.menu, "opened", true)
            compare(primary.count, 1)
            keyClick(Qt.Key_Escape)
            tryCompare(first.menu, "visible", false)
            split.enabled = false
            mouseClick(split, 12, 12)
            compare(primary.count, 1)
        }
        function test_splitKeys() {
            split.forceActiveFocus(Qt.TabFocusReason)
            keyClick(Qt.Key_Space)
            keyClick(Qt.Key_Return)
            compare(primary.count, 2)
            keyClick(Qt.Key_Down, Qt.AltModifier)
            tryCompare(first.menu, "opened", true)
            tryCompare(first.menu, "currentIndex", 0)
            keyClick(Qt.Key_Down)
            tryCompare(first.menu, "currentIndex", 3)
            keyClick(Qt.Key_Return)
            tryCompare(selected, "count", 1)
            compare(primary.count, 2)
        }
        function test_toggleAndCheck() {
            toggle.checked = false
            mouseClick(toggle)
            compare(toggle.checked, true)
            toggle.enabled = false
            mouseClick(toggle)
            compare(toggle.checked, true)
            box.checked = false
            box.forceActiveFocus(Qt.TabFocusReason)
            keyClick(Qt.Key_Space)
            compare(box.checked, true)
        }
        function test_sliderAndCombo() {
            slider.value = 30
            mouseClick(slider, slider.width - 11, slider.height / 2)
            compare(slider.value, 31)
            mouseClick(slider, 10, slider.height / 2)
            compare(slider.value, 30)
            combo.currentIndex = 0
            mouseClick(combo)
            tryCompare(combo.popup, "opened", true)
            keyClick(Qt.Key_Down)
            keyClick(Qt.Key_Return)
            tryCompare(combo, "currentIndex", 1)
        }
    }
}
