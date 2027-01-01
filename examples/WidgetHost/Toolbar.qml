import QtQuick 2.15
import QtQuick.Controls 2.15
import RibbonUIQML 1.3

Rectangle {
    id: root
    implicitHeight: Math.ceil(tabs.height)
    color: RibbonTheme.palette.canvas
    property font selectionFont
    readonly property bool dark: RibbonTheme.isDarkMode
    readonly property int page: home.SwipeView.isCurrentItem ? 0
                                : insert.SwipeView.isCurrentItem ? 1 : -1
    function applyColor(color) { RibbonTheme.accentColor = color }
    function resetColors() { RibbonTheme.resetColors() }
    function syncPalette() {
        if (editorTheme)
            editorTheme.sync(dark, RibbonTheme.customAccent ? RibbonTheme.accentColor : "transparent")
    }
    Connections {
        target: RibbonTheme
        function onConfigurationChanged() { root.syncPalette() }
    }
    onDarkChanged: syncPalette()
    Component.onCompleted: {
        RibbonUI.setTranslator(RibbonLocalization)
        RibbonLocalization.currentLanguage = "zh_CN"
        syncPalette()
    }
    function selectPage(index) { tabs.setPage(index) }

    Binding {
        target: RibbonTheme
        property: "themeMode"
        value: hostCommands.night.action.checked ? RibbonThemeType.Dark : RibbonThemeType.Light
    }

    RibbonTabBar {
        id: tabs
        showSettingsBtn: false
        modernStyle: true
        blurEnabled: false

        rightToolBar: Row {
            spacing: 8
            CommandButton { commandId: "save" }
            CommandButton { commandId: "theme" }
            CommandButton {
                commandId: "night"
                text: root.dark ? "浅色模式" : "深色模式"
                tipText: text
                Accessible.name: text
                iconSource: root.dark ? RibbonIcons.WeatherSunny : RibbonIcons.WeatherMoon
                checkable: false
                checked: false
            }
        }

        RibbonTabPage {
            id: home
            title: "开始"
            RibbonTabGroup {
                text: "剪贴板"
                width: 162
                Row {
                    anchors.centerIn: parent
                    spacing: 8
                    RibbonPushButton {
                        height: 64
                        iconSize: 34
                        text: hostCommands.paste.action.text
                        iconSource: hostCommands.paste.iconSource
                        tipText: text + "  " + hostCommands.paste.shortcut
                        onClicked: hostCommands.paste.action.trigger()
                    }
                    Column {
                        spacing: 4
                        CommandButton { commandId: "cut"; width: 72 }
                        CommandButton { commandId: "copy"; width: 72 }
                    }
                }
            }

            RibbonTabGroup {
                text: "字体"
                width: 248
                Column {
                    anchors.centerIn: parent
                    spacing: 4
                    Row {
                        spacing: 4
                        RibbonComboBox {
                            width: 144
                            height: 30
                            Accessible.name: "字体"
                            model: Qt.fontFamilies()
                            displayText: root.selectionFont.family
                            currentIndex: model.indexOf(displayText)
                            onActivated: {
                                hostEditor.setFontFamily(currentText)
                                hostEditor.setFocus()
                            }
                        }
                        RibbonComboBox {
                            width: 68
                            height: 30
                            Accessible.name: "字号"
                            model: ["8", "9", "10", "10.5", "11", "12", "14", "15",
                                    "16", "18", "20", "22", "23", "24", "26", "28", "36", "48", "72"]
                            displayText: String(root.selectionFont.pointSize)
                            currentIndex: model.indexOf(displayText)
                            onActivated: {
                                hostEditor.setFontPointSize(Number(currentText))
                                hostEditor.setFocus()
                            }
                        }
                    }
                    Row {
                        spacing: 4
                        Repeater {
                            model: ["bold", "italic", "underline", "strike", "clear"]
                            CommandButton {
                                required property string modelData
                                commandId: modelData
                                iconOnly: true
                                width: 40
                            }
                        }
                    }
                }
            }

            RibbonTabGroup {
                text: "段落"
                width: 188
                Column {
                    anchors.centerIn: parent
                    spacing: 4
                    Row {
                        spacing: 4
                        CommandButton { commandId: "bullets"; width: 86 }
                        CommandButton { commandId: "numbers"; width: 66 }
                    }
                    Row {
                        spacing: 4
                        Repeater {
                            model: ["left", "center", "right", "justify"]
                            CommandButton {
                                required property string modelData
                                commandId: modelData
                                iconOnly: true
                            }
                        }
                    }
                }
            }

            RibbonTabGroup {
                text: "样式"
                width: 248
                Row {
                    spacing: 3
                    anchors.centerIn: parent
                    Repeater {
                        model: ["body", "title", "subtitle"]
                        CommandButton {
                            id: sample
                            required property string modelData
                            commandId: modelData
                            width: 70
                            height: 60
                            showBg: checked
                            iconSource: undefined
                            text: ""
                            Text {
                                anchors.centerIn: parent
                                text: sample.host.text
                                color: sample.textColor
                                font.pixelSize: sample.commandId === "title" ? 22
                                                : sample.commandId === "subtitle" ? 17 : 14
                                font.bold: sample.commandId !== "body"
                                renderType: RibbonTheme.nativeText ? Text.NativeRendering : Text.QtRendering
                            }
                        }
                    }
                }
            }

            CommandGroup { text: "编辑"; columns: 1; commands: ["undo", "redo"]; showBorder: false }
        }
        RibbonTabPage {
            id: insert
            title: "插入"
            CommandGroup { text: "日期和时间"; commands: ["date", "time"] }
            CommandGroup { text: "表格"; commands: ["table", "row"]; showBorder: false }
        }
    }
}
