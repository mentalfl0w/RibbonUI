import QtQuick 2.15
import QtQuick.Controls 2.15
import RibbonUIQML 1.3

ApplicationWindow {
    id: window
    title: qsTr("RibbonUIQML Designer Preview")
    width: 1200
    height: 680
    visible: true
    property Item tabBar: canvas.ribbon
    property var messageBar

    Component.onCompleted: {
        RibbonTheme.themeMode = RibbonThemeType.Light
        RibbonTheme.modernStyle = true
    }

    RibbonGalleryPreviewForm {
        id: canvas
        anchors.fill: parent
    }

    Binding {
        target: canvas.messageGroup
        property: "targetRect"
        value: canvas.messageGroup.mappedTargetRect()
    }
}
