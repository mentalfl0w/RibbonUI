import QtQuick 2.15
import QtQuick.Controls 2.15
import RibbonUI 1.3

Rectangle {
    id: root
    property bool isDarkMode: RibbonTheme.isDarkMode
    property color currentColor: "#2c59b7"
    property alias colors: swatches.colors
    property bool expanded: false
    readonly property var ribbonColors: swatches.ribbonColors
    signal activated(color value)

    implicitWidth: 266
    implicitHeight: panel.implicitHeight + 22
    radius: RibbonTheme.modernStyle ? RibbonTheme.metrics.panelRadius : RibbonTheme.metrics.menuRadius
    color: ribbonColors.panel
    border.color: RibbonTheme.modernStyle ? ribbonColors.stroke : ribbonColors.classicBorder

    function choose(value) {
        currentColor = value
        activated(currentColor)
    }
    function editChannel(channel, value) {
        var c = [currentColor.r, currentColor.g, currentColor.b, currentColor.a]
        c[channel] = value / 255
        choose(Qt.rgba(c[0], c[1], c[2], c[3]))
    }

    Column {
        id: panel
        x: 13
        y: 11
        spacing: 6
        Text {
            text: qsTr("Theme Colors")
            font.pixelSize: 13
            font.weight: Font.DemiBold
            color: root.ribbonColors.ink
            height: 20
            verticalAlignment: Text.AlignVCenter
        }
        RibbonSwatchColorPicker {
            id: swatches
            objectName: "themeSwatches"
            isDarkMode: root.isDarkMode
            onActivated: function(value) { root.choose(value) }
            Binding on currentColor { value: root.currentColor }
        }
        Text {
            text: qsTr("Standard Colors")
            font.pixelSize: 13
            font.weight: Font.DemiBold
            color: root.ribbonColors.ink
            height: 20
            verticalAlignment: Text.AlignVCenter
        }
        RibbonSwatchColorPicker {
            colors: swatches.standardColors
            isDarkMode: root.isDarkMode
            onActivated: function(value) { root.choose(value) }
            Binding on currentColor { value: root.currentColor }
        }
        Rectangle { width: 240; height: 1; color: root.ribbonColors.line }
        AbstractButton {
            id: more
            objectName: "moreColors"
            width: 240
            height: 30
            hoverEnabled: true
            text: qsTr("More Colors…")
            checkable: true
            checked: root.expanded
            onClicked: root.expanded = !root.expanded
            background: Rectangle {
                radius: 4
                color: more.down ? root.ribbonColors.pressed : more.hovered ? root.ribbonColors.hover : "transparent"
                border.width: more.visualFocus ? 1 : 0
                border.color: root.ribbonColors.accent
            }
            contentItem: Item {
                Rectangle {
                    id: colorPreview
                    anchors.left: parent.left
                    anchors.verticalCenter: parent.verticalCenter
                    width: 20
                    height: 18
                    radius: 2
                    border.color: root.ribbonColors.stroke
                    color: root.currentColor
                }
                Text {
                    anchors.left: colorPreview.right
                    anchors.leftMargin: 8
                    anchors.right: disclosure.left
                    anchors.rightMargin: 8
                    anchors.verticalCenter: parent.verticalCenter
                    elide: Text.ElideRight
                    text: more.text
                    font.pixelSize: 13
                    color: root.ribbonColors.ink
                }
                RibbonIcon {
                    id: disclosure
                    width: 12
                    height: 12
                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                    iconSource: root.expanded ? RibbonIcons.ChevronUp : RibbonIcons.ChevronDown
                    iconSize: 12
                    color: root.ribbonColors.muted
                }
            }
        }
        Grid {
            visible: root.expanded
            columns: 2
            spacing: 4
            Repeater {
                model: ["R", "G", "B", "A"]
                Row {
                    Text {
                        width: 18
                        height: 30
                        verticalAlignment: Text.AlignVCenter
                        text: modelData
                        color: root.ribbonColors.ink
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
}
