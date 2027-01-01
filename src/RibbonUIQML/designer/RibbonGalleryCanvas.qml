import QtQuick 2.15
import RibbonUI 1.3

Item {
    id: canvas
    property int pageIndex: 0

    Component.onCompleted: {
        RibbonTheme.themeMode = RibbonThemeType.Light
        RibbonTheme.modernStyle = true
    }

    Item {
        id: frame
        // Keep the App's layout width within the Qt 5 Form Editor render surface.
        width: 1200
        height: canvas.height / scale
        scale: canvas.width / width
        transformOrigin: Item.TopLeft

        property RibbonWindow previewWindow: RibbonWindow {
            id: previewWindow
            width: frame.width
            height: frame.height
            title: "RibbonUI APP"
            designCanvas: frame
            titleBar.title: title
            titleBar.titleIconSource: "qrc:/qt/qml/RibbonUI/resources/imgs/icon.png"
            messageBar: notices

            TabBar {
                id: ribbon
                objectName: "galleryTabs"
                designPage: canvas.pageIndex
                heartImage: Qt.resolvedUrl("heart.png")
                viewPopup: previewWindow.popup
                notifications: notices
                notificationHeight: notices.folded ? notices.currentMessageHeight : 0
            }

            RibbonMessageBarGroup {
                id: notices
                objectName: "galleryNotices"
                parent: previewWindow.windowItems
                x: ribbon.x
                y: previewWindow.titleBar.height + ribbon.y + ribbon.height - ribbon.modernMargin + topMargin
                implicitWidth: ribbon.width
                target: parent
                targetRect: mappedTargetRect()
                Component.onCompleted: showMessage(RibbonMessageBar.Info, "Info (default) MessageBar.")
            }
        }
    }
}
