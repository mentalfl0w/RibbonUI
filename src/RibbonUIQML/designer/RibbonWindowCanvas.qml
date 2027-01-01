import QtQuick 2.15
import RibbonUI 1.3

Item {
    id: canvas
    width: 640
    height: 320

    property RibbonWindow previewWindow: RibbonWindow {
        width: canvas.width
        height: canvas.height
        title: qsTr("RibbonWindow")
        designCanvas: canvas
        titleBar.title: title
        titleBar.titleIconSource: RibbonIcons.Save

        RibbonButton {
            anchors.centerIn: parent
            text: qsTr("Inside RibbonWindow")
        }
    }
}
