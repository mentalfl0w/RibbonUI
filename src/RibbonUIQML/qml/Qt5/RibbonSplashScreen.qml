import QtQuick 2.15
import RibbonUIQML 1.3
import QtQuick.Layouts 1.11
import QtQuick.Controls 2.15
import QtQuick.Window 2.15
import QWindowKit 1.0

Window {
    id: root
    required property string homeUrl
    width: container.width
    height: container.height
    color: "transparent"
    property real delayMS: 0
    // Opt in for single-use splash content. The window still owns its home.
    property bool releaseContentOnFinish: false
    property alias contentArgs: container.args
    property var homeArgs: ({})
    property string contentSource: "RibbonSplashScreenContent.qml"
    property var contentItems: undefined
    property bool blurBehindWindow :  Qt.platform.os === 'windows' && !RibbonUI.isWin11 ? false : true

    signal showLoadingLog(log: string, others: var)
    signal finished()

    ColumnLayout{
        id: container
        spacing: 10
        property var args: ({})
        Loader{
            id: loader
            active: !root.releaseContentOnFinish || !internal.completed || root.visible
            sourceComponent: contentSource ? undefined : contentItems
            source: contentSource ? contentSource : ""
            onLoaded: root.loadItemArgs()
            Connections {
                target: root
                function onShowLoadingLog(log, others) {
                    if (loader.item)
                        loader.item.dealWithLog(log, others)
                }
            }
            onStatusChanged: {
                if(active && status === Loader.Null &&
                        ((contentSource !== source) ||
                         (contentItems !== sourceComponent))){
                    sourceComponent = contentSource ? undefined : contentItems
                    source = contentSource ? contentSource : ""
                }
            }
        }
    }

    QtObject {
        id: internal
        property var component
        property var incubator
        property var home
        property bool delayElapsed: false
        property bool completed: false

        function loadIfReady() {
            if (!component || completed || incubator)
                return
            if (component.status === Component.Error) {
                console.error("RibbonSplashScreen:", component.errorString())
                return
            }
            if (component.status !== Component.Ready || !delayElapsed)
                return
            incubator = component.incubateObject(null, root.homeArgs)
            if (!incubator) {
                console.error("RibbonSplashScreen: failed to create main window")
                return
            }
            if (incubator.status === Component.Loading)
                incubator.onStatusChanged = checkHome
            else
                checkHome(incubator.status)
        }

        function checkHome(status) {
            if (status === Component.Loading)
                return
            if (status !== Component.Ready || !(incubator.object instanceof Window)) {
                console.error("RibbonSplashScreen: expected a Window for", root.homeUrl)
                return
            }
            home = incubator.object
            // Don't spend frames on the incomplete main scene while incubating.
            // An intentionally hidden window still belongs to its finished handler.
            const present = !home.visible && home instanceof RibbonWindow && home.deferShowUntilIncubated
            if (!home.visible && !present) {
                finish()
                return
            }
            home.frameSwapped.connect(finish)
            if (present)
                home._presentWindow()
            home.raise()
            home.requestActivate()
            home.update()
            fallback.start()
        }

        function finish() {
            if (completed)
                return
            completed = true
            fallback.stop()
            if (home)
                home.frameSwapped.disconnect(finish)
            root.visible = false
            root.finished()
        }
    }

    Timer {
        id: minimumDelay
        interval: Math.max(0, root.delayMS)
        onTriggered: {
            internal.delayElapsed = true
            internal.loadIfReady()
        }
    }

    // Occluded windows may never swap a frame.
    Timer {
        id: fallback
        interval: 1000
        onTriggered: internal.finish()
    }

    WindowAgent {
        id: windowAgent
    }

    Component.onCompleted: {
        windowAgent.setup(root)
        root.flags |= Qt.WindowStaysOnTopHint
        if (Qt.platform.os === 'windows')
        {
            windowAgent.setWindowAttribute("dwm-blur", blurBehindWindow)
        }
        if(Qt.platform.os === "osx")
        {
            windowAgent.setWindowAttribute("blur-effect", blurBehindWindow ? RibbonTheme.isDarkMode ? "dark" : "light" : "none")
            PlatformSupport.showSystemTitleBtns(root, false)
        }
        root.visible = true
        windowAgent.centralize()
        raise()
        requestActivate()

        internal.delayElapsed = delayMS <= 0
        if (!internal.delayElapsed)
            minimumDelay.start()
        internal.component = Qt.createComponent(root.homeUrl, Component.Asynchronous, root)
        internal.component.statusChanged.connect(internal.loadIfReady)
        internal.loadIfReady()
    }

    function loadItemArgs(){
        if(loader.item){
            if (!Object.keys(container.args).length)
                return
            else if(Object.keys(container.args).length){
                for (let arg in container.args){
                    loader.item[arg] = container.args[arg]
                }
            }
            else{
                console.error("RibbonSplashScreen: Arguments error, please check.")
            }
        }
    }
}
