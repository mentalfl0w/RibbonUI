import QtQuick 2.15
import QtQuick.Layouts 1.11
import QtQuick.Controls 2.15
import QtQuick.Window 2.15
import RibbonUIQML 1.3
import RibbonUIAPP 1.3

RibbonBackStagePage{
    id: page
    pageName: qsTr("Settings")
    Flickable {
        id: viewport
        anchors.fill: parent
        contentWidth: width
        contentHeight: sections.implicitHeight + 24
        clip: true
        boundsBehavior: Flickable.StopAtBounds
        ScrollBar.vertical: RibbonScrollBar {}
        Column {
            id: sections
            width: Math.max(0, viewport.width - 24)
            spacing: 24
            RibbonBackStageGroup {
                width: sections.width
                height: appearance.implicitHeight + 46
                groupName: qsTr("Theme center")
                Column {
                    id: appearance
                    width: parent.width
                    spacing: 14
                    Flow {
                        width: parent.width
                        spacing: 20
                        RowLayout {
                            RibbonText { text: qsTr("Current Theme: "); viewOnly: true }
                            RibbonComboBox {
                                id: theme_combo
                                objectName: "themeModePicker"
                                componentHeight: 28
                                model: [qsTr("Light"), qsTr("Dark"), qsTr("System")]
                                readonly property var modes: [RibbonThemeType.Light, RibbonThemeType.Dark, RibbonThemeType.System]
                                iconSource: RibbonIcons.DarkTheme
                                currentIndex: modes.indexOf(RibbonTheme.themeMode)
                                onActivated: RibbonTheme.themeMode = modes[currentIndex]
                            }
                        }
                        RowLayout {
                            height: 28
                            RibbonText { text: qsTr("Current Style: "); viewOnly: true }
                            RibbonSwitchButton {
                                text: qsTr("Style")
                                grabberText: checked ? qsTr("Modern") : qsTr("Classic")
                                onClicked: RibbonTheme.modernStyle = checked
                                checked: RibbonTheme.modernStyle
                            }
                        }
                    }
                    RibbonThemeCenter {
                        objectName: "themeCenter"
                        width: parent.width
                    }
                }
            }
            RibbonBackStageGroup{
                height: 72
                width: sections.width
                groupName: qsTr("Text Render")
                RowLayout{
                    RibbonText{
                        text: qsTr("Current Text Render: ")
                    }
                    RibbonSwitchButton{
                        id: render_btn
                        text: qsTr("Render")
                        grabberText: RibbonTheme.nativeText ? qsTr("Native") : qsTr("Qt")
                        checked: RibbonTheme.nativeText
                        Layout.alignment: Qt.AlignHCenter
                        onClicked: {
                            RibbonTheme.nativeText = checked
                        }
                    }
                }
            }
            RibbonBackStageGroup{
                height: 72
                width: sections.width
                groupName: qsTr("TitleBar")
                RowLayout{
                    RibbonText{
                        text: qsTr("Show TitleBar Icon: ")
                    }
                    RibbonSwitchButton{
                        text: qsTr("Icon")
                        grabberText: checked ? qsTr("Show") : qsTr("Hide")
                        checked: Window.window && Window.window.titleBar ? Window.window.titleBar.titleIcon.visible : true
                        Layout.alignment: Qt.AlignHCenter
                        onClicked: {
                            Window.window.titleBar.titleIcon.visible = checked
                        }
                    }
                }
            }
            RibbonBackStageGroup{
                height: 72
                width: sections.width
                groupName: qsTr("Language")
                ColumnLayout{
                    RowLayout{
                        RibbonText{
                            text: qsTr("Current Language: ")
                        }
                        RibbonComboBox{
                            id: lang_combo
                            model: ListModel {
                            }
                            textRole: "text"
                            iconSource: RibbonIcons.LocalLanguage
                            Component.onCompleted: update_state()
                            onActivated: Localization.currentLanguage = model.get(currentIndex).value
                            Connections{
                                target: Localization
                                function onCurrentLanguageChanged(){
                                    lang_combo.update_state()
                                }
                            }
                            function update_state(){
                                model.clear()
                                let langs = Localization.languageList()
                                for(let i = 0; i < langs.length; i++){
                                    model.append({
                                                          text:Localization.languageTranslate(langs[i]),
                                                          value:langs[i]
                                                      })
                                }

                                currentIndex = find(Localization.languageTranslate(Localization.currentLanguage))
                            }
                        }
                    }
                }
            }
        }
    }
}
