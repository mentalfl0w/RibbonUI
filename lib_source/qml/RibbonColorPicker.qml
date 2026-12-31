import QtQuick 2.15
import RibbonUI 1.1

Column {
    id: root
    property bool isDarkMode: RibbonTheme.isDarkMode
    property color currentColor: "#2c59b7"
    property alias colors: swatches.colors
    signal activated(color value)
    spacing: 8

    function editChannel(channel, value) {
        var c = [currentColor.r, currentColor.g, currentColor.b, currentColor.a]
        c[channel] = value / 255
        currentColor = Qt.rgba(c[0], c[1], c[2], c[3])
        activated(currentColor)
    }

    Rectangle {
        width: 252
        height: 32
        radius: RibbonTheme.metrics.fieldRadius
        border.color: swatches.ribbonColors.stroke
        color: root.currentColor
    }
    RibbonSwatchColorPicker {
        id: swatches
        isDarkMode: root.isDarkMode
        onActivated: function(value) {
            root.currentColor = value
            root.activated(value)
        }
        Binding on currentColor { value: root.currentColor; restoreMode: Binding.RestoreBinding }
    }
    Grid {
        columns: 2
        spacing: 4
        Repeater {
            model: ["R", "G", "B", "A"]
            Row {
                Text {
                    width: 24
                    height: 30
                    verticalAlignment: Text.AlignVCenter
                    text: modelData
                    color: swatches.ribbonColors.ink
                }
                RibbonSpinBox {
                    width: 100
                    height: 30
                    isDarkMode: root.isDarkMode
                    Accessible.name: modelData
                    editable: true
                    to: 255
                    value: Math.round(root.currentColor[["r", "g", "b", "a"][index]] * 255)
                    onValueModified: root.editChannel(index, value)
                }
            }
        }
    }
}
