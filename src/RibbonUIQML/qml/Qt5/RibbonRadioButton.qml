import QtQuick 2.15
import QtQuick.Controls 2.15
import RibbonUIQML 1.3

RadioButton {
    id: control
    opacity: enabled ? 1 : 0.55
    hoverEnabled: true

    property color labelColor: RibbonTheme.palette.ink

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset,
                            implicitContentWidth + leftPadding + rightPadding,
                            implicitIndicatorWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset,
                             implicitContentHeight + topPadding + bottomPadding,
                             implicitIndicatorHeight + topPadding + bottomPadding)
    font.family: Qt.platform.os === "osx" ? "PingFang SC" : "Microsoft YaHei UI"
    padding: 0
    spacing: 6

    indicator: Rectangle {
        implicitWidth: 16
        implicitHeight: implicitWidth
        x: !control.text ? control.leftPadding + (control.availableWidth - width) / 2
                         : control.mirrored ? control.width - width - control.rightPadding : control.leftPadding
        y: control.topPadding + Math.round((control.availableHeight - height) / 2)
        radius: width / 2
        border.width: 1
        readonly property color paper: RibbonTheme.isDarkMode ? "black" : "white"
        border.color: RibbonTheme.modernStyle ? (RibbonTheme.isDarkMode ? "#646463" : "#C8C7C7")
                                             : (RibbonTheme.isDarkMode ? "#757575" : "#8A8A8A")
        color: !control.checked ? paper : RibbonTheme.modernStyle ? RibbonTheme.palette.radioFill
                                                                   : RibbonTheme.palette.classicRadioFill

        Rectangle {
            anchors.fill: parent
            anchors.margins: -3
            radius: width / 2
            color: "transparent"
            border.color: RibbonTheme.palette.accent
            border.width: 1
            visible: control.visualFocus
        }

        Rectangle {
            x: (parent.width - width) / 2
            y: (parent.height - height) / 2
            width: RibbonTheme.modernStyle ? 7 : 8
            height: width
            radius: width / 2
            color: parent.paper
            visible: control.checked
        }

        Rectangle {
            anchors.fill: parent
            radius: width / 2
            color: RibbonTheme.isDarkMode ? "white" : "black"
            opacity: control.down ? 0.2 : control.hovered ? 0.1 : 0
        }
    }

    contentItem: Text {
        leftPadding: control.text && !control.mirrored ? control.implicitIndicatorWidth + control.spacing : 0
        rightPadding: control.text && control.mirrored ? control.implicitIndicatorWidth + control.spacing : 0
        renderType: RibbonTheme.nativeText ? Text.NativeRendering : Text.QtRendering
        verticalAlignment: Text.AlignVCenter
        text: control.text
        font: control.font
        color: control.labelColor
    }
}
