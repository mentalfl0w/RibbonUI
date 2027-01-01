import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.11
import RibbonUIQML 1.3

MenuItem {
    id: control
    property bool isDarkMode: menu && "isDarkMode" in menu ? menu.isDarkMode : RibbonTheme.isDarkMode
    readonly property var ribbonColors: isDarkMode ? RibbonTheme.darkPalette : RibbonTheme.lightPalette
    property var iconSource
    property var iconSourceFilled
    property bool showTooltip: label.truncated
    property alias imageIcon: pic_icon
    property alias ribbonIcon: rib_icon
    // Keyboard navigation can move the highlight while the pointer stays over another item.
    readonly property bool showHighlight: enabled && (highlighted || down || visualFocus
                                                       || (hovered && (!menu || menu.currentIndex < 0)))
    property string bgColor: "transparent"
    property string hoverColor: control.ribbonColors.menuHighlight
    property string pressedColor: Qt.darker(hoverColor, 1.15)
    property string textColor: showHighlight ? "white" : control.ribbonColors.ink
    opacity: enabled ? 1 : 0.3
    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset,
                            implicitContentWidth + leftPadding + rightPadding)
    implicitHeight: visible ? Math.max(implicitBackgroundHeight + topInset + bottomInset,
                             implicitContentHeight + topPadding + bottomPadding,
                             implicitIndicatorHeight + topPadding + bottomPadding) : 0
    padding: 0
    leftPadding: mirrored ? 6 : 12
    rightPadding: mirrored ? 12 : 6
    topInset: 1
    bottomInset: 1
    focusPolicy: Qt.TabFocus
    hoverEnabled: true
    spacing: 5

    indicator: RibbonIcon {
        x: control.text ? (control.mirrored ? control.width - width - control.rightPadding : control.leftPadding) : control.leftPadding + (control.availableWidth - width) / 2
        y: control.topPadding + (control.availableHeight - height) / 2
        visible: control.checkable || control.checked
        filled: control.showHighlight
        iconSource: control.checked ? RibbonIcons.CheckmarkCircle : RibbonIcons.Circle
        iconSourceFilled: control.checked ? RibbonIcons_Filled.CheckmarkCircle : RibbonIcons_Filled.Circle
        color: textColor
        iconSize: label.contentHeight
    }

    arrow: RibbonIcon {
        x: control.mirrored ? control.leftPadding : control.width - width - control.rightPadding
        y: control.topPadding + (control.availableHeight - height) / 2
        color: textColor
        visible: !!control.subMenu
        iconSource: RibbonIcons.ChevronCircleRight
        iconSourceFilled: RibbonIcons_Filled.ChevronCircleRight
        iconSize: label.contentHeight
    }

    contentItem: Item{
        RowLayout{
            id: tipHost
            readonly property bool tipRequested: control.hovered && control.enabled && control.showTooltip && control.text.length > 0
            property RibbonToolTip tipInstance: null
            onTipRequestedChanged: {
                if (tipRequested && !tipInstance)
                    tipInstance = tipComponent.createObject(tipHost)
            }
            readonly property real arrowPadding: control.subMenu && control.arrow ? control.arrow.width + control.spacing : 0
            readonly property real indicatorPadding: control.indicator && control.indicator.visible ? control.indicator.width + control.spacing : 0
            anchors.leftMargin: !control.mirrored ? indicatorPadding : arrowPadding
            anchors.rightMargin: control.mirrored ? indicatorPadding : arrowPadding
            anchors.fill: parent
            spacing: control.spacing
            layoutDirection: control.mirrored ? Qt.RightToLeft : Qt.LeftToRight

            RibbonIcon{
                id :rib_icon
                iconSource: typeof(control.iconSource) === "number" ? control.iconSource : 0
                iconSourceFilled: typeof(control.iconSourceFilled) === "number" ? control.iconSourceFilled : 0
                iconSize: label.visible ? label.contentHeight : 16
                visible: typeof(control.iconSource) === "number" && control.iconSource
                Layout.alignment: Qt.AlignVCenter
                filled: control.down || control.checked
                color: textColor
            }
            Image {
                id: pic_icon
                source: typeof(control.iconSource) === "string" ? control.iconSource : ""
                visible: typeof(control.iconSource) === "string"
                fillMode:Image.PreserveAspectFit
                mipmap: true
                autoTransform: true
                height: label.visible ? label.contentHeight : 16
                width: height
                Layout.alignment: Qt.AlignVCenter
            }
            Text {
                id: label
                text: control.text
                Layout.alignment: Qt.AlignVCenter
                verticalAlignment: Text.AlignVCenter
                font.pixelSize: 13
                elide: Text.ElideRight
                font.family: Qt.platform.os === "osx" ? "PingFang SC" : "Microsoft YaHei UI"
                color: textColor
                renderType: RibbonTheme.nativeText ? Text.NativeRendering : Text.QtRendering
                visible: text
                Layout.minimumWidth: 0
                Layout.fillWidth: true
            }
            Component {
                id: tipComponent
                RibbonToolTip {
                    text: control.text
                    // Start the original delay only after the popup has a parent.
                    visible: !!tipHost.tipInstance && tipHost.tipRequested
                }
            }
        }
    }

    background: Rectangle {
        implicitWidth: 230
        implicitHeight: label.contentHeight + 12
        radius: RibbonTheme.metrics.fieldRadius
        color: !control.showHighlight ? control.bgColor : control.down ? control.pressedColor : control.hoverColor
        border.width: control.visualFocus ? 1 : 0
        border.color: control.pressedColor
    }
}
