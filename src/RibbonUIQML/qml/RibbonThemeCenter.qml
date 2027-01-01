import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import RibbonUIQML 1.3

// Embeddable editor. The host chooses if and where settings are persisted.
Column {
    id: center
    width: 620
    spacing: 14
    property bool showWindowBorder: true
    readonly property var colors: RibbonTheme.palette
    readonly property string hex: String(RibbonTheme.accentColor).toUpperCase()
    readonly property var presets: [
        { name: qsTr("Word"), color: "#2C59B7" },
        { name: qsTr("Teal"), color: "#007E83" },
        { name: qsTr("Forest"), color: "#217346" },
        { name: qsTr("Violet"), color: "#7046AD" },
        { name: qsTr("Berry"), color: "#AC305F" },
        { name: qsTr("Copper"), color: "#BA4D15" },
        { name: qsTr("Slate"), color: "#526174" }
    ]

    function updateField() {
        field.text = hex
        errorLabel.visible = false
    }
    function apply() {
        if (RibbonTheme.applyAccent(field.text)) {
            updateField()
        } else {
            errorLabel.visible = true
            field.forceActiveFocus()
            field.selectAll()
        }
    }
    Component.onCompleted: updateField()
    Connections {
        target: RibbonTheme
        function onConfigurationChanged() { center.updateField() }
    }

    Flow {
        width: parent.width
        spacing: 6
        Repeater {
            model: center.presets
            delegate: AbstractButton {
                id: swatch
                required property var modelData
                required property int index
                objectName: "themePreset" + index
                text: modelData.name
                hoverEnabled: true
                width: Math.max(74, label.implicitWidth + 16)
                height: 66
                checked: index === 0 ? !RibbonTheme.customAccent
                                     : RibbonTheme.customAccent && center.hex === modelData.color
                Accessible.name: text
                Accessible.role: Accessible.RadioButton
                Accessible.checked: checked
                onClicked: {
                    if (index === 0) RibbonTheme.resetColors()
                    else RibbonTheme.applyAccent(modelData.color)
                    center.updateField()
                }
                background: Rectangle {
                    radius: RibbonTheme.metrics.controlRadius
                    color: swatch.down ? center.colors.pressed
                          : swatch.hovered ? center.colors.splitHover : "transparent"
                    border.color: swatch.visualFocus ? center.colors.fieldFocus : "transparent"
                }
                contentItem: Column {
                    spacing: 5
                    topPadding: 4
                    Rectangle {
                        width: 36; height: 36
                        anchors.horizontalCenter: parent.horizontalCenter
                        radius: 18
                        color: "transparent"
                        border.width: 2
                        border.color: swatch.checked ? center.colors.accent : "transparent"
                        Rectangle {
                            width: 28; height: 28
                            anchors.centerIn: parent
                            radius: 14
                            color: swatch.modelData.color
                            RibbonIcon {
                                anchors.centerIn: parent
                                visible: swatch.checked
                                iconSource: RibbonIcons.Checkmark
                                iconSize: 18
                                color: "white"
                            }
                        }
                    }
                    Text {
                        id: label
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: swatch.text
                        color: center.colors.ink
                        font.pixelSize: 12
                        font.bold: swatch.checked
                    }
                }
            }
        }
    }

    Flow {
        width: parent.width
        spacing: 10
        RowLayout {
            spacing: 8
            RibbonText { text: qsTr("Custom color"); viewOnly: true }
            RibbonLineEdit {
                id: field
                objectName: "themeHex"
                Layout.preferredWidth: 108
                Layout.preferredHeight: 28
                focus: false
                showClearBtn: false
                placeholderText: "#RRGGBB"
                Accessible.name: qsTr("Custom color")
                onTextEdited: errorLabel.visible = false
                onCommit: center.apply()
                Keys.onEscapePressed: center.updateField()
            }
            RibbonButton {
                objectName: "applyThemeColor"
                text: qsTr("Apply")
                Layout.preferredHeight: 28
                onClicked: center.apply()
            }
        }
        RibbonButton {
            objectName: "restoreWord"
            text: qsTr("Restore Word colors")
            height: 28
            onClicked: { RibbonTheme.resetColors(); center.updateField() }
        }
    }
    Text {
        id: errorLabel
        objectName: "themeError"
        visible: false
        text: qsTr("Use six hex digits, for example #007E83.")
        color: RibbonTheme.isDarkMode ? "#FFA09B" : "#A4262C"
        font.pixelSize: 13
        width: parent.width
        wrapMode: Text.Wrap
    }
    RibbonCheckBox {
        objectName: "followWindowBorder"
        visible: center.showWindowBorder
        text: qsTr("Match the window border to the custom color")
        checked: RibbonTheme.borderFollowsAccent
        onClicked: RibbonTheme.borderFollowsAccent = checked
    }

    Flow {
        width: parent.width
        spacing: 18
        Repeater {
            model: [
                { name: qsTr("Window border"), value: center.colors.windowBorder },
                { name: qsTr("Active tab"), value: center.colors.accent },
                { name: qsTr("Focus"), value: center.colors.fieldFocus },
                { name: qsTr("Selection"), value: center.colors.selection }
            ].slice(center.showWindowBorder ? 0 : 1)
            delegate: RowLayout {
                required property var modelData
                spacing: 8
                Rectangle {
                    Layout.preferredWidth: 22; Layout.preferredHeight: 22
                    radius: 4
                    color: modelData.value
                }
                Column {
                    spacing: 2
                    Text { text: modelData.name; color: center.colors.ink; font.pixelSize: 12 }
                    Text {
                        text: String(modelData.value).toUpperCase()
                        color: center.colors.muted
                        font.pixelSize: 11
                    }
                }
            }
        }
    }
}
