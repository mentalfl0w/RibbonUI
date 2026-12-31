import QtQuick 2.15
import QtTest 1.2
import RibbonUI 1.1

Item {
    width: 360
    height: 260
    RibbonColorPicker { id: picker }
    RibbonDatePicker { id: calendar; y: 200 }
    SignalSpy { id: edits; target: picker; signalName: "activated" }
    TestCase {
        name: "Pickers"
        when: windowShown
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
            tryCompare(picker.children[1], "height", 28)
            mouseClick(picker, 46, 54)
            compare(picker.currentColor, "#0000ff")
            picker.editChannel(3, 128)
            compare(picker.currentColor, "#800000ff")
            compare(edits.count, 2)
            picker.currentColor = "red"
            compare(edits.count, 2)
            compare(picker.children[1].currentColor, "#ff0000")
        }
    }
}
