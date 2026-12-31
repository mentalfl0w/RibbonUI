import QtQuick 2.15
import RibbonUI 1.1

RibbonTabGroup {
    id: group
    required property var commands
    property alias columns: grid.columns
    width: grid.width + 32
    Grid {
        id: grid
        columns: 2
        spacing: 4
        anchors.centerIn: parent
        Repeater {
            model: group.commands
            CommandButton {
                required property string modelData
                commandId: modelData
            }
        }
    }
}
