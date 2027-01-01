import QtQuick 2.15
import QtQuick.Layouts 1.11
import QtQuick.Window 2.15
import RibbonUIQML 1.3

Item {
    id: root
    height: 25
    clip: true

    property alias leftContent: left.data
    property alias rightContent: right.data
    default property alias content: left.data
    property bool modernStyle: RibbonTheme.modernStyle
    property bool isDarkMode: RibbonTheme.isDarkMode
    readonly property var ribbonColors: isDarkMode ? RibbonTheme.darkPalette : RibbonTheme.lightPalette
    property color bgColor: modernStyle ? isDarkMode ? "#141414" : "#F5F5F5"
                                       : isDarkMode ? "#3D3D3D" : "#D9D9D9"
    property color borderColor: modernStyle ? isDarkMode ? "#3B3A39" : "white"
                                           : isDarkMode ? "#282828" : "#A1A2A2"
    property bool showVersion: true
    property real bgOpacity: blurEnabled ? 0.8 : 1
    // Embedded Quick views may have a plain QQuickWindow as host.
    readonly property var _hostWindow: Window.window
    readonly property Item _viewItems: _hostWindow && "viewItems" in _hostWindow
                                       ? _hostWindow.viewItems || null : null
    property bool blurEnabled: _viewItems !== null

    anchors{
        left: parent.left
        right: parent.right
        bottom: parent.bottom
    }

    RibbonBlur{
        id: blur
        enableEffect: root.blurEnabled && !!target
                          && targetRect.x < target.width && targetRect.x + targetRect.width > 0
                          && targetRect.y < target.height && targetRect.y + targetRect.height > 0
        clipToRadius: effectActive
        anchors.fill: parent
        maskColor: root.bgColor
        maskOpacity: bgOpacity
        useSolidBg: true
        clip: true
        target: root.blurEnabled ? root._viewItems : null
        targetRect: mappedTargetRect()
        bottomLeftRadius: root.modernStyle && root._hostWindow && root._hostWindow.visibility === Window.Windowed
                          ? Math.max(0, ("borderRadius" in root._hostWindow
                            ? root._hostWindow.borderRadius - root._hostWindow.borderWidth
                            : Qt.platform.os === "windows" ? (RibbonUI.isWin11 ? 7 : 0) : 10)) : 0
        bottomRightRadius: bottomLeftRadius
        Behavior on maskColor {
            ColorAnimation {
                duration: 60
                easing.type: Easing.OutSine
            }
        }
    }

    Rectangle{
        visible: !modernStyle
        color: root.bgColor
        anchors.fill: parent
        opacity: bgOpacity
        gradient: Gradient {
            GradientStop { position: 0.0; color: root.isDarkMode ? "#474949" : "#E4E3E4" }
            GradientStop { position: 0.5; color: root.isDarkMode ? "#434444" : "#DFDEDE" }
            GradientStop { position: 1.0; color: root.bgColor }
        }
    }

    RibbonRectangle{
        visible: modernStyle
        color: root.bgColor
        opacity: bgOpacity
        anchors.fill: parent
        bottomLeftRadius: blur.bottomLeftRadius
        bottomRightRadius: bottomLeftRadius
    }

    Rectangle{
        anchors{
            top: parent.top
            left: parent.left
            right: parent.right
        }
        color: root.borderColor
        height: 1
    }

    RowLayout{
        id: left
        Layout.maximumWidth: parent.width - right.width
        height: parent.height
        spacing: 1
        anchors{
            left: parent.left
            leftMargin: 20
            verticalCenter: parent.verticalCenter
        }
    }

    RowLayout{
        id: right
        Layout.maximumWidth: parent.width - left.width
        height: parent.height
        spacing: 1
        anchors{
            right: parent.right
            rightMargin: 20
            verticalCenter: parent.verticalCenter
        }
        layoutDirection: Qt.RightToLeft
        RibbonButton{
            visible: showVersion
            showBg:false
            text: `Designed with RibbonUI V${RibbonUI.version}`
            adaptHeight: true
            showTooltip: false
            onClicked: Qt.openUrlExternally("https://github.com/mentalfl0w/RibbonUI")
        }
    }

    Component.onCompleted: {
        if (_hostWindow && "bottomBar" in _hostWindow)
            _hostWindow.bottomBar = root
    }
}
