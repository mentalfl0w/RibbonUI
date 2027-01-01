import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.11
import QtQuick.Window 2.15
import RibbonUIQML 1.3

Menu {
    id:control
    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset,
                            contentWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset,
                             contentHeight + topPadding + bottomPadding)
    overlap: 1
    padding: 5
    property bool isDarkMode: RibbonTheme.isDarkMode
    readonly property var ribbonColors: isDarkMode ? RibbonTheme.darkPalette : RibbonTheme.lightPalette
    property string bgColor: control.ribbonColors.menuPanel
    enter: Transition {
        NumberAnimation {
            property: "opacity"
            from:0
            to: 1
            duration: 70
            easing.type: Easing.OutSine
        }
    }
    exit:Transition {
        NumberAnimation {
            property: "opacity"
            from: 1
            to:0
            duration: 70
            easing.type: Easing.OutSine
        }
    }
    delegate: RibbonMenuItem{}
    contentItem: ListView {
        readonly property bool isDarkMode: control.isDarkMode
        implicitHeight: contentHeight
        model: control.contentModel
        interactive: Window.window
                     ? contentHeight + control.topPadding + control.bottomPadding > Window.window.height
                     : false
        clip: true
        currentIndex: control.currentIndex
        ScrollBar.vertical: RibbonScrollBar {}
    }

    background: Rectangle {
        implicitWidth: 250
        implicitHeight: 20
        layer.enabled: control.visible && GraphicsInfo.api !== GraphicsInfo.Software
        layer.effect: RibbonShadow { shadowColor: "black" }
        border.color: control.ribbonColors.classicBorder
        border.width: 1
        color: bgColor
        radius: RibbonTheme.metrics.menuRadius
    }
}
