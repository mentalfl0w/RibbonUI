import QtQuick 2.15
import RibbonUIQML 1.3

RibbonButton {
    required property string commandId
    property bool iconOnly: false
    readonly property var command: hostCommands[commandId]
    readonly property var host: command.action
    objectName: commandId
    width: iconOnly ? 36 : 86
    height: 30
    showBg: false
    text: iconOnly ? "" : host.text
    iconSource: command.iconSource
    ribbonIcon.iconSize: iconOnly ? 18 : 16
    enabled: host.enabled
    checkable: host.checkable
    checked: host.checked
    tipText: command.shortcut ? host.text + "  " + command.shortcut : host.text
    Accessible.name: host.text
    onClicked: host.trigger()
}
