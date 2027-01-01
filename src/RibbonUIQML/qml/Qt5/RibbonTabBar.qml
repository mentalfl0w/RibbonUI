import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.11
import QtQuick.Window 2.15
import QtGraphicalEffects 1.15
import RibbonUI 1.3

Item{
    id: root
    height: folded ? top_border.height + bar.contentHeight + bottom_border.height: modernStyle ? 200 : 180
    anchors{
        top: parent.top
        left: parent.left
        right:parent.right
    }
    property bool folded: false
    // A Form Editor preview can show one page outside SwipeView's virtualized list.
    property int designPage: -1
    onDesignPageChanged: if (designViewport.ready) showDesignPage()
    property int lastIndex
    default property alias content: stack.contentData
    property alias rightToolBar: tool_bar.data
    property bool modernStyle: RibbonTheme.modernStyle
    property bool isDarkMode: RibbonTheme.isDarkMode
    readonly property var ribbonColors: isDarkMode ? RibbonTheme.darkPalette : RibbonTheme.lightPalette
    property string bgColor: root.ribbonColors.ribbon
    property real bgOpacity: blurEnabled ? 0.8 : 1
    property string borderColor: isDarkMode ? "black" : "#CCCCCC"
    property bool showSettingsBtn: true
    property alias count: bar.count
    // Embedded Quick views may have a plain QQuickWindow as host.
    readonly property var _hostWindow: Window.window
    readonly property Item _viewItems: _hostWindow && "viewItems" in _hostWindow
                                       ? _hostWindow.viewItems || null : null
    property bool blurEnabled: _viewItems !== null
    property real modernMargin: modernStyle && ! folded ? 10 : 0
    property real notificationHeight: {
        const bar = _hostWindow && "messageBar" in _hostWindow ? _hostWindow.messageBar : null
        return bar && bar.folded ? bar.currentMessageHeight : 0
    }

    signal settingsBtnClicked()

    Component {
        id: ribbonTabButton
        RibbonTabButton{
            isDarkMode: root.isDarkMode
            height: bar.contentHeight
        }
    }

    Rectangle {
        id: top_border
        anchors.top: parent.top
        width: parent.width
        height: 1
        color: modernStyle ? "transparent" : bgColor
        opacity:bgOpacity
        Behavior on color {
            ColorAnimation {
                duration: 60
                easing.type: Easing.OutSine
            }
        }
    }

    // Draw the shadow from the outline, without capturing the live toolbar.
    RectangularGlow {
        anchors.fill: bg
        visible: root.modernStyle && !root.folded && bg.height > 0
        glowRadius: 7
        cornerRadius: blur.radius
        color: root.isDarkMode ? "white" : "black"
        opacity: 0.2
    }

    Item {
        id:bg
        anchors
        {
            top: modernStyle ? bar_view.bottom : top_border.bottom
            left: parent.left
            right: parent.right
            bottom: bottom_border.top
            topMargin: modernMargin
            leftMargin: anchors.topMargin
            rightMargin: anchors.topMargin
            bottomMargin: anchors.topMargin
        }
        clip: true

        RibbonBlur{
            id: blur
            enableEffect: root.blurEnabled && !!target
                          && targetRect.x < target.width && targetRect.x + targetRect.width > 0
                          && targetRect.y < target.height && targetRect.y + targetRect.height > 0
            clipToRadius: effectActive
            anchors.fill: parent
            maskColor: bgColor
            maskOpacity: bgOpacity
            useSolidBg: true
            radius: modernStyle ? RibbonTheme.metrics.panelRadius : 0
            clip: true
            target: root.blurEnabled ? root._viewItems : null
            targetRect: mappedTargetRect()
            Behavior on maskColor {
                ColorAnimation {
                    duration: 60
                    easing.type: Easing.OutSine
                }
            }
        }
    }

    Flickable{
        id: bar_view
        clip: true
        boundsBehavior: Flickable.StopAtBounds
        anchors{
            top:top_border.bottom
            left: parent.left
            right:tool_bar.left
        }
        height: bar_layout.height
        z:1
        contentWidth: bar_layout.width
        ScrollIndicator.horizontal: RibbonScrollIndicator{visible:false}
        RowLayout
        {
            id: bar_layout
            spacing: 0
            RibbonTabButton{
                id: setting_btn
                isDarkMode: root.isDarkMode
                Layout.preferredHeight: bar.contentHeight
                checkable: false
                Layout.alignment: Qt.AlignHCenter
                Layout.leftMargin: 5
                Layout.rightMargin: 10
                text: qsTr("Settings")
                onClicked: settingsBtnClicked()
                visible: root.showSettingsBtn
            }
            TabBar {
                id: bar
                Layout.alignment: Qt.AlignHCenter
                background: Item{}
                position: TabBar.Header
                Binding {
                    target: bar
                    property: "currentIndex"
                    value: stack.currentIndex
                    when: root.designPage < 0
                }
            }
        }
    }

    RowLayout{
        id: tool_bar
        z:2
        spacing: 10
        width: implicitWidth
        height: bar.contentHeight
        layoutDirection: Qt.RightToLeft
        anchors{
            top:top_border.bottom
            right:parent.right
            rightMargin: tool_bar.spacing
        }
    }

    // Reserve the control's own strip so the last group remains scrollable and clickable.
    RibbonButton{
        id: foldButton
        z: 2
        visible: !root.folded
        width: 24
        height: 22
        anchors{
            right: parent.right
            bottom: stack.bottom
            rightMargin: root.modernMargin + 2
            bottomMargin: root.modernMargin + 4
        }
        iconSource: RibbonIcons.ChevronDown
        Behavior on rotation {
            NumberAnimation{
                duration: 100
                easing.type: Easing.OutSine
            }
        }
        rotation: root.folded ? 0 : 180
        onClicked: root.folded = !root.folded
        showBg: false
        showHoveredBg: false
        isDarkMode: root.isDarkMode
        tipText: folded ? qsTr("Show") : qsTr("Hide")
        textColor: root.ribbonColors.ink
    }

    SwipeView {
        id: stack
        z:0
        visible: root.designPage < 0
        anchors{
            top: bar_view.bottom
            left: parent.left
            // In the Qt 5 Designer items can arrive before contentItem.
            right: stack.contentItem ? parent.right : undefined
            rightMargin: foldButton.width + 4
        }
        interactive: false
        clip: true
        property int origin_height: root.height - bar.contentHeight - top_border.height * 2
        height: !contentItem || folded ? 0 : origin_height
        currentIndex: bar.currentIndex
        background: Item{
            anchors{
                fill: parent
                topMargin: modernStyle ? 10 :0
                leftMargin: modernStyle ? 10 :0
                rightMargin: modernStyle ? 10 :0
                bottomMargin: modernStyle ? 10 :0
            }
        }
        contentItem: ListView {
            anchors{
                fill: parent
                topMargin: modernStyle ? 10 :0
                leftMargin: modernStyle ? 10 :0
                rightMargin: modernStyle ? 10 :0
                bottomMargin: modernStyle ? 10 :0
            }
            clip: true
            model: stack.contentModel
            interactive: stack.interactive
            currentIndex: stack.currentIndex
            focus: stack.focus

            spacing: stack.spacing
            orientation: stack.orientation
            snapMode: ListView.SnapOneItem
            boundsBehavior: Flickable.StopAtBounds

            highlightRangeMode: ListView.StrictlyEnforceRange
            preferredHighlightBegin: 0
            preferredHighlightEnd: 0
            // The ListView's empty highlight otherwise animates its width for
            // seconds during startup. Keep the actual page movement unchanged.
            highlightResizeDuration: 0
            highlightMoveDuration: 250
            maximumFlickVelocity: 4 * (stack.orientation === Qt.Horizontal ? width : height)
        }

        Behavior on height {
            enabled: folded
            NumberAnimation {
                duration: 167
                easing.type: Easing.OutSine
            }
        }

        Component.onCompleted: {
            for (let i=0,sign=0; i < stack.contentData.length; i++)
            {
                let item = stack.contentData[i]
                if(item instanceof RibbonTabPage){
                    let btn = ribbonTabButton.createObject(bar,{text:item.title,index:sign})
                    item.titleChanged.connect(function(){btn.text=item.title})
                    if (sign === Math.max(root.designPage, 0))
                    {
                        btn.checked = true
                    }
                    sign++
                    if (root.designPage < 0)
                        btn.need_fold.connect(hideStack)
                    root.foldedChanged.connect(function(){btn.setFolded(folded)})
                }
            }
            designViewport.ready = true
            if (root.designPage >= 0)
                root.showDesignPage()
        }
    }

    Item {
        id: designViewport
        anchors.fill: stack
        anchors.margins: root.modernMargin
        clip: true
        property bool ready: false
        property int pageIndex: -1
        property var page
    }

    function showDesignPage() {
        if (designViewport.page) {
            const previousPage = designViewport.page
            previousPage.designCanvas = false
            previousPage.anchors.fill = undefined
            stack.insertItem(designViewport.pageIndex, previousPage)
            designViewport.page = null
        }
        if (designPage < 0 || designPage >= stack.count)
            return
        const page = stack.takeItem(designPage)
        designViewport.page = page
        designViewport.pageIndex = designPage
        page.parent = designViewport
        page.anchors.fill = designViewport
        page.designCanvas = true
        setPage(designPage)
    }

    Rectangle {
        id: bottom_border
        anchors.top: stack.bottom
        anchors.topMargin: root.modernStyle ? root.notificationHeight : 0
        width: parent.width
        height: 1
        color: modernStyle ? "transparent" : bgColor
        opacity:bgOpacity
        Rectangle{
            anchors{
                left: parent.left
                right: parent.right
                bottom: parent.bottom
            }
            z: 3
            color: borderColor
            height: 1
            visible: !modernStyle
            Behavior on color {
                ColorAnimation {
                    duration: 60
                    easing.type: Easing.OutSine
                }
            }
        }
        Behavior on color {
            ColorAnimation {
                duration: 60
                easing.type: Easing.OutSine
            }
        }
    }

    Behavior on height {
        NumberAnimation {
            duration: 167
            easing.type: Easing.OutSine
        }
    }

    Timer{
        id: timer
        interval: 500
        repeat: false
        onTriggered: folded = false
    }

    Component.onCompleted: {
        if (_hostWindow && "tabBar" in _hostWindow)
            _hostWindow.tabBar = root
    }

    //onModern_styleChanged: refresh()

    function addPage(content, is_highlight)
    {
        var item
        if (content instanceof Component)
            item = content
        else
        {
            item = Qt.createComponent(content, bar)
            if (component.status === Component.Error) {
                console.log(qsTr("RibbonTabBar: Error loading component:"), component.errorString());
                return
            }
        }
        if(item instanceof RibbonTabPage){
            let btn = ribbonTabButton.createObject(bar,{text:qsTr(item.title),index:bar.count-1,highlight:is_highlight})
            btn.need_fold.connect(hideStack)
            root.foldedChanged.connect(function(){btn.setFolded(folded)})
        }
    }

    function deletePage(index)
    {
        for (var i=0, count = 0; i < bar.contentChildren.length; i++)
        {
            var item = bar.itemAt(i)
            if(item instanceof RibbonTabButton){
                if (count === index)
                {
                    item.destroy()
                    break
                }
                count++
            }
        }
        for (let i=0, count = 0; i < stack.contentChildren.length; i++)
        {
            let item = stack.itemAt(i)
            if(item instanceof RibbonTabGroup){
                if (count === index)
                {
                    item.destroy()
                    break
                }
                count++
            }
        }
    }

    function hideStack(need_hide, index)
    {
        if (typeof(lastIndex)==='undefined'||lastIndex===index||lastIndex!==index&&!need_hide)
        {
            folded = need_hide && !folded
        }
        lastIndex = index
    }

    function refresh()
    {
        if(!folded)
        {
            folded = true
            timer.start()
        }
    }

    function setPage(index)
    {
        for (let i=0, count = 0; i < bar.contentChildren.length; i++)
        {
            let item = bar.itemAt(i)
            if(item instanceof RibbonTabButton){
                if (count === index)
                {
                    item.checked = true
                    break
                }
                count++
            }
        }
    }
}
