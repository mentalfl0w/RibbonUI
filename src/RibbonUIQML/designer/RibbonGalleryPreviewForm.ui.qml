import QtQuick 2.15
import RibbonUIQML 1.3

Rectangle {
    id: canvas
    width: 1200
    height: 680
    color: "#eff0f2"
    property alias ribbon: ribbon
    property alias messageGroup: notices

    TabBar {
        id: ribbon
        objectName: "galleryTabs"
        anchors.topMargin: 10
        anchors.leftMargin: 10
        anchors.rightMargin: 10
        modernStyle: true
        isDarkMode: false
        showSettingsBtn: false
        showDemoTools: false
        heartImage: "heart.png"
        viewPopup: previewPopup
        notifications: notices
        notificationHeight: notices.folded ? notices.currentMessageHeight : 0
    }

    RibbonPopup {
        id: previewPopup
        objectName: "galleryViewPopup"
    }

    RibbonMessageBarGroup {
        id: notices
        objectName: "galleryNotices"
        x: ribbon.x
        y: ribbon.y + ribbon.height - ribbon.modernMargin + topMargin
        implicitWidth: ribbon.width
        target: canvas
    }
}
