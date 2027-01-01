import QtQuick 2.15
import QtQuick.Controls 2.15
import RibbonUI 1.3

BusyIndicator {
    id: control

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset,
                            implicitContentWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset,
                             implicitContentHeight + topPadding + bottomPadding)

    padding: 6
    property real ringWidth: RibbonTheme.modernStyle ? radiusWidth : radiusLength * 7 / 12
    property real radiusLength: 15
    property real radiusWidth: 4
    property int lineNumber: RibbonTheme.modernStyle ? 10 : 8
    property real default_saturation: 0
    property int animationDuration: RibbonTheme.modernStyle ? 4000 : 1000
    property bool clockwise: true
    property bool reverseColor: false
    property bool staticPreview: false

    // Restart the animations without overwriting a caller's binding to running.
    property bool restarting: false
    onAnimationDurationChanged: {
        restarting = true
        Qt.callLater(function() { control.restarting = false })
    }

    QtObject{
        id: private_property
        property real angle: 360 / lineNumber
        property real saturation: (1 - default_saturation) / lineNumber
    }

    contentItem: Item {
        id: item
        implicitWidth: radiusLength * 2
        implicitHeight: radiusLength * 2
        property real dynamic_index: 0

        PropertyAnimation on dynamic_index {
            running: control.running && control.visible && !control.restarting
                     && !RibbonTheme.modernStyle && !control.staticPreview
            from: clockwise ? lineNumber : 0
            to: clockwise ? 0 : lineNumber
            loops: Animation.Infinite
            duration: animationDuration
        }

        Repeater {
            id: repeater
            anchors.centerIn: parent
            model: RibbonTheme.modernStyle ? lineNumber / 2 : lineNumber
            delegate: Rectangle {
                width: radiusWidth
                height: ringWidth
                property real item_saturation: (index + item.dynamic_index) % lineNumber * private_property.saturation + default_saturation
                color: Qt.hsla(0, 0,
                               RibbonTheme.modernStyle ?
                                   (control.reverseColor ? (RibbonTheme.isDarkMode ? 0 : 1) : (RibbonTheme.isDarkMode ? 1 : 0)) :
                                   (control.reverseColor ? 1 - item_saturation : item_saturation),
                               1)
                rotation: index * private_property.angle
                x: (parent.width / 2) - (radiusLength - ringWidth) * Math.sin(rotation/180 * Math.PI)
                y: (parent.height / 2 - height / 2) + (radiusLength - ringWidth) * Math.cos(rotation/180 * Math.PI)
                transformOrigin: Item.Top
                radius: Math.min(width,height)/2
                opacity: RibbonTheme.modernStyle && !control.staticPreview ? 0 : 0.5
                SequentialAnimation {
                    loops: Animation.Infinite
                    running: control.running && control.visible && !control.restarting
                             && RibbonTheme.modernStyle && !control.staticPreview

                    PropertyAnimation {
                        target: repeater.itemAt(index)
                        property: "opacity"
                        from: 0
                        to: 0.5
                        duration: 50 * index
                        easing.type: Easing.OutExpo
                    }

                    NumberAnimation {
                        target: repeater.itemAt(index)
                        property: "rotation"
                        from: (clockwise ? 1 : -1) * 0
                        to: (clockwise ? 1 : -1) * (360 - (index - lineNumber / 4 + 0.5) * private_property.angle * 1.4)
                        duration: animationDuration / 2
                        easing.type: Easing.OutInQuad
                    }

                    ParallelAnimation{
                        NumberAnimation {
                            target: repeater.itemAt(index)
                            property: "rotation"
                            from: (clockwise ? 1 : -1) * (360 - (index - lineNumber / 4 + 0.5) * private_property.angle * 1.4)
                            to: (clockwise ? 1 : -1) * 720
                            duration: animationDuration / 2
                            easing.type: Easing.OutInQuad
                        }
                        SequentialAnimation{
                            PauseAnimation {
                                duration: animationDuration / 2 - animationDuration / 20
                            }
                            PropertyAnimation {
                                target: repeater.itemAt(index)
                                property: "opacity"
                                from: 0.5
                                to: 0
                                duration: animationDuration / 20
                                easing.type: Easing.OutExpo
                            }
                        }
                    }

                    PauseAnimation {
                        duration: 50 * (control.lineNumber - index - 1)
                    }
                }
            }
        }
    }
}
