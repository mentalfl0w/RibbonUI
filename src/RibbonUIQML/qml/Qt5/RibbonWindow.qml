import QtQuick 2.15
import RibbonUI 1.3
import QtQuick.Window 2.15
import QWindowKit 1.0

Window {
    id:window
    minimumWidth: titleBar.minimumWidth
    enum Status {
        Stardard,
        SingleTask,
        SingleInstance
    }
    default property alias content: container.data
    property int windowStatus: RibbonWindow.Status.Stardard
    property alias windowItems: windowItems
    property alias titleBar: titleBar
    property alias popup: pop
    property bool comfirmedQuit: false
    property bool blurBehindWindow: false
    // QWindowKit draws its Windows top border only on a normal window.
    property int windowsTopFix: Qt.platform.os === 'windows' && visibility === Window.Windowed ? 1 : 0
    property var viewItems
    property var tabBar
    property var bottomBar
    property var messageBar
    readonly property int borderWidth: border_rect.border.width
    readonly property int borderRadius: border_rect.radius
    // Match the native frosted surface while keeping an opaque fallback on X11.
    property color windowTint: RibbonTheme.isDarkMode ? "#2C2B29" : "#FFFFFF"
    // Only for a home window explicitly presented by RibbonSplashScreen.
    property bool deferShowUntilIncubated: false
    // Qt 5 Designer renders Item roots. An explicit canvas can host this window's frame and content.
    property var designCanvas: null
    visible: false
    color: {
        if (Qt.platform.os === "windows" || Qt.platform.os === "osx")
            return blurBehindWindow ? "transparent" : windowTint
        return border_rect.radius > 0 ? "transparent" : RibbonTheme.palette.canvas
    }

    function _presentWindow() {
        window.visible = true
        windowAgent.centralize()
    }

    onActiveChanged: {
        if (!designCanvas && Qt.platform.os === "osx")
            PlatformSupport.showSystemTitleBtns(window,active)
    }

    onBlurBehindWindowChanged: {
        if (designCanvas)
            return
        if (Qt.platform.os === 'windows')
            windowAgent.setWindowAttribute("dwm-blur", blurBehindWindow)
        else if (Qt.platform.os === 'osx')
            windowAgent.setWindowAttribute("blur-effect", blurBehindWindow ? RibbonTheme.isDarkMode ? "dark" : "light" : "none")
    }

    Component.onCompleted: {
        if (designCanvas)
            return
        windowAgent.setup(window)
        if (Qt.platform.os === 'windows')
        {
            windowAgent.setSystemButton(WindowAgent.Minimize, titleBar.minimizeBtn);
            windowAgent.setSystemButton(WindowAgent.Maximize, titleBar.maximizeBtn);
            windowAgent.setSystemButton(WindowAgent.Close, titleBar.closeBtn);
        }
        windowAgent.setSystemButton(WindowAgent.WindowIcon, titleBar.titleIcon);
        windowAgent.setHitTestVisible(titleBar.leftContainer)
        windowAgent.setHitTestVisible(titleBar.rightContainer)
        windowAgent.setTitleBar(titleBar)
        windowAgent.setWindowAttribute("dark-mode", RibbonTheme.isDarkMode)
        blurBehindWindow =  Qt.platform.os === 'windows' && !RibbonUI.isWin11 ? false : true
        if (Qt.platform.os === 'windows')
        {
            windowAgent.setWindowAttribute("dwm-blur", blurBehindWindow)
        }
        if(Qt.platform.os === "osx")
        {
            windowAgent.setWindowAttribute("blur-effect", blurBehindWindow ? RibbonTheme.isDarkMode ? "dark" : "light" : "none")
        }
        RibbonUI.ensureTranslator()
        if (!deferShowUntilIncubated) {
            _presentWindow()
            raise()
            requestActivate()
        }
    }
    Item{
        id: windowItems
        parent: window.designCanvas || window.contentItem
        anchors{
            fill: parent
            topMargin: border_rect.border.width + windowsTopFix
            leftMargin: border_rect.border.width
            rightMargin: border_rect.border.width
            bottomMargin: border_rect.border.width
        }
        RibbonTitleBar {
            id: titleBar
        }
        Item{
            id:container
            anchors{
                top: titleBar.bottom
                left: parent.left
                right: parent.right
                bottom: parent.bottom
            }
            clip: true
        }
    }
    Connections{
        target: RibbonTheme
        function onIsDarkModeChanged() {
            if (window.designCanvas)
                return
            windowAgent.setWindowAttribute("dark-mode", RibbonTheme.isDarkMode)
            if (Qt.platform.os === 'osx')
                windowAgent.setWindowAttribute("blur-effect", blurBehindWindow ? RibbonTheme.isDarkMode ? "dark" : "light" : "none")
        }
    }
    Rectangle{
        parent: window.designCanvas || window.contentItem
        z:99
        anchors.fill: border_rect.parent === parent ? border_rect : undefined
        anchors.margins: border_rect.border.width
        radius: Math.max(0, border_rect.radius - border_rect.border.width)
        antialiasing: radius > 0
        color: !RibbonTheme.isDarkMode ? Qt.rgba(255,255,255,0.3) : Qt.rgba(0,0,0,0.3)
        visible: !window.designCanvas && !Window.active
    }
    Rectangle{
        id: border_rect
        parent: window.designCanvas || window.contentItem
        z: -1
        anchors.fill: parent
        anchors.topMargin: windowsTopFix
        color: Qt.platform.os === "windows"
               ? RibbonUI.alpha(window.windowTint, 0.8)
               : Qt.platform.os === "osx" ? "transparent" : RibbonTheme.palette.canvas
        antialiasing: radius > 0
        border.color: RibbonTheme.palette.windowBorder
        border.width: RibbonTheme.modernStyle && window.visibility === Window.Windowed ?  1 : 0
        radius: !RibbonTheme.modernStyle || window.visibility !== Window.Windowed ? 0
                : Qt.platform.os === "windows" ? (RibbonUI.isWin11 ? 7 : 0) : 10
        visible: !!window.designCanvas || RibbonTheme.modernStyle || blurBehindWindow
    }
    RibbonPopup{
        id: pop
        target: windowItems
        targetRect: Qt.rect(x - windowItems.x, y - windowItems.y, width, height)
        blurEnabled: true
    }

    RibbonPopupDialog{
        id: close_dialog
        target: windowItems
        blurEnabled: true
        targetRect: Qt.rect(x - windowItems.x, y - windowItems.y, width, height)
        positiveText: qsTr("Quit")
        neutralText: qsTr("Minimize")
        negativeText: qsTr("Cancel")
        message: qsTr("Do you want to close this window?")
        title: qsTr("Please note")
        buttonFlags: RibbonPopupDialogType.NegativeButton | RibbonPopupDialogType.PositiveButton | RibbonPopupDialogType.NeutralButton
        onNeutralClicked: window.visibility =  Window.Minimized
        onPositiveClicked: {
            comfirmedQuit = false
            Qt.quit()
        }
    }

    WindowAgent {
        id: windowAgent
    }

    QtObject{
        id: internal
        function dealWithWindows(component, window, sub_windows, window_url){
            if (!(window.object instanceof Window))
            {
                console.error("RibbonWindow: Error loading Window: Instance is not Window.")
                return
            }
            window = window.object
            sub_windows[window_url] = window
            RibbonUI.windowsSet = sub_windows
            window.onClosing.connect(function() {
                component.destroy()
                window.destroy()
                let sub_windows = RibbonUI.windowsSet
                delete sub_windows[window_url]
                RibbonUI.windowsSet = sub_windows
            })
            window.raise()
            window.requestActivate()
        }

        function configWindowAsynchronous(component, args, sub_windows, window_url){
            let window = component.incubateObject(null, args)
            if (window.status !== Component.Ready) {
                window.onStatusChanged = function(status) {
                    if (status === Component.Ready) {
                        console.debug("RibbonWindow:", "Object", window.object, "is now ready.")
                        dealWithWindows(component, window, sub_windows, window_url)
                    }
                }
            } else {
                console.debug("RibbonWindow:", "Object", window.object, "is ready immediately.")
                dealWithWindows(component, window, sub_windows, window_url)
            }
        }
    }

    onClosing:function(event){
        window.raise()
        event.accepted = !comfirmedQuit
        if (comfirmedQuit)
            close_dialog.open()
    }

    function showWindow(window_url, args){
        if(typeof args === "undefined")
            args = {}
        let sub_windows = RibbonUI.windowsSet
        if (sub_windows.hasOwnProperty(window_url)&&sub_windows[window_url]['windowStatus'] !== RibbonWindow.Status.Stardard)
        {
            if (sub_windows[window_url]['windowStatus'] === RibbonWindow.Status.SingleInstance)
            {
                if (args && Object.keys(args).length)
                {
                    for (let arg in args){
                        sub_windows[window_url][arg] = args[arg]
                    }
                }
                if (!sub_windows[window_url].visible)
                {
                    sub_windows[window_url].show()
                }
                sub_windows[window_url].raise()
                sub_windows[window_url].requestActivate()
                RibbonUI.windowsSet = sub_windows
                return
            }
            else
            {
                sub_windows[window_url].close()
            }
        }

        const component = Qt.createComponent(window_url, Component.Asynchronous, null)

        if(component.status !== Component.Ready){
            component.statusChanged.connect(function(){
                if (component.status === Component.Ready) {
                    console.debug("RibbonWindow:", "Component", component, "is now ready.")
                    internal.configWindowAsynchronous(component, args, sub_windows, window_url)
                } else if (component.status === Component.Error) {
                    console.error("RibbonWindow: Error loading Window Component:", component.errorString())
                }
            })
        }
        else{
            console.debug("RibbonWindow:", "Component", component, "is ready immediately.")
            internal.configWindowAsynchronous(component, args, sub_windows, window_url)
        }
    }
}
