import QtQuick 2.15
import RibbonUIQML 1.3

Rectangle {
    color: RibbonTheme.palette.canvas
    RibbonThemeCenter {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.margins: 16
        // Native QMainWindow borders belong to the platform.
        showWindowBorder: false
    }
}
