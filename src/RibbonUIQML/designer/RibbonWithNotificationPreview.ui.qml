import QtQuick 2.15
import RibbonUIQML 1.3

Rectangle {
    id: preview
    width: 640
    height: 330
    color: "#eff0f2"
    property alias ribbonFolded: tabBar.folded
    property bool notificationVisible: true

    RibbonTabBar {
        id: tabBar
        objectName: "previewTabBar"
        modernStyle: true
        isDarkMode: false
        showSettingsBtn: false
        notificationHeight: preview.notificationVisible ? notice.height : 0

        RibbonTabPage {
            title: qsTr("Home")
            RibbonTabGroup {
                width: 120
                text: qsTr("Commands")

                RibbonButton {
                    objectName: "previewRibbonCommand"
                    anchors.centerIn: parent
                    text: qsTr("Save")
                    iconSource: RibbonIcons.Save
                }
            }
        }

        RibbonTabPage {
            title: qsTr("View")
            RibbonTabGroup {
                width: 120
                text: qsTr("Window")

                RibbonButton {
                    anchors.centerIn: parent
                    text: qsTr("Zoom")
                    iconSource: RibbonIcons.ZoomIn
                }
            }
        }
    }

    RibbonMessageBar {
        id: notice
        objectName: "previewNotice"
        x: tabBar.modernMargin
        y: tabBar.y + tabBar.height - tabBar.modernMargin
        width: preview.width - 2 * tabBar.modernMargin
        visible: preview.notificationVisible
        type: RibbonMessageBar.Success
        text: qsTr("Document saved")
    }
}
