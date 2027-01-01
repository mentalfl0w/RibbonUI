import QtQuick 2.15
import QtQuick.Layouts 1.11
import QtQuick.Controls 2.15
import RibbonUI 1.3

RibbonTabBar {
    id: tab_bar
    readonly property alias tab_bar_tool: tab_bar_tool
    readonly property var slider_layout: basic_page.sliderLayout
    readonly property var slider_with_btn: basic_page.sliderWithBtn
    readonly property var slider_without_btn: basic_page.sliderWithoutBtn
    readonly property var switch_layout: basic_page.switchLayout
    readonly property var btn_with_color_and_grabberText: basic_page.btnWithColorAndGrabberText
    readonly property var checkbox_layout: basic_page.checkBoxLayout
    readonly property var button_layout: basic_page.buttonLayout
    readonly property var btn_without_bg_and_label: basic_page.btnWithoutBgAndLabel
    readonly property var pushbutton_layout: basic_page.pushButtonLayout
    readonly property var lineedit_layout: input_page.lineEditLayout
    readonly property var lineedit_with_icon: input_page.lineEditWithIcon

    property Item popupTarget
    property RibbonPopup viewPopup
    property RibbonMessageBarGroup notifications
    property bool showDemoTools: true
    property url heartImage: "qrc:/qt/qml/RibbonUIAPP/resources/imgs/heart.png"
    property color galleryColor: "#156082"
    property date galleryDate: new Date()

    property Component pickerExample: Component {
        Item {
            property string pickerKind
            implicitWidth: Math.max(300, picker.implicitWidth + 36)
            implicitHeight: heading.height + picker.height + 48
            RibbonText {
                id: heading
                x: 18
                y: 12
                viewOnly: true
                font.pixelSize: 16
                text: pickerKind === "swatch" ? qsTr("Theme Swatches")
                      : pickerKind === "color" ? qsTr("Color Picker") : qsTr("Date Picker")
            }
            Loader {
                id: picker
                x: 18
                y: heading.y + heading.height + 12
                sourceComponent: pickerKind === "date" ? dateExample
                                 : pickerKind === "color" ? colorExample : swatchExample
            }
        }
    }
    property Component swatchExample: Component {
        RibbonSwatchColorPicker {
            objectName: "gallerySwatchPicker"
            currentColor: tab_bar.galleryColor
            onActivated: function(value) { tab_bar.galleryColor = value }
        }
    }
    property Component colorExample: Component {
        RibbonColorPicker {
            objectName: "galleryColorPicker"
            currentColor: tab_bar.galleryColor
            onActivated: function(value) { tab_bar.galleryColor = value }
        }
    }
    property Component dateExample: Component {
        RibbonDatePicker {
            objectName: "galleryDatePicker"
            currentDate: tab_bar.galleryDate
            onActivated: function(value) { tab_bar.galleryDate = value }
        }
    }

    function openPicker(kind) {
        if (viewPopup)
            viewPopup.showContent(pickerExample, { pickerKind: kind })
    }

    rightToolBar: RowLayout{
        id: tab_bar_tool
        visible: tab_bar.showDemoTools
        spacing: 10
        RibbonButton{
            text:"Test Button 1"
            iconSource: RibbonIcons.Alert
            checkable: true
        }
        RibbonButton{
            id: customColors
            text: qsTr("Custom colors")
            iconSource: RibbonIcons.Color
            checkable: true
        }
    }

    RibbonTabPage{
        id: basic_page
        title: qsTr("Basic")
        property var sliderLayout
        property var sliderWithBtn
        property var sliderWithoutBtn
        property var switchLayout
        property var btnWithColorAndGrabberText
        property var checkBoxLayout
        property var buttonLayout
        property var btnWithoutBgAndLabel
        property var pushButtonLayout

        onContainerItemUpdated: {
            basic_page.sliderLayout = getItem(0).sliderLayout
            basic_page.sliderWithBtn = getItem(0).sliderWithBtn
            basic_page.sliderWithoutBtn = getItem(0).sliderWithoutBtn
            basic_page.switchLayout = getItem(1).switchLayout
            basic_page.btnWithColorAndGrabberText = getItem(1).btnWithColorAndGrabberText
            basic_page.checkBoxLayout = getItem(2).checkBoxLayout
            basic_page.buttonLayout = getItem(3).buttonLayout
            basic_page.btnWithoutBgAndLabel = getItem(3).btnWithoutBgAndLabel
            basic_page.pushButtonLayout = getItem(4).pushButtonLayout
            input_page.preloadReady = true
        }

        RibbonTabGroup{
            property alias sliderLayout: slider_layout
            property alias sliderWithBtn: slider_with_btn
            property alias sliderWithoutBtn: slider_without_btn
            showOpenExternal: true
            width: slider_layout.width + 20
            text: qsTr("Slider")
            RowLayout{
                id: slider_layout
                anchors.centerIn: parent
                height: parent.height
                spacing: 0
                RibbonSlider{
                    id: slider_with_btn
                    objectName: "galleryBasicSlider"
                    Layout.alignment: Qt.AlignVCenter
                    slideWidth: 40
                    horizontal: false
                    value: 20
                }
                RibbonSlider{
                    id: slider_without_btn
                    Layout.alignment: Qt.AlignVCenter
                    slideWidth: 40
                    horizontal: false
                    showButton: false
                    value: 40
                }
                ColumnLayout{
                    spacing: 0
                    Layout.alignment: Qt.AlignVCenter
                    RibbonSlider{
                        Layout.alignment: Qt.AlignHCenter
                        slideWidth: 40
                        value: 60
                    }
                    RibbonSlider{
                        Layout.alignment: Qt.AlignHCenter
                        slideWidth: 40
                        showButton: false
                        value: 80
                    }
                }
            }
        }
        RibbonTabGroup{
            width: switch_layout.width + 30
            text: qsTr("Switch Button")
            showOpenExternal: true
            property alias switchLayout: switch_layout
            property alias btnWithColorAndGrabberText: btn_with_color_and_grabberText
            RowLayout{
                id: switch_layout
                anchors.centerIn: parent
                height: parent.height
                spacing: 0
                ColumnLayout{
                    spacing: 5
                    RibbonSwitchButton{
                        id: btn_with_color_and_grabberText
                        text: "Button"
                        grabberCheckedColor: customColors.checked ? "red" : RibbonTheme.palette.switchFill
                    }
                    RibbonSwitchButton{
                        text: "Button"
                        textOnLeft: true
                        grabberCheckedColor: customColors.checked ? "orange" : RibbonTheme.palette.switchFill
                        checked: true
                    }
                    RibbonSwitchButton{
                        grabberCheckedColor: customColors.checked ? "blue" : RibbonTheme.palette.switchFill
                    }
                }
                ColumnLayout{
                    spacing: 5
                    RibbonSwitchButton{
                        text: "Button"
                        showGrabberText: false
                        grabberCheckedColor: customColors.checked ? "green" : RibbonTheme.palette.switchFill
                    }
                    RibbonSwitchButton{
                        text: "Button"
                        showGrabberText: false
                        textOnLeft: true
                        grabberCheckedColor: customColors.checked ? "indigo" : RibbonTheme.palette.switchFill
                        checked: true
                    }
                    RibbonSwitchButton{
                        showGrabberText: false
                        grabberCheckedColor: customColors.checked ? "yellow" : RibbonTheme.palette.switchFill
                        checked: true
                    }
                }
            }
        }
        RibbonTabGroup{
            width: checkbox_layout.width + 30
            text: qsTr("CheckBox")
            showOpenExternal: true
            property alias checkBoxLayout: checkbox_layout
            RowLayout{
                id: checkbox_layout
                anchors.centerIn: parent
                height: parent.height
                spacing: 0
                ColumnLayout{
                    spacing: 10
                    RibbonCheckBox{
                        text: "CheckBox"
                        iconFilledBgColor: customColors.checked ? "blue" : RibbonTheme.palette.checkFill
                        iconColor: customColors.checked ? "white" : RibbonTheme.palette.onCheckFill
                        checked: true
                    }
                    RibbonCheckBox{
                        text: "CheckBox"
                        textOnLeft: true
                        iconFilledBgColor: customColors.checked ? "red" : RibbonTheme.palette.checkFill
                        iconColor: customColors.checked ? "white" : RibbonTheme.palette.onCheckFill
                    }
                    RowLayout{
                        spacing: 30
                        RibbonCheckBox{
                            iconFilledBgColor: customColors.checked ? "orange" : RibbonTheme.palette.checkFill
                            iconColor: customColors.checked ? "white" : RibbonTheme.palette.onCheckFill
                            tipText: "CheckBox"
                            showTooltip: true
                            checked: true
                        }
                        RibbonCheckBox{
                            iconFilledBgColor: customColors.checked ? "purple" : RibbonTheme.palette.checkFill
                            iconColor: customColors.checked ? "white" : RibbonTheme.palette.onCheckFill
                        }
                    }
                }
            }
        }
        RibbonTabGroup{
            width: button_layout.width + 30
            text: qsTr("Button")
            showOpenExternal: true
            property alias buttonLayout: button_layout
            property alias btnWithoutBgAndLabel: btn_without_bg_and_label
            RowLayout{
                id: button_layout
                anchors.centerIn: parent
                height: parent.height
                spacing: 1
                ColumnLayout{
                    spacing: 10
                    RibbonButton{
                        text:"Button"
                        iconSource: RibbonIcons.Accessibility
                        checkable: true
                    }
                    RibbonButton{
                        text:"Button"
                    }
                    RibbonButton{
                        text:"Button"
                        showTooltip: false
                    }
                }
                ColumnLayout{
                    spacing: 10
                    RibbonButton{
                        text:"Button"
                        showBg:false
                        iconSource: RibbonIcons.Beaker
                        checkable: true
                    }
                    RibbonButton{
                        text:"Button"
                        showBg:false
                    }
                    RibbonButton{
                        text:"Button"
                        showBg:false
                        showTooltip: false
                    }
                }
                ColumnLayout{
                    spacing: 10
                    RibbonButton{
                        id: btn_without_bg_and_label
                        showBg:false
                        iconSource: RibbonIcons.Badge
                        iconSourceFilled: RibbonIcons_Filled.Badge
                        checkable: true
                        tipText: "Button"
                    }
                    RibbonButton{
                        showBg:false
                        iconSource: RibbonIcons.Clock
                        iconSourceFilled: RibbonIcons_Filled.Clock
                        tipText: "Button"
                    }
                    RibbonButton{
                        showBg:false
                        iconSource: RibbonIcons.Board
                        iconSourceFilled: RibbonIcons_Filled.Board
                        checkable: true
                        tipText: "Button"
                        showTooltip: false
                    }
                }
            }
        }
        RibbonTabGroup{
            width: pushbutton_layout.width + 30
            text: qsTr("Push Button")
            property alias pushButtonLayout: pushbutton_layout
            RowLayout{
                id: pushbutton_layout
                anchors.centerIn: parent
                height: parent.height
                spacing: 10
                RibbonPushButton{
                    text: qsTr("No Menu")
                    iconSource: RibbonIcons.AttachText
                    iconSourceFilled: RibbonIcons_Filled.AttachText
                }
                RibbonPushButton{
                    id: push_btn_with_menu
                    text: qsTr("Menu")
                    iconSource: RibbonIcons.MeetNow
                    iconSourceFilled: RibbonIcons_Filled.MeetNow
                    Action{
                        text: "Test Item 1"
                    }
                    RibbonMenuSeparator{}
                    Action{
                        text: "Test Item 2"
                        enabled: false
                    }
                }
                RibbonPushButton{
                    text: qsTr("No Menu")
                    iconSource: Qt.resolvedUrl(tab_bar.heartImage).toString()
                    iconSize: height-5
                }
                RibbonPushButton{
                    text: qsTr("Menu")
                    iconSource: RibbonIcons.Search
                    iconSourceFilled: RibbonIcons_Filled.Search
                    Action{
                        text: "Test Item 3"
                    }
                    RibbonMenuSeparator{}
                    Action{
                        text: "Test Item 4"
                        enabled: false
                    }
                }
            }
        }
        RibbonTabGroup{
            width: radiobtn_layout.width + 30
            text: qsTr("Radio Button")
            ColumnLayout{
                id: radiobtn_layout
                anchors.centerIn: parent
                height: parent.height
                RibbonRadioButton{
                    text: "Item A"
                }
                RibbonRadioButton{
                    text: "Item B"
                }
                RibbonRadioButton{
                    text: "Item C"
                }
            }
        }
    }
    RibbonTabPage{
        id: input_page
        // Give the first visible page priority. Explicit navigation always wins,
        // and after the first load the usual adjacent-page policy resumes.
        property bool preloadReady: false
        needActive: SwipeView.isCurrentItem || SwipeView.isPreviousItem
                    || (preloadReady && SwipeView.isNextItem)
        title: qsTr("Input")
        property var lineEditLayout
        property var lineEditWithIcon

        onContainerItemUpdated: {
            lineEditLayout = getItem(0).lineEditLayout
            lineEditWithIcon = getItem(0).lineEditWithIcon
        }

        RibbonTabGroup{
            width: lineedit_layout.width + 22
            text: qsTr("Line Edit")
            property alias lineEditLayout: lineedit_layout
            property alias lineEditWithIcon: lineedit_with_icon
            RowLayout{
                id: lineedit_layout
                anchors.centerIn: parent
                height: parent.height
                spacing: 10
                ColumnLayout{
                    spacing: 10
                    Layout.fillHeight: true
                    RibbonLineEdit{
                    }
                    RibbonLineEdit{
                        showClearBtn:false
                    }
                }
                ColumnLayout{
                    spacing: 10
                    Layout.fillHeight: true
                    RibbonLineEdit{
                        id: lineedit_with_icon
                        objectName: "galleryInput"
                        iconSource:RibbonIcons.Search
                    }
                    RibbonLineEdit{
                        iconSource:RibbonIcons.Keyboard
                        showClearBtn:false
                    }
                }
            }
        }
        RibbonTabGroup {
            width: 160
            text: qsTr("Pickers")
            ColumnLayout {
                anchors.centerIn: parent
                spacing: 6
                RibbonButton {
                    objectName: "galleryOpenSwatches"
                    Layout.fillWidth: true
                    text: qsTr("Theme Swatches")
                    iconSource: RibbonIcons.ColorFill
                    onClicked: tab_bar.openPicker("swatch")
                }
                RibbonButton {
                    objectName: "galleryOpenColor"
                    Layout.fillWidth: true
                    text: qsTr("Color Picker")
                    iconSource: RibbonIcons.Color
                    onClicked: tab_bar.openPicker("color")
                }
                RibbonButton {
                    objectName: "galleryOpenDate"
                    Layout.fillWidth: true
                    text: qsTr("Date Picker")
                    iconSource: RibbonIcons.Calendar
                    onClicked: tab_bar.openPicker("date")
                }
            }
        }
        RibbonTabGroup{
            width: textedit_layout.width + 22
            text: qsTr("Text Edit")
            RowLayout{
                id: textedit_layout
                anchors.centerIn: parent
                height: parent.height
                spacing: 10
                ColumnLayout{
                    spacing: 30
                    Layout.fillHeight: true
                    RibbonTextEdit{
                        maxHeight: 50
                    }
                    RibbonTextEdit{
                        maxHeight: 30
                        showClearBtn:false
                    }
                }
                ColumnLayout{
                    spacing: 30
                    Layout.fillHeight: true
                    RibbonTextEdit{
                        maxHeight: 50
                        iconSource:RibbonIcons.Search
                    }
                    RibbonTextEdit{
                        maxHeight: 30
                        iconSource:RibbonIcons.Keyboard
                        showClearBtn:false
                    }
                }
            }
        }
        RibbonTabGroup{
            width: combobox_layout.width + 22
            text: qsTr("Combo Box")
            RowLayout{
                id: combobox_layout
                anchors.centerIn: parent
                height: parent.height
                spacing: 10
                ColumnLayout{
                    spacing: 10
                    Layout.fillHeight: true
                    RibbonComboBox{
                        model: ListModel {
                            ListElement { text: "Test Item 1" }
                            ListElement { text: "Test Item 2" }
                            ListElement { text: "Test Item 3" }
                        }
                    }
                    RibbonComboBox{
                        editable: true
                        model: ListModel {
                            id: model
                            ListElement { text: "Test Item 1" }
                            ListElement { text: "Test Item 2" }
                            ListElement { text: "Test Item 3" }
                        }
                        onAccepted: {
                            if (find(editText) === -1 && editText)
                                model.append({text: editText})
                        }
                    }
                }
                ColumnLayout{
                    spacing: 10
                    Layout.fillHeight: true
                    RibbonComboBox{
                        model: ListModel {
                            ListElement { text: "Test Item 1" }
                            ListElement { text: "Test Item 2" }
                            ListElement { text: "Test Item 3" }
                        }
                        iconSource: RibbonIcons.Beaker
                    }
                    RibbonComboBox{
                        editable: true
                        model: ListModel {
                            id: model_1
                            ListElement { text: "Test Item 1" }
                            ListElement { text: "Test Item 2" }
                            ListElement { text: "Test Item 3" }
                        }
                        iconSource: RibbonIcons.Calendar
                        onAccepted: {
                            if (find(editText) === -1 && editText)
                                model_1.append({text: editText})
                        }
                    }
                }
            }
        }
        RibbonTabGroup{
            width: spinbox_layout.width + 30
            text: qsTr("Spin Box")
            showBorder: false
            RowLayout{
                id: spinbox_layout
                anchors.centerIn: parent
                height: parent.height
                spacing: 10
                ColumnLayout{
                    spacing: 10
                    Layout.fillHeight: true
                    RibbonSpinBox{
                        width: 100
                    }
                    RibbonSpinBox{
                        id: spinbox
                        width: 80
                        iconSource: RibbonIcons.DataPie
                        validator: DoubleValidator {
                            bottom: Math.min(spinbox.from, spinbox.to)
                            top:  Math.max(spinbox.from, spinbox.to)
                            decimals: 2
                            notation: DoubleValidator.StandardNotation
                        }
                        textFromValue: function(value, locale) {
                            return Number(value / 100).toLocaleString(locale, 'f', 2)
                        }
                        valueFromText: function(text, locale) {
                            return Math.round(Number.fromLocaleString(locale, text) * 100)
                        }
                    }
                }
            }
        }
    }
    RibbonTabPage{
        id: progress_page
        // The adjacent page contains 22 progress controls. Skip speculative
        // creation during a quick return to Basic, but keep the slide intact.
        preloadDelay: 250
        title: qsTr("Progress")
        property var progressbarSlider
        onContainerItemUpdated:{
            progress_page.progressbarSlider = getItem(0).progressbarSlider
        }
        RibbonTabGroup{
            width: progressbar_slider.width + 30
            property var progressbarSlider: progressbar_slider
            RibbonSlider{
                id: progressbar_slider
                objectName: "galleryProgressSlider"
                anchors.centerIn: parent
                slideWidth: 40
                horizontal: false
                showButton: false
                value: 40
            }
        }
        RibbonTabGroup{
            width: progressbar_layout.width + 30
            text: qsTr("ProgressBar")
            RowLayout{
                id: progressbar_layout
                anchors.centerIn: parent
                height: parent.height
                spacing: 10
                ColumnLayout{
                    RibbonProgressBar{
                        staticPreview: progress_page.designCanvas
                        objectName: "galleryProgressBar"
                        barWidth: 100
                        value: progress_page.progressbarSlider ? progress_page.progressbarSlider.value / 100 : 0
                        textLabelPosition: RibbonProgressBar.LabelPosition.Top
                    }
                    RibbonProgressBar{
                        staticPreview: progress_page.designCanvas
                        barWidth: 100
                        value: progress_page.progressbarSlider ? progress_page.progressbarSlider.value / 100 : 0
                        textLabelPosition: RibbonProgressBar.LabelPosition.Left
                    }
                    RibbonProgressBar{
                        staticPreview: progress_page.designCanvas
                        barWidth: 100
                        value: progress_page.progressbarSlider ? progress_page.progressbarSlider.value / 100 : 0
                        textLabelPosition: RibbonProgressBar.LabelPosition.Right
                    }
                    RibbonProgressBar{
                        staticPreview: progress_page.designCanvas
                        barWidth: 100
                        value: progress_page.progressbarSlider ? progress_page.progressbarSlider.value / 100 : 0
                        textLabelPosition: RibbonProgressBar.LabelPosition.Bottom
                    }
                }
                ColumnLayout{
                    RibbonProgressBar{
                        staticPreview: progress_page.designCanvas
                        barWidth: 100
                        indeterminate: progress_page.animationsActive && !tab_bar.folded
                        textLabelPosition: RibbonProgressBar.LabelPosition.Top
                    }
                    RibbonProgressBar{
                        staticPreview: progress_page.designCanvas
                        barWidth: 100
                        indeterminate: progress_page.animationsActive && !tab_bar.folded
                        textLabelPosition: RibbonProgressBar.LabelPosition.Left
                    }
                    RibbonProgressBar{
                        staticPreview: progress_page.designCanvas
                        barWidth: 100
                        indeterminate: progress_page.animationsActive && !tab_bar.folded
                        textLabelPosition: RibbonProgressBar.LabelPosition.Right
                    }
                    RibbonProgressBar{
                        staticPreview: progress_page.designCanvas
                        barWidth: 100
                        indeterminate: progress_page.animationsActive && !tab_bar.folded
                        textLabelPosition: RibbonProgressBar.LabelPosition.Bottom
                    }
                }
                ColumnLayout{
                    RibbonProgressBar{
                        staticPreview: progress_page.designCanvas
                        barWidth: 100
                        indeterminate: progress_page.animationsActive && !tab_bar.folded
                        showText: false
                    }
                    RibbonProgressBar{
                        staticPreview: progress_page.designCanvas
                        barWidth: 100
                        indeterminate: false
                        showText: false
                        value: progress_page.progressbarSlider ? progress_page.progressbarSlider.value / 100 : 0
                    }
                }
            }
        }
        RibbonTabGroup{
            width: progressring_layout.width + 30
            text: qsTr("ProgressRing")
            RowLayout{
                id: progressring_layout
                anchors.centerIn: parent
                height: parent.height
                spacing: 10
                RowLayout{
                    RibbonProgressRing{
                        staticPreview: progress_page.designCanvas
                        objectName: "galleryProgressRing"
                        barWidth: 30
                        value: progress_page.progressbarSlider ? progress_page.progressbarSlider.value / 100 : 0
                        textLabelPosition: RibbonProgressBar.LabelPosition.Top
                    }
                    RibbonProgressRing{
                        staticPreview: progress_page.designCanvas
                        barWidth: 30
                        value: progress_page.progressbarSlider ? progress_page.progressbarSlider.value / 100 : 0
                        textLabelPosition: RibbonProgressBar.LabelPosition.Left
                    }
                    RibbonProgressRing{
                        staticPreview: progress_page.designCanvas
                        barWidth: 30
                        value: progress_page.progressbarSlider ? progress_page.progressbarSlider.value / 100 : 0
                        textLabelPosition: RibbonProgressBar.LabelPosition.Right
                    }
                    RibbonProgressRing{
                        staticPreview: progress_page.designCanvas
                        barWidth: 30
                        value: progress_page.progressbarSlider ? progress_page.progressbarSlider.value / 100 : 0
                        textLabelPosition: RibbonProgressBar.LabelPosition.Bottom
                    }
                    RibbonProgressRing{
                        staticPreview: progress_page.designCanvas
                        value: progress_page.progressbarSlider ? progress_page.progressbarSlider.value / 100 : 0
                        centerInTextLabel: true
                    }
                }
                RowLayout{
                    RibbonProgressRing{
                        staticPreview: progress_page.designCanvas
                        barWidth: 30
                        indeterminate: progress_page.animationsActive && !tab_bar.folded
                        textLabelPosition: RibbonProgressBar.LabelPosition.Top
                    }
                    RibbonProgressRing{
                        staticPreview: progress_page.designCanvas
                        barWidth: 30
                        indeterminate: progress_page.animationsActive && !tab_bar.folded
                        textLabelPosition: RibbonProgressBar.LabelPosition.Left
                    }
                    RibbonProgressRing{
                        staticPreview: progress_page.designCanvas
                        barWidth: 30
                        indeterminate: progress_page.animationsActive && !tab_bar.folded
                        textLabelPosition: RibbonProgressBar.LabelPosition.Right
                    }
                    RibbonProgressRing{
                        staticPreview: progress_page.designCanvas
                        barWidth: 30
                        indeterminate: progress_page.animationsActive && !tab_bar.folded
                        textLabelPosition: RibbonProgressBar.LabelPosition.Bottom
                    }
                    RibbonProgressRing{
                        staticPreview: progress_page.designCanvas
                        indeterminate: progress_page.animationsActive && !tab_bar.folded
                        centerInTextLabel: true
                    }
                }
                ColumnLayout{
                    RibbonProgressRing{
                        staticPreview: progress_page.designCanvas
                        barWidth: 30
                        indeterminate: progress_page.animationsActive && !tab_bar.folded
                        showText: false
                    }
                    RibbonProgressRing{
                        staticPreview: progress_page.designCanvas
                        barWidth: 30
                        indeterminate: false
                        showText: false
                        value: progress_page.progressbarSlider ? progress_page.progressbarSlider.value / 100 : 0
                    }
                }
            }
        }
    }
    RibbonTabPage{
        id: indicator_page
        title: qsTr("Indicator")
        RibbonTabGroup{
            text: qsTr("BusyRing")
            width: busyring_layout.width + 30
            RowLayout{
                id: busyring_layout
                anchors.centerIn: parent
                height: parent.height
                RibbonBusyRing{
                    staticPreview: indicator_page.designCanvas
                    running: indicator_page.animationsActive && !tab_bar.folded
                }
                RibbonBusyRing{
                    staticPreview: indicator_page.designCanvas
                    running: indicator_page.animationsActive && !tab_bar.folded
                    clockwise: false
                }
            }
        }
        RibbonTabGroup{
            text: qsTr("BusyBar")
            width: busybar_layout.width + 30
            ColumnLayout{
                id: busybar_layout
                anchors.centerIn: parent
                height: parent.height
                RibbonBusyBar{
                    staticPreview: indicator_page.designCanvas
                    running: indicator_page.animationsActive && !tab_bar.folded
                    barWidth: 100
                }
                RibbonBusyBar{
                    staticPreview: indicator_page.designCanvas
                    running: indicator_page.animationsActive && !tab_bar.folded
                    reversed: true
                    barWidth: 100
                }
            }
        }
        RibbonTabGroup{
            text: qsTr("PageIndicator")
            width: pageindicator_layout.width + 30
            ColumnLayout{
                id: pageindicator_layout
                anchors.centerIn: parent
                height: parent.height
                RibbonPageIndicator{
                    objectName: "galleryPagination"
                    count: 100
                    showPagination: true
                    Layout.alignment: Qt.AlignHCenter
                }
                RibbonPageIndicator{
                    count: 10
                    showPagination: false
                    Layout.alignment: Qt.AlignHCenter
                }
            }
        }
    }
    RibbonTabPage{
        title: qsTr("Views")
        RibbonTabGroup{
            width: message_list_view_layout.width + 30
            text: qsTr("MessageListView")
            RowLayout{
                id: message_list_view_layout
                anchors.centerIn: parent
                height: parent.height
                spacing: 10
                RibbonButton{
                    objectName: "galleryOpenMessages"
                    text: qsTr('Open Message List View')
                    iconSource: RibbonIcons.Open
                    onClicked: {
                        if (tab_bar.viewPopup)
                            tab_bar.viewPopup.showContent(Qt.resolvedUrl("RibbonMessageListViewExample.qml"))
                    }
                }
            }
        }
        RibbonTabGroup{
            width: table_view_layout.width + 30
            text: qsTr("TableView")
            RowLayout{
                id: table_view_layout
                anchors.centerIn: parent
                height: parent.height
                spacing: 10
                RibbonButton{
                    objectName: "galleryOpenTable"
                    text: qsTr('Open Table View')
                    iconSource: RibbonIcons.Open
                    onClicked: {
                        if (tab_bar.viewPopup)
                            tab_bar.viewPopup.showContent(Qt.resolvedUrl("RibbonTableViewExample.qml"),
                                                          { notifications: tab_bar.notifications })
                    }
                }
            }
        }
    }
    RibbonTabPage{
        title: qsTr("Others")
        RibbonTabGroup{
            width: text_layout.width + 30
            text: qsTr("Text")
            RowLayout{
                id: text_layout
                anchors.centerIn: parent
                height: parent.height
                spacing: 10
                ColumnLayout{
                    spacing: 10
                    Layout.fillHeight: true
                    RibbonText{
                        font.pixelSize: 13
                        text: "Test Text"
                    }
                    RibbonText{
                        font.pixelSize: 13
                        text: "Test Text (Read Only)"
                        viewOnly: true
                    }
                }
            }
        }
        RibbonTabGroup{
            width: menu_layout.width + 30
            text: qsTr("Menu")
            RowLayout{
                id: menu_layout
                anchors.centerIn: parent
                height: parent.height
                spacing: 10
                RibbonButton{
                    id: openMenu
                    objectName: "galleryOpenMenu"
                    text: qsTr("Open Menu")
                    iconSource: RibbonIcons.Open
                    onClicked: sampleMenu.open()

                    RibbonMenu {
                        id: sampleMenu
                        y: openMenu.height
                        RibbonMenuItem { text: qsTr("Test Item 1") }
                        RibbonMenuSeparator {}
                        RibbonMenuItem { text: qsTr("Test Item 2") }
                    }
                }
            }
        }
        RibbonTabGroup{
            width: popup_layout.width + 30
            text: qsTr("Popup")
            RowLayout{
                id: popup_layout
                anchors.centerIn: parent
                height: parent.height
                spacing: 10
                ColumnLayout{
                    spacing: 10
                    Layout.fillHeight: true
                    RibbonButton{
                        text: qsTr("Open Popup")
                        iconSource: RibbonIcons.Open
                        onClicked: popup.open()
                    }
                    RibbonButton{
                        text: qsTr("Open Popup Dialog (Double Choices)")
                        iconSource: RibbonIcons.Open
                        onClicked: {
                            dialog.buttonFlags = RibbonPopupDialogType.NegativeButton | RibbonPopupDialogType.PositiveButton
                            dialog.open()
                        }
                    }
                    RibbonButton{
                        objectName: "galleryOpenDialog"
                        text: qsTr("Open Popup Dialog (Triple Choices)")
                        iconSource: RibbonIcons.Open
                        onClicked: {
                            dialog.buttonFlags = RibbonPopupDialogType.NegativeButton | RibbonPopupDialogType.PositiveButton | RibbonPopupDialogType.NeutralButton
                            dialog.open()
                        }
                    }
                }
                RibbonPopup{
                    id: popup
                    height: 200
                    width: height
                    target: tab_bar.popupTarget
                    blurEnabled: !!target
                    targetRect: target ? Qt.rect(target.x + x, target.y + y, width, height) : Qt.rect(0, 0, 0, 0)
                }
                RibbonPopupDialog{
                    id: dialog
                    target: tab_bar.popupTarget
                    blurEnabled: !!target
                    targetRect: target ? Qt.rect(target.x + x, target.y + y, width, height) : Qt.rect(0, 0, 0, 0)
                }
            }
        }
        RibbonTabGroup{
            width: messagebar_layout.width + 30
            text: qsTr("MessageBar")
            ColumnLayout{
                id: messagebar_layout
                anchors.centerIn: parent
                height: parent.height
                spacing: 10
                RibbonButton{
                    objectName: "galleryGenerateMessage"
                    text: qsTr("Generate One Message")
                    iconSource: RibbonIcons.Add
                    onClicked: {
                        if (tab_bar.notifications)
                            tab_bar.notifications.showMessage(Math.floor(Math.random()*6), "test"+Math.floor(Math.random()*6))
                    }
                }
                RibbonButton{
                    objectName: "galleryClearMessages"
                    text: qsTr("Clear All Messages")
                    iconSource: RibbonIcons.DismissCircle
                    onClicked: {
                        if (tab_bar.notifications)
                            tab_bar.notifications.clearMessages()
                    }
                }
            }
        }
    }
}
