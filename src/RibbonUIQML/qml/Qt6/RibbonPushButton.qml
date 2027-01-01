import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import RibbonUIQML 1.3

Item {
    id: root
    property bool isDarkMode: RibbonTheme.isDarkMode
    readonly property var ribbonColors: isDarkMode ? RibbonTheme.darkPalette : RibbonTheme.lightPalette
    property bool showTooltip: true
    property var iconSource
    property var iconSourceFilled
    property string hoverColor: root.ribbonColors.splitHover
    property string pressedColor: root.ribbonColors.splitPressed
    property string buddyHoverColor: root.ribbonColors.buddyHover
    property string textColor: root.ribbonColors.ink
    property string tipText: text
    property string text
    default property alias content: m.contentData
    property int iconSize: Math.floor(height * 0.7)
    signal clicked()
    opacity: enabled ? 1 : 0.3
    activeFocusOnTab: true
    Accessible.role: Accessible.Button
    Accessible.name: text || tipText
    Accessible.onPressAction: if (root.enabled) root.clicked()

    Keys.onPressed: function(event) {
        if (event.modifiers !== Qt.NoModifier && event.modifiers !== Qt.KeypadModifier
                && !(event.key === Qt.Key_Down && event.modifiers === Qt.AltModifier))
            return
        if (m.count && (event.key === Qt.Key_Down || event.key === Qt.Key_F4)) {
            if (!event.isAutoRepeat) {
                m.popup(root, 0, root.height)
                for (let i = 0; i < m.count; ++i) {
                    const item = m.itemAt(i)
                    if (item && item.enabled && item.visible && item.focusPolicy !== Qt.NoFocus) {
                        m.currentIndex = i
                        break
                    }
                }
            }
            event.accepted = true
        } else if (event.key === Qt.Key_Space || event.key === Qt.Key_Return || event.key === Qt.Key_Enter) {
            if (!event.isAutoRepeat)
                btn.pressedKey = event.key
            event.accepted = true
        }
    }
    Keys.onReleased: function(event) {
        if (event.key === btn.pressedKey && !event.isAutoRepeat) {
            btn.pressedKey = 0
            event.accepted = true
            root.clicked()
        }
    }
    onActiveFocusChanged: if (!activeFocus) btn.pressedKey = 0

    implicitHeight: 50
    implicitWidth: (label.contentWidth > 40 ? label.contentWidth - (m.count ? 5 : -5) : 40) + 12
    RowLayout{
        id: btn
        readonly property bool tipRequested: (left_hh.hovered || right_hh.hovered) && root.enabled && root.showTooltip
                                         && !mainDown && !menuDown && root.tipText.length > 0
        property RibbonToolTip tipInstance: null
        onTipRequestedChanged: {
            if (tipRequested && !tipInstance)
                tipInstance = tipComponent.createObject(root)
        }
        property int pressedKey: 0
        readonly property bool mainDown: root.enabled && (left_th.pressed || pressedKey !== 0)
        readonly property bool menuDown: root.enabled && (right_th.pressed || m.visible)
        anchors{
            top: parent.top
            left: parent.left
            right: parent.right
        }
        spacing: 0
        RibbonRectangle{
            id: left
            clipToRadius: pic_icon.visible
            topLeftRadius: RibbonTheme.metrics.splitRadius
            bottomLeftRadius: topLeftRadius
            topRightRadius: m.count ? 0 : topLeftRadius
            bottomRightRadius: topRightRadius
            Layout.fillWidth: true
            implicitHeight: root.height - label.contentHeight
            color: {
                if (!root.enabled)
                    return "transparent"
                if (btn.menuDown)
                    return root.buddyHoverColor
                if (btn.mainDown)
                    return root.pressedColor
                if (left_hh.hovered)
                    return root.hoverColor
                return right_hh.hovered ? root.buddyHoverColor : "transparent"
            }
            RibbonIcon{
                id :rib_icon
                anchors.centerIn: parent
                iconSource: typeof(root.iconSource) === "number" ? root.iconSource : 0
                iconSourceFilled: typeof(root.iconSourceFilled) === "number" ? root.iconSourceFilled : 0
                iconSize: root.iconSize
                visible: typeof(root.iconSource) === "number"
                Layout.alignment: Qt.AlignVCenter
                filled: btn.mainDown
                color: root.textColor
            }
            Image {
                id: pic_icon
                anchors.centerIn: parent
                source: typeof(root.iconSource) === "string" ? root.iconSource : ""
                visible: typeof(root.iconSource) === "string"
                fillMode:Image.PreserveAspectFit
                mipmap: true
                autoTransform: true
                height: left.height
                width: height
                Layout.alignment: Qt.AlignVCenter
            }
            HoverHandler{
                id: left_hh
            }
            TapHandler{
                id: left_th
                onTapped: root.clicked()
            }
        }
        RibbonRectangle{
            id: right
            clipToRadius: false
            topRightRadius: RibbonTheme.metrics.splitRadius
            bottomRightRadius: topRightRadius
            implicitWidth: 12
            implicitHeight: left.height
            visible: m.count
            color: {
                if (!root.enabled)
                    return "transparent"
                if (btn.menuDown)
                    return root.pressedColor
                if (btn.mainDown)
                    return root.buddyHoverColor
                if (right_hh.hovered)
                    return root.hoverColor
                return left_hh.hovered ? root.buddyHoverColor : "transparent"
            }
            RibbonIcon{
                anchors.centerIn: parent
                iconSource: RibbonIcons.ChevronDown
                iconSourceFilled: RibbonIcons_Filled.ChevronDown
                iconSize: 15
                Layout.alignment: Qt.AlignVCenter
                filled: btn.menuDown
                color: root.textColor
            }
            HoverHandler{
                id: right_hh
            }
            TapHandler{
                id: right_th
                onTapped: m.popup(root, 0, root.height)
            }
        }
    }

    Rectangle {
        anchors.fill: btn
        visible: root.activeFocus && !m.visible
        color: "transparent"
        border.width: 2
        border.color: root.ribbonColors.accent
        radius: RibbonTheme.metrics.splitRadius
    }

    Text {
        id: label
        text: root.text
        anchors{
            top: btn.bottom
            horizontalCenter: btn.horizontalCenter
        }
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        font.pixelSize: 12
        font.family: Qt.platform.os === "osx" ? "PingFang SC" : "Microsoft YaHei UI"
        renderType: RibbonTheme.nativeText ? Text.NativeRendering : Text.QtRendering
        color: root.textColor
    }

    Component {
        id: tipComponent
        RibbonToolTip {
            text: root.tipText
            // Start the original delay only after the popup has a parent.
            visible: !!btn.tipInstance && btn.tipRequested
        }
    }

    RibbonMenu{
        id: m
        // Qt 6.12 can hide orphaned separators when actions are filtered.
        Component.onCompleted: {
            if ("separatorsCollapsible" in m)
                m.separatorsCollapsible = true
        }
        isDarkMode: root.isDarkMode
        width: Math.max(100, root.width)
    }
}
