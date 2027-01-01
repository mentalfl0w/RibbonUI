import QtQuick 2.15
import RibbonUIQML 1.3

Rectangle {
    width: 280
    height: 120
    color: "#eff0f2"

    RibbonButton {
        objectName: "previewButton"
        anchors.centerIn: parent
        text: qsTr("Save")
        iconSource: RibbonIcons.Save
        checkable: true
    }
}
