import QtQuick 2.15
import QtQuick.Controls 2.15
import RibbonUIQML 1.3

Item {
    id: control
    height: horizontal ? container.implicitHeight : container.implicitWidth
    width: horizontal ? container.implicitWidth
                      : showButton ? Math.max(container.implicitHeight, subtract_button.width, add_button.width)
                                   : container.implicitHeight

    property bool showTooltip: true
    property bool showFilledColor: true
    property bool showButton: true
    property bool horizontal: true
    property int slideWidth: 150
    property int slideHeight: 4
    property alias value: slide.value
    property bool isDarkMode: RibbonTheme.isDarkMode
    readonly property var ribbonColors: isDarkMode ? RibbonTheme.darkPalette : RibbonTheme.lightPalette

    Item {
        id: container
        anchors.centerIn: parent
        implicitHeight: slide.implicitHeight
        implicitWidth: slide.implicitWidth + add_button.width + subtract_button.width
        rotation: control.horizontal ? 0 : -90

        RibbonButton {
            id: add_button
            anchors.right: parent.right
            anchors.verticalCenter: parent.verticalCenter
            height: parent.height - 3
            iconSource: RibbonIcons.Add
            iconSourceFilled: RibbonIcons_Filled.Add
            showBg: false
            showTooltip: false
            showHoveredBg: false
            isDarkMode: control.isDarkMode
            rotation: control.horizontal ? 0 : 90
            visible: control.showButton
            enabled: slide.value < slide.to
            hoverEnabled: true
            textColorReverse: false
            textColor: hovered || down ? control.ribbonColors.accent : control.ribbonColors.ink
            opacity: enabled ? 1 : 0.2
            scale: down ? 0.92 : 1
            onClicked: {
                slide.increase()
                if (control.showTooltip)
                    tooltip.show(String(slide.value), 1000)
            }
        }

        RibbonButton {
            id: subtract_button
            anchors.left: parent.left
            anchors.verticalCenter: parent.verticalCenter
            height: parent.height - 3
            iconSource: RibbonIcons.Subtract
            iconSourceFilled: RibbonIcons_Filled.Subtract
            showBg: false
            showTooltip: false
            showHoveredBg: false
            isDarkMode: control.isDarkMode
            rotation: control.horizontal ? 0 : 90
            visible: control.showButton
            enabled: slide.value > slide.from
            hoverEnabled: true
            textColorReverse: false
            textColor: hovered || down ? control.ribbonColors.accent : control.ribbonColors.ink
            opacity: enabled ? 1 : 0.2
            scale: down ? 0.92 : 1
            onClicked: {
                slide.decrease()
                if (control.showTooltip)
                    tooltip.show(String(slide.value), 1000)
            }
        }

        // The container handles vertical orientation. Keep all positions in slider coordinates.
        Slider {
            id: slide
            to: 100
            stepSize: 1
            hoverEnabled: true
            anchors {
                left: control.showButton ? subtract_button.right : parent.left
                right: control.showButton ? add_button.left : parent.right
                leftMargin: -5
                rightMargin: -5
                verticalCenter: parent.verticalCenter
            }
            implicitWidth: Math.max(implicitBackgroundWidth, implicitHandleWidth) + leftPadding + rightPadding
            implicitHeight: Math.max(implicitBackgroundHeight, implicitHandleHeight) + topPadding + bottomPadding

            handle: Item {
                x: slide.leftPadding + slide.visualPosition * (slide.availableWidth - width)
                y: slide.topPadding + (slide.availableHeight - height) / 2 - 1
                implicitWidth: 12
                implicitHeight: 12
                rotation: control.horizontal ? 0 : 90
                scale: !slide.enabled ? 1 : slide.pressed ? 1.1 : slide.hovered ? 1.2 : 1
                Behavior on scale {
                    NumberAnimation { duration: 150; easing.type: Easing.OutSine }
                }

                // Soft contact shadow with small scene-graph primitives, no offscreen layer.
                Rectangle {
                    anchors.centerIn: parent
                    anchors.verticalCenterOffset: 1
                    width: parent.width + 12
                    height: width
                    radius: width / 2
                    color: Qt.rgba(0, 0, 0, control.isDarkMode ? 0.04 : 0.02)
                    visible: slide.enabled
                }
                Rectangle {
                    anchors.centerIn: parent
                    anchors.verticalCenterOffset: 1
                    width: parent.width + 6
                    height: width
                    radius: width / 2
                    color: Qt.rgba(0, 0, 0, control.isDarkMode ? 0.07 : 0.04)
                    visible: slide.enabled
                }
                Rectangle {
                    anchors.centerIn: parent
                    anchors.verticalCenterOffset: 1
                    width: parent.width + 2
                    height: width
                    radius: width / 2
                    color: Qt.rgba(0, 0, 0, control.isDarkMode ? 0.12 : 0.07)
                    visible: slide.enabled
                }
                Rectangle {
                    anchors.fill: parent
                    radius: width / 2
                    color: slide.enabled ? control.ribbonColors.sliderThumb : control.ribbonColors.stroke
                    Behavior on color { ColorAnimation { duration: 60; easing.type: Easing.OutSine } }
                }
                Rectangle {
                    anchors.fill: parent
                    anchors.margins: -3
                    radius: width / 2
                    color: "transparent"
                    border.color: control.ribbonColors.accent
                    border.width: 1
                    visible: slide.visualFocus
                }
            }

            background: Rectangle {
                x: slide.leftPadding
                y: slide.topPadding + (slide.availableHeight - height) / 2 - 1
                implicitWidth: control.slideWidth
                implicitHeight: control.slideHeight
                width: slide.availableWidth
                height: implicitHeight
                radius: Math.min(width, height) / 2
                color: slide.enabled ? control.ribbonColors.sliderTrack : control.ribbonColors.stroke
                Behavior on color { ColorAnimation { duration: 60; easing.type: Easing.OutSine } }

                Rectangle {
                    visible: control.showFilledColor
                    x: slide.mirrored ? parent.width - width : 0
                    width: slide.position * parent.width
                    height: parent.height
                    radius: Math.min(width, height) / 2
                    color: slide.enabled ? control.ribbonColors.sliderFill : control.ribbonColors.disabled
                    Behavior on color { ColorAnimation { duration: 60; easing.type: Easing.OutSine } }
                }
            }
        }

        RibbonToolTip {
            id: tooltip
            parent: slide.handle
            visible: control.showTooltip && slide.pressed
            text: slide.value
        }
    }
}
