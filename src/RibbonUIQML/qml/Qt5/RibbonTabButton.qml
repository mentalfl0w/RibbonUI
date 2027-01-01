import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.11
import RibbonUIQML 1.3

TabButton {
    id: control
    signal need_fold(bool needed, int index)
    property bool folded: false
    property int index
    property bool isDarkMode: RibbonTheme.isDarkMode
    readonly property var ribbonColors: isDarkMode ? RibbonTheme.darkPalette : RibbonTheme.lightPalette
    property string underlineUncheckedColor: isDarkMode ? "#666666" : RibbonTheme.modernStyle ? "#A2A2A2" : "#D1D1D1"
    property string underlineCheckedColor: control.ribbonColors.accent
    property string fontColor: !enabled ? ribbonColors.disabled
                                       : highlight ? ribbonColors.tabHighlight : ribbonColors.ink
    property bool highlight: false

    background: Rectangle {
        color: "transparent"
        border.color: control.ribbonColors.accent
        border.width: control.visualFocus ? 1 : 0
        radius: RibbonTheme.metrics.fieldRadius
    }
    contentItem: Item{
        implicitHeight:btn_text.contentHeight + 8
        implicitWidth: btn_text.contentWidth

        Text {
            id :btn_text
            text: qsTranslate("RibbonTabBar",control.text)
            font{
                family: Qt.platform.os === "osx" ? "PingFang SC" : "Microsoft YaHei UI"
                pixelSize: 13
                bold: checked
            }
            renderType: RibbonTheme.nativeText ? Text.NativeRendering : Text.QtRendering
            color: fontColor
            height: contentHeight
            anchors{
                centerIn: parent
            }
            Behavior on color {
                ColorAnimation {
                    duration: 60
                    easing.type: Easing.OutSine
                }
            }
        }

        Rectangle{
            id: btn_underline
            height: 2
            width: Math.min(control.width, btn_text.contentWidth
                            + (control.hovered && control.checked && !control.folded ? 15 : 0))
            color: {

                if (!control.enabled)
                    return "transparent"
                if (control.hovered && (!control.checked || folded))
                    return underlineUncheckedColor
                if (control.checked && !folded)
                    return underlineCheckedColor
                return "transparent"
            }
            radius: height / 2
            anchors
            {
                horizontalCenter: parent.horizontalCenter
                bottom: parent.bottom
                bottomMargin: 1
            }
            Behavior on width {
                NumberAnimation{
                    duration: 150
                    easing.type: Easing.OutSine
                }
            }
        }
    }
    width: implicitWidth + 15
    height: implicitHeight + 6
    Timer{
        id: timer
        property bool first_run: true
        interval: 200
        triggeredOnStart: false
        onTriggered: need_fold(checked&&!folded, index)
    }

    onClicked: {
        timer.running = false
        need_fold(checked&&!folded, index)
    }

    onCheckedChanged: {
        if (checked&&!(timer.first_run&&index===0))
        {
            timer.start()
        }
        else
            timer.first_run = false
    }

    function setFolded(value)
    {
        folded = value
    }
}
