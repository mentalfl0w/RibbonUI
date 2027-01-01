import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.11
import RibbonUI 1.3

Button {
    id: root
    property bool isDarkMode: RibbonTheme.isDarkMode
    readonly property var ribbonColors: isDarkMode ? RibbonTheme.darkPalette : RibbonTheme.lightPalette
    property bool showBg: true
    property bool showHoveredBg: true
    property bool adaptHeight: false
    property bool showTooltip: true
    property var iconSource
    property var iconSourceFilled
    property alias imageIcon: pic_icon
    property alias ribbonIcon: rib_icon
    property string bgColor: root.ribbonColors.buttonFace
    property string hoverColor: showBg ? root.ribbonColors.hover : root.ribbonColors.flatHover
    readonly property string _themePressed: showBg ? root.ribbonColors.pressed : root.ribbonColors.flatPressed
    property string pressedColor: _themePressed
    // A local pressed color also styled the checked state in 1.1.1.
    property string checkedColor: pressedColor !== _themePressed ? pressedColor
                                  : (showBg ? root.ribbonColors.checked : root.ribbonColors.flatChecked)
    property string textColor: root.ribbonColors.ink
    property bool textColorReverse: true
    property string tipText: text
    opacity: enabled ? 1 : 0.3
    readonly property color foreground: !showBg && textColorReverse && (hovered || down || checked)
                                        ? Qt.lighter(textColor) : textColor
    padding: 0
    leftPadding: 0
    rightPadding: 0
    focusPolicy: Qt.TabFocus
    hoverEnabled: true
    background: Rectangle{
        implicitWidth: contentItem.implicitWidth
        implicitHeight: contentItem.implicitHeight
        visible: showBg
        border.color: root.ribbonColors.buttonStroke
        border.width: 1
        radius: RibbonTheme.metrics.controlRadius
        color: bgColor
    }
    contentItem: Item{
        id: tipHost
        readonly property bool tipRequested: root.hovered && root.enabled && !root.down && root.showTooltip && root.tipText.length > 0
        property RibbonToolTip tipInstance: null
        onTipRequestedChanged: {
            if (tipRequested && !tipInstance)
                tipInstance = tipComponent.createObject(tipHost)
        }
        clip: true
        implicitWidth: layout.width + 13
        implicitHeight: adaptHeight && root.parent ? Math.max(root.parent.height, layout.height) : layout.height + 10
        Rectangle{
            anchors.fill: parent
            radius: background ? background.radius : RibbonTheme.metrics.controlRadius
            color: {
                if (!showHoveredBg)
                    return "transparent"
                if (!root.enabled)
                    return root.checked ? root.checkedColor : "transparent"
                if (root.down)
                    return root.pressedColor
                if (root.hovered)
                    return root.hoverColor
                return root.checked ? root.checkedColor : "transparent"
            }
            border.color: root.visualFocus && !root.textColorReverse ? root.foreground : root.ribbonColors.accent
            border.width: root.visualFocus ? 2 : root.checked && root.hovered && !root.down ? 1 : 0
            visible: showHoveredBg || root.visualFocus
            Behavior on color {
                ColorAnimation {
                    duration: 60
                    easing.type: Easing.OutSine
                }
            }
        }
        RowLayout{
            id: layout
            anchors.centerIn: parent
            height: Math.max(rib_icon.visible ? rib_icon.contentHeight : 0, pic_icon.visible ? pic_icon.height : 0, label.contentHeight)

            width: {
                let w = 0
                w += rib_icon.visible ? rib_icon.contentWidth : 0
                w += pic_icon.visible ? pic_icon.width : 0
                w += label.text ? label.contentWidth : 0
                w += (rib_icon.visible || pic_icon.visible) && label.text ? spacing : 0
                return w
            }

            RibbonIcon{
                id :rib_icon
                iconSource: typeof(root.iconSource) === "number" ? root.iconSource : 0
                iconSourceFilled: typeof(root.iconSourceFilled) === "number" ? root.iconSourceFilled : 0
                iconSize: label.visible ? label.contentHeight : 16
                visible: typeof(root.iconSource) === "number"
                Layout.alignment: Qt.AlignVCenter
                filled: root.down || root.checked
                color: root.foreground
                Behavior on color {
                    ColorAnimation {
                        duration: 60
                        easing.type: Easing.OutSine
                    }
                }
            }
            Image {
                id: pic_icon
                source: typeof(root.iconSource) === "string" ? root.iconSource : ""
                visible: typeof(root.iconSource) === "string"
                fillMode:Image.PreserveAspectFit
                mipmap: true
                autoTransform: true
                height: label.visible ? label.contentHeight : 16
                width: height
                Layout.alignment: Qt.AlignVCenter
            }
            Text {
                id: label
                text: root.text
                Layout.alignment: Qt.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                font.pixelSize: 12
                font.family: Qt.platform.os === "osx" ? "PingFang SC" : "Microsoft YaHei UI"
                renderType: RibbonTheme.nativeText ? Text.NativeRendering : Text.QtRendering
                visible: text
                color: root.foreground
            }
        }
        Component {
            id: tipComponent
            RibbonToolTip {
                text: root.tipText
                // Start the original delay only after the popup has a parent.
                visible: !!tipHost.tipInstance && tipHost.tipRequested
            }
        }
    }
}
