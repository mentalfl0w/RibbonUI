import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.11
import RibbonUIQML 1.3

Button {
    id: control
    opacity: enabled ? 1 : 0.55
    padding: 0
    leftPadding: 0
    rightPadding: 0
    hoverEnabled: true
    focusPolicy: Qt.TabFocus
    checkable: true

    property bool isDarkMode: RibbonTheme.isDarkMode
    readonly property var ribbonColors: isDarkMode ? RibbonTheme.darkPalette : RibbonTheme.lightPalette
    property int btnSize: 16
    property string borderColor: isDarkMode ? "white" : "black"
    property real borderWidth: 1.4
    property string iconColor: control.ribbonColors.onCheckFill
    property string iconFilledBgColor: control.ribbonColors.checkFill
    property string textColor: control.ribbonColors.ink
    property int textSize: 12
    property bool textBold: false
    property bool textOnLeft: false
    property bool showTooltip: false
    property string tipText: text

    background: Item {}
    contentItem: Item {
        implicitHeight: row.implicitHeight + 8
        implicitWidth: row.implicitWidth + 8

        Row {
            id: row
            spacing: 5
            anchors.centerIn: parent
            layoutDirection: control.textOnLeft ? Qt.RightToLeft : Qt.LeftToRight

            Rectangle {
                id: box
                anchors.verticalCenter: parent.verticalCenter
                implicitHeight: control.btnSize
                implicitWidth: control.btnSize
                radius: 0.225 * control.btnSize
                border.color: control.borderColor
                border.width: control.borderWidth
                color: "transparent"

                // Hover previews the check colour inside the original outline.
                Rectangle {
                    anchors.fill: parent
                    radius: box.radius
                    visible: control.checked || control.down || control.hovered
                    scale: control.hovered || control.down ? 0.6 : 1.05
                    color: control.down ? Qt.darker(control.iconFilledBgColor) : control.iconFilledBgColor
                    Behavior on scale { NumberAnimation { duration: 150; easing.type: Easing.OutSine } }
                }

                Rectangle {
                    anchors.fill: parent
                    anchors.margins: -3
                    color: "transparent"
                    radius: box.radius + 3
                    border.color: control.ribbonColors.accent
                    border.width: 1
                    visible: control.visualFocus
                }

                RibbonIcon {
                    anchors.centerIn: parent
                    iconSource: RibbonIcons.Checkmark
                    iconSourceFilled: RibbonIcons_Filled.Checkmark
                    iconSize: Math.max(1, box.height - 4)
                    filled: control.checked
                    visible: control.checked || control.down
                    color: control.down ? Qt.darker(control.iconColor) : control.iconColor
                }

                RibbonToolTip {
                    text: control.tipText
                    visible: control.enabled && control.hovered && control.showTooltip && text.length > 0
                }
            }

            Text {
                text: control.text
                anchors.verticalCenter: parent.verticalCenter
                font {
                    family: Qt.platform.os === "osx" ? "PingFang SC" : "Microsoft YaHei UI"
                    pixelSize: control.textSize
                    bold: control.textBold
                }
                renderType: RibbonTheme.nativeText ? Text.NativeRendering : Text.QtRendering
                color: control.textColor
                visible: text.length > 0
            }
        }
    }
}
