import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.11
import RibbonUIQML 1.3

Item{
    id: control
    property alias text: textedit.text
    property alias iconSource: textedit.iconSource
    property alias showClearBtn: textedit.showClearBtn
    property alias textedit: textedit
    property alias placeholderText: textedit.placeholderText
    property alias readOnly: textedit.readOnly
    property int maxHeight: 80
    property bool isDarkMode: RibbonTheme.isDarkMode
    readonly property var ribbonColors: isDarkMode ? RibbonTheme.darkPalette : RibbonTheme.lightPalette
    signal commit()
    width: 150
    height: Math.min(flickview.contentHeight, maxHeight)
    Flickable{
        id: flickview
        anchors.fill: parent
        contentWidth: parent.width
        contentHeight: textedit.implicitHeight
        ScrollBar.vertical: ScrollBar {
            anchors.right: flickview.right
            anchors.rightMargin: 2
        }
        boundsBehavior: Flickable.StopAtBounds
        clip: true
        TextArea.flickable:TextArea {
            id: textedit
            property int iconSource
            property bool showClearBtn: true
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
            wrapMode: Text.WrapAnywhere
            renderType: RibbonTheme.nativeText ? TextArea.NativeRendering : TextArea.QtRendering
            opacity: enabled ? 1 : 0.3

            signal commit()
            onCommit: {
                cursorVisible = false
                control.commit()
            }
            background: Rectangle{
                id:bg
                radius: RibbonTheme.metrics.fieldRadius
                color: control.ribbonColors.field
                border.color: textedit.activeFocus ? control.ribbonColors.fieldFocus
                              : textedit.hovered ? control.ribbonColors.mark : control.ribbonColors.fieldStroke
                border.width: 1
                Behavior on border.color {
                    ColorAnimation {
                        duration: 60
                        easing.type: Easing.OutSine
                    }
                }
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
                    if (!textMenu)
                        textMenu = menuFactory.createObject(textedit)
                    if (textMenu)
                        textMenu.popup()
                }
                Component {
                    id: menuFactory
                    RibbonTextBoxMenu {
                        objectName: "ribbonTextMenu"
                        parent: textedit
                        inputItem: textedit
                        isDarkMode: control.isDarkMode
                    }
                }
            }
        }
    }
    RibbonIcon{
        id: icon
        anchors{
            left: parent.left
            leftMargin: textedit.padding
            verticalCenter: parent.verticalCenter
        }
        iconSource: textedit.iconSource
        iconSize: 26 - textedit.padding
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
            rightMargin: textedit.padding
            verticalCenter: parent.verticalCenter
        }
        showBg: false
        focusPolicy: Qt.NoFocus
        isDarkMode: control.isDarkMode
        tipText: qsTr("Clear")
        iconSource: RibbonIcons.Dismiss
        height: 26 - textedit.padding
        width: height
        visible: textedit.text.length > 0 && control.showClearBtn && !textedit.readOnly && textedit.activeFocus
        onClicked: textedit.clear()
    }
}
