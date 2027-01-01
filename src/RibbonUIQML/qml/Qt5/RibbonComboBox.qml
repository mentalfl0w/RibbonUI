import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Window 2.15
import QtQuick.Layouts 1.11
import RibbonUIQML 1.3

ComboBox {
    id: control
    property bool isDarkMode: RibbonTheme.isDarkMode
    readonly property var ribbonColors: isDarkMode ? RibbonTheme.darkPalette : RibbonTheme.lightPalette
    property int iconSource
    property int componentWidth: 150
    property int componentHeight:20
    property string placeholderText: "Please Choose:"
    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset,
                            implicitContentWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset,
                             implicitContentHeight + topPadding + bottomPadding,
                             implicitIndicatorHeight + topPadding + bottomPadding)

    leftPadding: padding + (!control.mirrored || !indicator || !indicator.visible ? 0 : indicator.width + spacing)
    rightPadding: padding + (control.mirrored || !indicator || !indicator.visible ? 0 : indicator.width + spacing)
    font.pixelSize: 13

    hoverEnabled: true
    opacity: enabled ? 1 : 0.3

    delegate: ItemDelegate {
        id: item
        padding: 6
        width: ListView.view.width
        text: control.textRole ? (Array.isArray(control.model) ? modelData[control.textRole] : model[control.textRole]) : modelData
        palette.text: control.palette.text
        palette.highlightedText: control.palette.highlightedText
        highlighted: control.highlightedIndex === index
        hoverEnabled: control.hoverEnabled
        readonly property bool showHighlight: down || highlighted || visualFocus
        contentItem: RibbonText{
            id:label
            viewOnly: true
            text: item.text
            font.pixelSize: control.font.pixelSize
            font.weight: control.currentIndex === index ? Font.DemiBold : Font.Normal
            color: item.showHighlight ? "white" : control.ribbonColors.ink
        }
        background: Rectangle{
            implicitWidth: item.width - 10
            implicitHeight: label.contentHeight + 14
            color: control.ribbonColors.menuHighlight
            visible: item.showHighlight
            radius: RibbonTheme.metrics.fieldRadius
        }
    }

    indicator: RibbonIcon{
        x: control.mirrored ? control.padding : control.width - width - control.padding
        y: control.topPadding + (control.availableHeight - height) / 2
        padding: 5
        iconSize: 15
        iconSource: RibbonIcons.ChevronDown
        rotation: control.down ? 180 : 0
        color: control.ribbonColors.ink

        Behavior on rotation {
            NumberAnimation{
                duration: 100
                easing.type: Easing.OutSine
            }
        }
        Behavior on color {
            ColorAnimation {
                duration: 60
                easing.type: Easing.OutSine
            }
        }
    }

    contentItem: RibbonLineEdit {
        isDarkMode: control.isDarkMode
        id: edit
        leftPadding: (!control.mirrored ? 12 : control.editable && activeFocus ? 3 : 1) + (icon.visible ? icon.contentWidth + padding*2 : 0)
        rightPadding: (control.mirrored ? 12 : control.editable && activeFocus ? 3 : 1) + (clearBtn.visible ? clearBtn.width + padding*2 : 0)
        topPadding: 6 - control.padding
        bottomPadding: 6 - control.padding

        text: control.editable ? control.editText : control.displayText

        enabled: control.editable
        autoScroll: control.editable
        readOnly: control.down
        inputMethodHints: control.inputMethodHints
        validator: control.validator
        selectByMouse: control.selectTextByMouse
        placeholderText: control.placeholderText

        opacity: 1

        font: control.font
        color: control.ribbonColors.ink
        selectionColor: control.ribbonColors.selection
        selectedTextColor: control.ribbonColors.ink
        verticalAlignment: Text.AlignVCenter

        iconSource: control.iconSource

        onCommit: {
            accepted()
        }

        background: Rectangle{
            visible: control.enabled && control.editable && !control.flat
            radius: RibbonTheme.metrics.fieldRadius
            implicitHeight: control.componentHeight
            implicitWidth: control.componentWidth-10
            color: "transparent"
            Behavior on color {
                ColorAnimation {
                    duration: 60
                    easing.type: Easing.OutSine
                }
            }
        }
    }

    background: Rectangle {
        implicitWidth: control.componentWidth
        implicitHeight: control.componentHeight
        radius: RibbonTheme.metrics.fieldRadius
        color: control.down ? (control.isDarkMode ? "#858585" : "#C9CACA")
                            : control.hovered ? (control.isDarkMode ? "#5A5B5A" : "#E4E4E4")
                                              : control.ribbonColors.field
        RibbonRectangle{
            color: control.ribbonColors.field
            anchors.verticalCenter: parent.verticalCenter
            anchors.left: control.mirrored ? undefined : parent.left
            anchors.right: control.mirrored ? parent.right : undefined
            anchors.margins: parent.border.width
            clipToRadius: false
            radius: Math.max(0, parent.radius - parent.border.width)
            topLeftRadius: control.mirrored ? 0 : radius
            bottomLeftRadius: topLeftRadius
            topRightRadius: control.mirrored ? radius : 0
            bottomRightRadius: topRightRadius
            width: parent.width - parent.border.width * 2 - indicator.width
            height: parent.height - parent.border.width * 2
        }

        border.color: control.activeFocus || edit.activeFocus || control.down ? control.ribbonColors.fieldFocus
                      : control.hovered ? control.ribbonColors.mark : control.ribbonColors.fieldStroke
        Behavior on border.color { ColorAnimation { duration: 65 } }
        border.width: 1
        visible: !control.flat || control.down || control.visualFocus || control.hovered
    }

    popup: Popup {
        id: pop
        y: control.height
        width: control.width
        height: origin_height
        property int origin_height: Math.min(contentItem.implicitHeight + topInset + topPadding + bottomPadding + bottomInset, control.Window.height - topMargin - bottomMargin)
        topMargin: 6
        bottomMargin: 6

        padding:5
        topPadding: 7
        bottomPadding: 7

        contentItem: ListView {
            clip: true
            implicitHeight: contentHeight
            model: control.delegateModel
            currentIndex: control.highlightedIndex
            highlightMoveDuration: 0
            ScrollBar.vertical: RibbonScrollBar { }
        }

        background: RibbonBlur{
            enableEffect: false
            clipToRadius: false
            radius: RibbonTheme.metrics.controlRadius
            maskOpacity: 1
            maskBorderColor: control.ribbonColors.classicBorder
            maskColor: RibbonTheme.modernStyle ? control.ribbonColors.blurTint : control.ribbonColors.classicBlurTint
            maskBorderWidth: 1
        }

        enter: Transition {
            NumberAnimation {
                properties: "height"
                from:0
                to: pop.origin_height
                duration: 100
                easing.type: Easing.OutSine
            }
            NumberAnimation {
                property: "opacity"
                duration: 100
                from:0
                to:1
                easing.type: Easing.OutSine
            }
        }
        exit:Transition {
            NumberAnimation {
                properties: "height"
                from: pop.origin_height
                to:0
                duration: 100
                easing.type: Easing.OutSine
            }
            NumberAnimation {
                property: "opacity"
                duration: 100
                from:1
                to:0
                easing.type: Easing.OutSine
            }
        }
    }
}
