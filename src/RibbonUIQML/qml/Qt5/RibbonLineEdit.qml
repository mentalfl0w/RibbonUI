import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.11
import RibbonUIQML 1.3

TextField{
    id: control
    autoScroll:true
    property bool isDarkMode: RibbonTheme.isDarkMode
    readonly property var ribbonColors: isDarkMode ? RibbonTheme.darkPalette : RibbonTheme.lightPalette
    property int iconSource
    property bool showClearBtn: true
    property alias clearBtn: clearBtn
    property alias icon: icon
    focus: true
    color: control.ribbonColors.ink
    padding: 5
    leftPadding: icon.visible ? icon.contentWidth + padding*2 : padding
    rightPadding: clearBtn.visible ? clearBtn.width + padding*2 : padding
    placeholderText: qsTr("Please input:")
    placeholderTextColor: control.isDarkMode ? Qt.rgba(1, 1, 1, 0.5) : Qt.rgba(0, 0, 0, 0.5)
    selectByMouse: true
    selectionColor: control.ribbonColors.selection
    selectedTextColor: control.ribbonColors.ink
    opacity: enabled ? 1 : 0.3
    signal commit()
    width:150
    height:20
    onCommit: cursorVisible = false
    renderType: RibbonTheme.nativeText ? TextField.NativeRendering : TextField.QtRendering
    background: Rectangle{
        radius: RibbonTheme.metrics.fieldRadius
        implicitHeight: 20
        implicitWidth: 150
        color: control.ribbonColors.field
        border.color: control.activeFocus ? control.ribbonColors.fieldFocus
                      : control.hovered ? control.ribbonColors.mark : control.ribbonColors.fieldStroke
        border.width: 1
        Behavior on border.color { ColorAnimation { duration: 65 } }
    }
    Keys.onEnterPressed: commit()
    Keys.onReturnPressed: commit()
    MouseArea{
        anchors.fill: parent
        cursorShape: Qt.IBeamCursor
        acceptedButtons: Qt.RightButton
        focus: true
        property var textMenu: null
        onClicked: {
            if (control.echoMode === TextInput.Password)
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
                isDarkMode: control.isDarkMode
            }
        }
    }
    RibbonIcon{
        id: icon
        anchors{
            left: parent.left
            leftMargin: parent.padding
            verticalCenter: parent.verticalCenter
        }
        iconSource: parent.iconSource
        iconSize: parent.height - parent.padding
        visible: iconSource
        color: control.ribbonColors.ink
        Behavior on color {
            ColorAnimation {
                duration: 60
                easing.type: Easing.OutSine
            }
        }
    }
    RibbonButton{
        id: clearBtn
        anchors{
            right: parent.right
            rightMargin: parent.padding
            verticalCenter: parent.verticalCenter
        }
        showBg: false
        focusPolicy: Qt.NoFocus
        isDarkMode: control.isDarkMode
        tipText: qsTr("Clear")
        iconSource: RibbonIcons.Dismiss
        height: parent.height - parent.padding
        width: height
        visible: control.text.length > 0 && control.showClearBtn && !control.readOnly && control.activeFocus
        onClicked: parent.clear()
    }
}
