import QtQuick
import QtQuick.Layouts
import RibbonUIQML 1.3

RibbonWindow {
    id: window
    title: "Document — RibbonUI"
    visible: true
    Component.onCompleted: {
        RibbonTheme.modernStyle = true
        RibbonTheme.themeMode = RibbonThemeType.Light
    }
    width: 1040
    height: 760

    component CommandButton: RibbonButton {
        width: 36
        height: 32
        showBg: false
    }

    function applyFormat(properties) {
        formatter.apply(editor.textDocument, editor.selectionStart, editor.selectionEnd, properties)
    }

    RibbonPopup {
        id: settingsPopup
        x: (window.width - width) / 2
        y: (window.height - height) / 2
        contentItems: Component {
            Item {
                implicitWidth: 652
                implicitHeight: themeCenter.implicitHeight + 42
                RibbonThemeCenter {
                    id: themeCenter
                    x: 16
                    y: 28
                }
            }
        }
        destroyAfterClose: false
    }

    RibbonTabBar {
        onSettingsBtnClicked: settingsPopup.open()
        RibbonTabPage {
            title: "Home"
            Row {
                RibbonTabGroup {
                    text: "Clipboard"
                    width: 119
                    height: parent.parent.height
                    Row {
                        anchors.verticalCenter: parent.verticalCenter
                        spacing: 0
                        CommandButton { iconSource: RibbonIcons.ClipboardPaste; tipText: "Paste"; onClicked: editor.paste() }
                        CommandButton { iconSource: RibbonIcons.Copy; tipText: "Copy"; onClicked: editor.copy() }
                        CommandButton { iconSource: RibbonIcons.Cut; tipText: "Cut"; onClicked: editor.cut() }
                    }
                }
                RibbonTabGroup {
                    text: "Font"
                    width: 339
                    height: parent.parent.height
                    Row {
                        anchors.verticalCenter: parent.verticalCenter
                        spacing: 0
                        RibbonComboBox {
                            width: 150
                            height: 27
                            anchors.verticalCenter: parent.verticalCenter
                            model: ["Arial", "Georgia", "Verdana", "Times New Roman", "Courier New"]
                            onActivated: window.applyFormat({family: currentText})
                        }
                        RibbonSpinBox {
                            width: 70
                            height: 30
                            anchors.verticalCenter: parent.verticalCenter
                            from: 6
                            to: 96
                            value: 12
                            editable: true
                            onValueModified: window.applyFormat({size: value})
                        }
                        CommandButton {
                            iconSource: RibbonIcons.TextBold
                            tipText: "Bold"
                            checkable: true
                            onClicked: window.applyFormat({bold: checked})
                        }
                        CommandButton {
                            iconSource: RibbonIcons.TextItalic
                            tipText: "Italic"
                            checkable: true
                            onClicked: window.applyFormat({italic: checked})
                        }
                        CommandButton {
                            iconSource: RibbonIcons.TextUnderline
                            tipText: "Underline"
                            checkable: true
                            onClicked: window.applyFormat({underline: checked})
                        }
                    }
                }
                RibbonTabGroup {
                    text: "Text color"
                    width: 251
                    height: parent.parent.height
                    RibbonSwatchColorPicker {
                        x: 1
                        colors: defaultSwatches.colors.slice(0, 40)
                        onActivated: value => window.applyFormat({color: value})
                    }
                }
            }
        }
        RibbonTabPage {
            title: "Insert"
            Row {
                RibbonTabGroup {
                    text: "Date"
                    width: 352
                    height: parent.parent.height
                    Row {
                        anchors.verticalCenter: parent.verticalCenter
                        RibbonDatePicker {
                            id: datePicker
                            anchors.verticalCenter: parent.verticalCenter
                            currentDate: new Date(2024, 1, 29)
                        }
                        CommandButton {
                            iconSource: RibbonIcons.Calendar
                            tipText: "Insert date"
                            onClicked: {
                                const date = Qt.formatDate(datePicker.currentDate, "yyyy-MM-dd")
                                const start = editor.selectionStart
                                editor.remove(start, editor.selectionEnd)
                                editor.insert(start, date)
                                editor.cursorPosition = start + date.length
                            }
                        }
                    }
                }
            }
        }
    }

    RibbonSwatchColorPicker { id: defaultSwatches; visible: false }

    RibbonPaperView {
        anchors.fill: parent
        anchors.topMargin: 9
        anchors.rightMargin: 10
        pageWidth: Math.round((width + 10) * 0.7)
        isMainView: true
        pageMargin: 48
        pageHeight: 612
        RibbonText {
            id: editor
            Layout.fillWidth: true
            Layout.leftMargin: 48
            Layout.rightMargin: 48
            Layout.topMargin: 40
            Layout.minimumHeight: 540
            readOnly: false
            persistentSelection: true
            textFormat: TextEdit.RichText
            font.family: "Arial"
            font.pixelSize: 12
            text: "<h1>Design review</h1><p>Select some text to change its font, size or color.</p>"
        }
    }

    RibbonBottomBar {
        RibbonText { viewOnly: true; font.pixelSize: 12; text: editor.getText(0, editor.length).length + " characters" }
    }
}
