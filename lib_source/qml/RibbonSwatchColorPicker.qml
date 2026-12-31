import QtQuick 2.15
import QtQuick.Controls 2.15
import RibbonUI 1.1

Grid {
    id: root
    property bool isDarkMode: RibbonTheme.isDarkMode
    readonly property var ribbonColors: isDarkMode ? RibbonTheme.darkPalette : RibbonTheme.lightPalette
    property var colors: ["#000000", "#ffffff", "#2c59b7", "#00a1ae", "#24844a", "#ffbc00", "#ed732e", "#c4314b",
                          "#595959", "#d1d1d0", "#8aaaeb", "#80dbe3", "#92cf99", "#ffe699", "#ffc89e", "#eda2b2"]
    property color currentColor: "#2c59b7"
    signal activated(color value)
    columns: 8
    spacing: 4
    opacity: enabled ? 1 : 0.4

    Repeater {
        model: root.colors
        delegate: AbstractButton {
            id: tile
            readonly property color shade: modelData
            width: 28
            height: 28
            hoverEnabled: true
            Accessible.name: String(shade)
            onClicked: {
                root.currentColor = shade
                root.activated(shade)
            }
            background: Rectangle {
                radius: RibbonTheme.metrics.fieldRadius
                color: tile.down ? root.ribbonColors.pressed : tile.hovered ? root.ribbonColors.hover : "transparent"
                border.width: Qt.colorEqual(root.currentColor, tile.shade) ? 2 : tile.visualFocus ? 1 : 0
                border.color: root.ribbonColors.accent
                Rectangle {
                    anchors.fill: parent
                    anchors.margins: 4
                    radius: 2
                    color: tile.shade
                    border.color: root.ribbonColors.stroke
                }
            }
        }
    }
}
