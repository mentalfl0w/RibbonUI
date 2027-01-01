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
    property bool showGrabberText: true
    property string grabberText: control.checked ? qsTr("Open") : qsTr("Close")
    property string textColor: control.ribbonColors.ink
    property int textSize: 12
    property string grabberCheckedColor: control.ribbonColors.switchFill
    property string grabberUncheckedColor: isDarkMode ? "#292929" : "white"
    property color contrastBaseColor: control.ribbonColors.ribbon
    // Follow the animated track. Explicit text colors still override these bindings.
    property string grabberTextCheckedColor: RibbonTheme.contrastingText(
        checked && track ? track.color : grabberCheckedColor, contrastBaseColor)
    property string grabberTextUncheckedColor: RibbonTheme.contrastingText(
        !checked && track ? track.color : grabberUncheckedColor, contrastBaseColor)
    property string grabberColor: isDarkMode ? (down ? "#F8F8F8" : "white") : (down ? "#4D4D4D" : "#616161")
    property string borderColor: isDarkMode ? "white" : "#616161"
    property real borderWidth: 1.4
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
            spacing: 4
            anchors.centerIn: parent
            layoutDirection: control.textOnLeft ? Qt.RightToLeft : Qt.LeftToRight

            Rectangle {
                id: track
                implicitHeight: 20
                implicitWidth: control.showGrabberText ? 28 + stateLabel.implicitWidth : 40
                radius: height / 2
                border.color: control.borderColor
                border.width: control.borderWidth
                color: control.checked ? control.grabberCheckedColor : control.grabberUncheckedColor
                Behavior on color { ColorAnimation { duration: 200; easing.type: Easing.OutSine } }

                Rectangle {
                    anchors.fill: parent
                    anchors.margins: -3
                    radius: height / 2
                    color: "transparent"
                    border.color: control.ribbonColors.accent
                    border.width: 1
                    visible: control.visualFocus
                }

                Text {
                    id: stateLabel
                    objectName: "switchStateLabel"
                    text: control.grabberText
                    anchors.verticalCenter: parent.verticalCenter
                    x: control.checked ? parent.width - grabber.width - 8 - implicitWidth : grabber.width + 8
                    renderType: RibbonTheme.nativeText ? Text.NativeRendering : Text.QtRendering
                    visible: control.showGrabberText
                    Behavior on x { NumberAnimation { duration: 150; easing.type: Easing.OutSine } }
                    font {
                        family: Qt.platform.os === "osx" ? "PingFang SC" : "Microsoft YaHei UI"
                        pixelSize: 9
                        bold: true
                    }
                    color: control.checked ? control.grabberTextCheckedColor : control.grabberTextUncheckedColor
                }

                Rectangle {
                    id: grabber
                    anchors.verticalCenter: parent.verticalCenter
                    height: parent.height - 8
                    width: height
                    radius: height / 2
                    color: control.grabberColor
                    scale: control.down ? 1.1 : control.hovered ? 1.2 : 1
                    x: control.checked ? parent.width - width - 4 : 4
                    Behavior on x {
                        NumberAnimation { duration: 150; easing.type: Easing.OutSine }
                    }
                    Behavior on scale {
                        NumberAnimation { duration: 150; easing.type: Easing.OutSine }
                    }

                    Rectangle {
                        anchors.fill: parent
                        anchors.margins: -1
                        anchors.topMargin: 0
                        anchors.bottomMargin: -2
                        radius: height / 2
                        color: Qt.rgba(0, 0, 0, 0.08)
                        z: -1
                        visible: control.enabled
                    }
                }

                RibbonToolTip {
                    text: control.tipText
                    visible: control.enabled && control.hovered && control.showTooltip && text.length > 0
                }
            }

            Text {
                text: control.text
                anchors.verticalCenter: parent.verticalCenter
                renderType: RibbonTheme.nativeText ? Text.NativeRendering : Text.QtRendering
                font {
                    family: Qt.platform.os === "osx" ? "PingFang SC" : "Microsoft YaHei UI"
                    pixelSize: control.textSize
                    bold: control.textBold
                }
                color: control.textColor
                visible: text.length > 0
            }
        }
    }
}
