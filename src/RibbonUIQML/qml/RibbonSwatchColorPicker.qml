import QtQuick 2.15
import QtQuick.Controls 2.15
import RibbonUI 1.3

Grid {
    id: root
    property bool isDarkMode: RibbonTheme.isDarkMode
    readonly property var ribbonColors: isDarkMode ? RibbonTheme.darkPalette : RibbonTheme.lightPalette
    property var colors: [
        "#ffffff", "#000000", "#e8e8e8", "#0e2841", "#156082", "#e97132", "#196b24", "#0f9ed5", "#a02b93", "#4ea72e",
        "#f2f2f2", "#808080", "#dadada", "#dce6f1", "#c1e5f5", "#fbe3d6", "#c1f0c8", "#caedfb", "#f2ceef", "#d9f2d0",
        "#d9d9d9", "#595959", "#c0c0c0", "#a6c9ec", "#83cceb", "#f7c7ac", "#84e291", "#94dcf8", "#e59edd", "#b4e5a2",
        "#bfbfbf", "#404040", "#9e9e9e", "#4e95d9", "#45b3e1", "#f4a983", "#47d45a", "#5dcaf5", "#d86dcc", "#8ed973",
        "#a6a6a6", "#262626", "#747474", "#215c98", "#104862", "#c04f15", "#13511b", "#0b769f", "#78206e", "#3a7d22",
        "#808080", "#0d0d0d", "#3a3a3a", "#153d64", "#0b3041", "#80350e", "#0d3612", "#084f6a", "#501649", "#275317"
    ]
    readonly property var standardColors: ["#c00000", "#ff0000", "#ffc000", "#ffff00", "#92d050", "#00b050", "#00b0f0", "#0070c0", "#002060", "#7030a0"]
    property color currentColor: "#2c59b7"
    signal activated(color value)
    columns: 10
    spacing: 0
    opacity: enabled ? 1 : 0.4

    Repeater {
        model: root.colors
        delegate: AbstractButton {
            id: tile
            readonly property bool shadeBand: RibbonTheme.modernStyle && root.colors.length === 60 && index >= 10
            readonly property color shade: modelData
            readonly property bool selectedShade: Qt.colorEqual(root.currentColor, shade)
            readonly property bool showOutline: selectedShade || visualFocus || hovered
            width: 24
            height: 22
            hoverEnabled: true
            Accessible.name: String(shade)
            onClicked: {
                root.currentColor = shade
                root.activated(shade)
            }
            background: Rectangle {
                radius: RibbonTheme.modernStyle ? RibbonTheme.metrics.fieldRadius : 2
                color: tile.down ? root.ribbonColors.pressed : tile.hovered ? root.ribbonColors.hover : "transparent"
                border.width: tile.selectedShade ? 2 : tile.showOutline ? 1 : 0
                border.color: root.ribbonColors.accent
                Rectangle {
                    anchors.fill: parent
                    anchors.leftMargin: 2
                    anchors.rightMargin: 2
                    anchors.topMargin: tile.shadeBand && !tile.showOutline ? 0 : 2
                    anchors.bottomMargin: anchors.topMargin
                    radius: RibbonTheme.modernStyle && !tile.shadeBand ? 2 : 0
                    color: tile.shade
                    border.color: root.ribbonColors.stroke
                }
            }
        }
    }
}
