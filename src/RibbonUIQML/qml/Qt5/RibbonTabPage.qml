import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Window 2.15
import RibbonUI 1.3

Item {
    id: control
    property bool designCanvas: false
    property int delegateCount: 0
    property string title
    required default property Component content
    // Zero keeps immediate neighbour incubation for existing applications.
    // Heavy pages can wait for navigation to settle without delaying selection.
    property int preloadDelay: 0
    property bool needActive: SwipeView.isCurrentItem || SwipeView.isNextItem || SwipeView.isPreviousItem
    // Preloaded neighbours must not keep the render loop busy.
    readonly property bool animationsActive: designCanvas || (SwipeView.isCurrentItem && visible
                                             && !!Window.window && Window.window.visible
                                             && Window.window.visibility !== Window.Minimized)
    property var delegateList: []

    readonly property var contentItem: main_loader.item ? main_loader.item.containerItem : undefined

    signal containerItemUpdated()
    clip: true

    onContentChanged: {
        delegateList.push({
                               "content": content,
                               "index": control.delegateCount++
                           })
    }

    Loader{
        id: main_loader
        property bool admitted: false
        readonly property bool selected: control.SwipeView.isCurrentItem
        active: control.designCanvas || control.needActive && (control.preloadDelay <= 0 || !control.SwipeView.view
                                       || selected || admitted)
        // Preload the controls, but don't rasterize a delayed page outside
        // the clipped list. During a slide keep both intersecting pages live.
        readonly property Item viewport: control.SwipeView.view ? control.SwipeView.view.contentItem : null
        visible: control.designCanvas || control.preloadDelay <= 0 || selected || !(viewport instanceof ListView)
                 || !viewport.clip || control.parent !== viewport.contentItem
                 || (control.x < viewport.contentX + viewport.width && control.x + control.width > viewport.contentX
                     && control.y < viewport.contentY + viewport.height && control.y + control.height > viewport.contentY)
        anchors.fill: parent
        asynchronous: !control.designCanvas && (control.preloadDelay <= 0 || !selected)
        onLoaded: admitted = true
        onActiveChanged: if (!active) admitted = false
        Timer {
            interval: Math.max(0, control.preloadDelay)
            running: control.needActive && !main_loader.active
            onTriggered: main_loader.admitted = true
        }
        sourceComponent: Flickable{
            id: view
            property alias containerItem: container
            property int loadedItem: 0
            ScrollIndicator.horizontal: RibbonScrollIndicator{
                anchors.bottom: view.bottom
                anchors.horizontalCenter: view.horizontalCenter
                width: view.width - 10
            }
            contentWidth: container.width
            // Let each group own its width. Writing a layout width back to the
            // incubating Loader can otherwise pin the loaded item to zero.
            Row {
                id: container
                spacing: 0
                height: parent.height
                Repeater{
                    model: control.delegateList
                    Loader{
                        required property var modelData
                        height: container.height
                        active: control.designCanvas || control.needActive
                        sourceComponent: control.delegateList[modelData.index].content
                        onLoaded: view.loadedItem++
                    }
                }
            }
        }
        // Post once after the last group completes, without waiting for the
        // animation clock. A quick page change can replace the entire load.
        readonly property bool groupsReady: active && status === Loader.Ready && !!item
                                            && item.loadedItem === control.delegateCount
                                            && control.delegateCount > 0
        onGroupsReadyChanged: if (groupsReady) Qt.callLater(notifyReady, item)
        function notifyReady(snapshot) {
            if (groupsReady && item === snapshot)
                control.containerItemUpdated()
        }
    }

    function getItem( index ){
        return contentItem.children[index].item
    }

}
