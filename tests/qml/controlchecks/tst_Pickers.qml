import QtQuick 2.15
import QtTest 1.2
import RibbonUI 1.3

Item {
    width: 360
    height: 450
    RibbonColorPicker { id: picker }
    RibbonDatePicker { id: calendar; y: 400 }
    SignalSpy { id: edits; target: picker; signalName: "activated" }
    SignalSpy { id: dateEdits; target: calendar; signalName: "activated" }
    TestCase {
        name: "Pickers"
        when: windowShown
        function test_calendarPopup() {
            calendar.currentDate = new Date(2024, 1, 29)
            mouseClick(findChild(calendar, "calendarButton"))
            const popup = findChild(calendar, "calendarPopup")
            tryCompare(popup, "opened", true)
            verify(popup.y < 0)
            popup.moveMonth(1)
            compare(popup.month.getMonth(), 2)
            keyClick(Qt.Key_Escape)
            tryCompare(popup, "visible", false)
            compare(calendar.currentDate.getDate(), 29)
            mouseClick(findChild(calendar, "calendarButton"))
            tryCompare(popup, "opened", true)
            dateEdits.clear()
            mouseClick(findChild(calendar, "calendarToday"))
            tryCompare(popup, "visible", false)
            compare(calendar.currentDate.toDateString(), new Date().toDateString())
            compare(dateEdits.count, 1)
        }
        function test_monthEnds() {
            calendar.currentDate = new Date(2024, 0, 31)
            calendar.select(2024, 2, 31)
            compare(calendar.currentDate.getDate(), 29)
            calendar.select(2025, 2, 29)
            compare(calendar.currentDate.getDate(), 28)
            calendar.select(99, 12, 30)
            compare(calendar.currentDate.getFullYear(), 99)
        }
        function test_channels() {
            picker.colors = ["red", "blue"]
            const swatches = findChild(picker, "themeSwatches")
            tryCompare(swatches, "height", 22)
            mouseClick(swatches, 36, 11)
            compare(picker.currentColor, "#0000ff")
            mouseClick(findChild(picker, "moreColors"))
            compare(picker.expanded, true)
            picker.editChannel(3, 128)
            compare(picker.currentColor, "#800000ff")
            compare(edits.count, 2)
            picker.currentColor = "red"
            compare(edits.count, 2)
            compare(swatches.currentColor, "#ff0000")
        }
    }
}
