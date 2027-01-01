import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.11
import RibbonUI 1.3

SpinBox {
    id: control
    property bool isDarkMode: RibbonTheme.isDarkMode
    readonly property var ribbonColors: isDarkMode ? RibbonTheme.darkPalette : RibbonTheme.lightPalette
    property int iconSource

    font.pixelSize: 13

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset,
                            90 /* minimum */ )
    implicitHeight: Math.max(implicitBackgroundHeight, up.implicitIndicatorHeight + down.implicitIndicatorHeight)
                    + topInset + bottomInset

    spacing: 2
    hoverEnabled: true
    rightInset: 0

    leftPadding: 0
    topPadding: 0
    rightPadding: up.implicitIndicatorWidth + 2
    bottomPadding: 0


    validator: IntValidator {
        locale: control.locale.name
        bottom: Math.min(control.from, control.to)
        top: Math.max(control.from, control.to)
    }

    contentItem: RibbonLineEdit {
        isDarkMode: control.isDarkMode
        text: control.displayText
        font: control.font
        color: control.ribbonColors.ink
        selectionColor: control.ribbonColors.selection
        selectedTextColor: control.ribbonColors.ink
        horizontalAlignment: Qt.AlignLeft
        verticalAlignment: Qt.AlignVCenter
        iconSource: control.iconSource
        icon.iconSize: 16

        topPadding: 2
        bottomPadding: 2
        leftPadding: icon.visible ? icon.contentWidth + padding*2 : 10
        rightPadding: clearBtn.visible ? clearBtn.width + padding * 2 : 3
        background: Item {}

        showClearBtn: control.editable
        readOnly: !control.editable
        validator: control.validator
        inputMethodHints: control.inputMethodHints
    }

    // SpinBox owns the two hit targets, keyboard step and auto-repeat.
    up.indicator: Rectangle {
        z: 1
        implicitWidth: 18
        implicitHeight: 10
        width: implicitWidth
        height: Math.max(0, Math.floor(control.height / 2) - 1)
        x: control.width - width - 1
        y: 1
        radius: Math.min(RibbonTheme.metrics.splitRadius, height / 2)
        color: !enabled ? "transparent" : control.up.pressed ? control.ribbonColors.flatPressed
                        : control.up.hovered ? control.ribbonColors.flatHover : "transparent"
        RibbonIcon {
            anchors.centerIn: parent
            iconSource: RibbonIcons.ChevronUp
            iconSize: 10
            color: parent.enabled ? control.ribbonColors.ink : control.ribbonColors.disabled
        }
    }

    down.indicator: Rectangle {
        z: 1
        implicitWidth: 18
        implicitHeight: 10
        width: implicitWidth
        height: Math.max(0, control.height - y - 1)
        x: control.width - width - 1
        y: Math.floor(control.height / 2)
        radius: Math.min(RibbonTheme.metrics.splitRadius, height / 2)
        color: !enabled ? "transparent" : control.down.pressed ? control.ribbonColors.flatPressed
                        : control.down.hovered ? control.ribbonColors.flatHover : "transparent"
        RibbonIcon {
            anchors.centerIn: parent
            iconSource: RibbonIcons.ChevronDown
            iconSize: 10
            color: parent.enabled ? control.ribbonColors.ink : control.ribbonColors.disabled
        }
    }

    background: Rectangle {
        radius: RibbonTheme.metrics.fieldRadius
        color: control.ribbonColors.field
        border.width: 1
        border.color: control.activeFocus ? control.ribbonColors.fieldFocus
                      : control.hovered ? control.ribbonColors.mark : control.ribbonColors.fieldStroke
        implicitWidth: 80
        implicitHeight: 25
    }
}
