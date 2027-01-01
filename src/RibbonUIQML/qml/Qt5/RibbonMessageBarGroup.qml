import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Layouts 1.11
import QtQuick.Controls 2.15
import RibbonUIQML 1.3

RibbonBlur {
    id: control
    parent: Overlay.overlay
    readonly property var _hostWindow: Window.window
    readonly property var _tabBar: _hostWindow && "tabBar" in _hostWindow ? _hostWindow.tabBar : null
    implicitWidth: parent ? parent.width : 0
    implicitHeight: {
        if (folded)
            return barHeight
        if (_hostWindow && "viewItems" in _hostWindow && _hostWindow.viewItems)
            return _hostWindow.viewItems.height
        return parent ? Math.max(0, parent.height - y) : 0
    }
    property color messageSurface: RibbonTheme.isDarkMode ? "black" : "white"
    maskColor: folded ? "transparent" : control.messageSurface
    maskOpacity: 0
    bottomLeftRadius: folded ? 0 : RibbonTheme.metrics.controlRadius
    bottomRightRadius: bottomLeftRadius
    leftPadding: _tabBar && folded ? _tabBar.modernMargin : 0
    rightPadding: leftPadding
    enableEffect: !folded
    readonly property alias folded: folded_btn.checked
    property int animationTime: 400
    readonly property real currentMessageHeight: message_list.currentItem ? message_list.currentItem.height : 0
    readonly property real barHeight: folded ? currentMessageHeight + handler.height : 0
    property alias messageModel: messageModel
    property real topMargin: RibbonTheme.modernStyle && !folded ? 10 : 0

    Behavior on implicitHeight {
        NumberAnimation {
            duration: control.animationTime
            easing.type: Easing.OutSine
        }
    }

    ListModel{
        id: messageModel
        onCountChanged: {
            // A zero-height list may wait for selection before creating rows.
            // Coalesce bursts and read the latest count after the model update.
            Qt.callLater(message_list.selectLatest)
            if (!count) {
                auto_scroll_btn_timer.stop()
                folded_btn.checked = true
            }
        }
    }

    Timer{
        id: auto_scroll_btn_timer
        interval: control.animationTime * 2
        repeat: false
        onTriggered: {
            if (message_list.currentIndex >= 0 && message_list.currentIndex < messageModel.count)
                message_list.positionViewAtIndex(message_list.currentIndex, ListView.Center)
        }
    }

    RibbonRectangle{
        id: message_list_rect
        anchors{
            top: parent.top
            left: parent.left
            right: parent.right
        }
        color: folded ? control.messageSurface : "transparent"
        height: control.implicitHeight - (folded ? handler.height : 0)
        topLeftRadius: RibbonTheme.modernStyle && control._tabBar && control._tabBar.folded ? RibbonTheme.metrics.panelRadius : 0
        topRightRadius: topLeftRadius
        bottomLeftRadius: RibbonTheme.modernStyle && folded ? RibbonTheme.metrics.panelRadius : 0
        bottomRightRadius: bottomLeftRadius
        ListView{
            id: message_list
            // A folded list only shows the selected row. Queuing extra
            // delegates here races a clear during startup on Qt 5.
            cacheBuffer: control.folded ? 0 : Math.abs(height * 2)
            interactive: !folded
            clip: true
            anchors.fill: parent
            model: messageModel
            // Select after the view has processed the model change. During
            // incubation the model can already have rows while the view has none.
            onCountChanged: currentIndex = count - 1
            onWidthChanged: if (width > 0 && count && !currentItem) Qt.callLater(selectLatest)
            function selectLatest() {
                // Qt 5 can keep an index without a delegate if selected at zero width.
                if (width <= 0)
                    return
                if (messageModel.count && !currentItem) {
                    currentIndex = -1
                    forceLayout()
                }
                if (message_list.count === messageModel.count)
                    message_list.currentIndex = message_list.count - 1
            }
            delegate: Item{
                id: item
                implicitHeight: bar.contentHeight + (control.folded ? 0 : 10)
                implicitWidth: message_list.width
                RibbonMessageBar{
                    id: bar
                    anchors.centerIn: parent
                    property bool isCurrentItem: item === message_list.currentItem

                    text: model.text
                    externalURL: model.externalURL ? model.externalURL : ""
                    dismissAction: ()=>messageModel.remove(index)
                    Component.onCompleted: {
                        if(model.disableMultiline)
                            isMultiline = !model.disableMultiline
                        if(model.type)
                            type = model.type
                        if(model.rounded)
                            rounded = model.rounded
                        if(model.externalURLLabel)
                            externalURLLabel = model.externalURLLabel
                        if(model.dismissLabel)
                            dismissLabel = model.dismissLabel
                        if(model.overflowLabel)
                            overflowLabel = model.overflowLabel
                        if(model.actionALabel){
                            actionALabel = model.actionALabel
                            showActionA = true
                            if(model.actionA){
                                actionA = model.actionA
                            }else{
                                actionA = ()=>console.log(index+qsTr(`'s ${model.actionALabel} Clicked`))
                            }
                        }
                        if(model.actionBLabel){
                            actionBLabel = model.actionBLabel
                            showActionB = true
                            if(model.actionB){
                                actionB = model.actionB
                            }else{
                                actionB = ()=>console.log(index+qsTr(`'s ${model.actionBLabel} Clicked`))
                            }
                        }
                    }
                }
            }

            verticalLayoutDirection: ListView.BottomToTop

            add: Transition {
                NumberAnimation {
                    properties: "y"
                    from: -message_list.height
                    duration: control.animationTime
                }
            }
            remove: Transition {
                NumberAnimation {
                    property: "opacity"
                    from: 1
                    to: 0
                    duration: control.animationTime
                }
            }
            ScrollBar.vertical: RibbonScrollBar {
                anchors.right: message_list.right
                anchors.rightMargin: 2
                interactive: !folded
            }
            onCurrentItemChanged: {
                if (currentItem && count)
                    auto_scroll_btn_timer.restart()
                else
                    auto_scroll_btn_timer.stop()
            }
            Behavior on height {
                NumberAnimation {
                    duration: control.animationTime
                    easing.type: Easing.OutSine
                }
            }
        }
    }
    HoverHandler{
        id: hover
    }

    RibbonRectangle{
        id: handler
        x: message_list.x + (message_list.width - width) / 2
        y: message_list.y + message_list.height * (folded ? 1 : 0)
        implicitHeight: folded ? 10 : 20
        implicitWidth: folded ? 100 : control.width
        visible: hover.hovered && messageModel.count > 1
        bottomLeftRadius: folded ? RibbonTheme.metrics.panelRadius : 0
        bottomRightRadius: bottomLeftRadius
        color: control.messageSurface
        Behavior on color {
            ColorAnimation {
                duration: control.animationTime
                easing.type: Easing.OutSine
            }
        }

        RowLayout{
            anchors.centerIn: parent
            RibbonButton{
                checkable: true
                showBg: false
                showHoveredBg: false
                iconSource: RibbonIcons.DismissCircle
                ribbonIcon.iconSize: handler.implicitHeight - 2
                tipText: qsTr("Clear All")
                onClicked: clearMessages()
                visible: !folded
            }

            RibbonButton{
                id: folded_btn
                checkable: true
                showBg: false
                showHoveredBg: false
                ribbonIcon.iconSize: handler.implicitHeight - 2
                iconSource: RibbonIcons.TriangleDown
                rotation: checked ? 0 : 180
                checked: true
                tipText: checked ? qsTr("Show all messages") : qsTr("Hide all messages")
                textColor: RibbonTheme.palette.ink
                onClicked:{
                    auto_scroll_btn_timer.restart()
                }

                Behavior on rotation {
                    NumberAnimation {
                        duration: control.animationTime
                        easing.type: Easing.OutSine
                    }
                }
            }
        }
    }

    Component.onCompleted: {
        message_list.currentIndex = messageModel.count - 1
        if (_hostWindow && "messageBar" in _hostWindow)
            _hostWindow.messageBar = control
    }

    function showMessage(type, text, actionALabel, actionBLabel, externalURL,
                         externalURLLabel, disableMultiline, rounded){
        let item = {}
        if(type)
            item['type'] = type
        if(text)
            item['text'] = text
        if(actionALabel)
            item['actionALabel'] = actionALabel
        if(actionBLabel)
            item['actionBLabel'] = actionBLabel
        if(externalURL)
            item['externalURL'] = externalURL
        if(externalURLLabel)
            item['externalURLLabel'] = externalURLLabel
        if(disableMultiline)
            item['disableMultiline'] = disableMultiline
        if(rounded)
            item['rounded'] = rounded
        messageModel.append(item)
    }

    function clearMessages(){
        folded_btn.checked = true
        auto_scroll_btn_timer.stop()
        message_list.currentIndex = -1
        messageModel.clear()
    }
}
