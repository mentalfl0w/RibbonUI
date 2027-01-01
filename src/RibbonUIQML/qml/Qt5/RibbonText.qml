import QtQuick 2.15
import QtQuick.Controls 2.15
import RibbonUIQML 1.3

TextEdit {
    id: control
    readOnly: true
    color: control.ribbonColors.ink
    property bool isDarkMode: RibbonTheme.isDarkMode
    readonly property var ribbonColors: isDarkMode ? RibbonTheme.darkPalette : RibbonTheme.lightPalette
    property bool viewOnly: false
    padding: 0
    topPadding: 0
    leftPadding: 0
    rightPadding: 0
    bottomPadding: 0
    selectByMouse: true
    selectionColor: control.ribbonColors.selection
    selectedTextColor: control.ribbonColors.ink
    wrapMode: TextEdit.WrapAnywhere
    enabled: !viewOnly
    font.family: Qt.platform.os === "osx" ? "PingFang SC" : "Microsoft YaHei UI"
    renderType: RibbonTheme.nativeText ? TextEdit.NativeRendering : TextEdit.QtRendering
    onRenderTypeChanged: {
        selectAll()
        deselect()
    }

    MouseArea{
        anchors.fill: parent
        cursorShape: Qt.IBeamCursor
        acceptedButtons: Qt.RightButton
        property var textMenu: null
        onClicked: {
            if (control.viewOnly)
                return
            if (!textMenu)
                textMenu = menuFactory.createObject(control)
            if (textMenu)
                textMenu.popup()
        }
        Component {
            id: menuFactory
            RibbonTextBoxMenu {
                objectName: "ribbonTextMenu"
                parent: control
                inputItem: control
            }
        }
    }
}
