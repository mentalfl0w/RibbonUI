import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.11
import RibbonUI 1.3

ScrollBar {
    id: control

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset,
                            implicitContentWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset,
                             implicitContentHeight + topPadding + bottomPadding)

    verticalPadding: control.hovered || control.pressed ? (control.vertical ? 8 + 5 : 0) + (18 - 8) / 2 : 2
    horizontalPadding: control.hovered || control.pressed ? (control.vertical ? 0 : 8 + 5) + (18 - 8) / 2 : 2
    visible: control.policy !== ScrollBar.AlwaysOff
    minimumSize: orientation === Qt.Horizontal ? height / width : width / height

    contentItem: Rectangle {
        implicitWidth: control.hovered || control.pressed ? 8 : 4
        implicitHeight: control.hovered || control.pressed ? 8 : 4
        visible: control.size < 1.0
        radius: width / 2
        color: control.pressed ? RibbonTheme.palette.scrollPressed : hover_handler.hovered ? RibbonTheme.palette.scrollHover : RibbonTheme.palette.scrollThumb
        opacity: 0.0

        states: State {
            name: "active"
            when: control.policy === ScrollBar.AlwaysOn || (control.active && control.size < 1.0)
            PropertyChanges { target: control.contentItem; opacity: 0.75 }
        }

        transitions: Transition {
            from: "active"
            SequentialAnimation {
                PauseAnimation { duration: 450 }
                NumberAnimation { target: control.contentItem; duration: 200; property: "opacity"; to: 0.0 }
            }
        }

        Behavior on implicitWidth {
            SequentialAnimation {
                PauseAnimation { duration: hover_handler.hovered ? 0 : 300 }
                NumberAnimation {
                    duration: 200
                    easing.type: Easing.OutSine
                }
            }
        }

        Behavior on implicitHeight {
            SequentialAnimation {
                PauseAnimation { duration: hover_handler.hovered ? 0 : 300 }
                NumberAnimation {
                    duration: 200
                    easing.type: Easing.OutSine
                }
            }
        }

        HoverHandler{
            id:hover_handler
        }
    }

    background: Rectangle{
        implicitWidth: control.hovered || control.pressed ? 18 : 0
        implicitHeight: control.hovered || control.pressed ? 18 : 0
        color: RibbonTheme.palette.scrollTrack
        opacity: 0.0
        radius: implicitWidth / 2
        visible: control.contentItem.visible
        states: State {
            name: "active"
            when: control.active && control.hovered
            PropertyChanges { target: control.background; opacity: 0.75 }
        }

        transitions: [
            Transition {
                from: "active"
                SequentialAnimation {
                    NumberAnimation { target: control.background; duration: 200; property: "opacity"; to: 0.0 }
                }
            },
            Transition {
                to: "active"
                SequentialAnimation {
                    NumberAnimation { target: control.background; duration: 200; property: "opacity";}
                }
            }
        ]
    }

    // Avoid reaching through a deferred Button.contentItem alias during incubation.
    AbstractButton {
        id: decreaseButton
        objectName: "scrollDecrease"
        z: 1
        opacity: control.background ? control.background.opacity : 0
        visible: !!control.background && control.background.visible && opacity > 0
        hoverEnabled: true
        focusPolicy: Qt.NoFocus
        width: 18
        height: 18
        padding: 0
        x: control.vertical ? (parent.width - width) / 2 : 0
        y: control.vertical ? 0 : (parent.height - height) / 2
        onClicked: control.decrease()
        contentItem: RibbonIcon {
            iconSize: 15
            iconSource: control.vertical ? RibbonIcons_Filled.CaretUp : RibbonIcons_Filled.CaretLeft
            color: decreaseButton.down ? RibbonTheme.palette.scrollPressed
                  : decreaseButton.hovered ? RibbonTheme.palette.scrollHover : RibbonTheme.palette.scrollThumb
        }
    }

    AbstractButton {
        id: increaseButton
        objectName: "scrollIncrease"
        z: 1
        opacity: control.background ? control.background.opacity : 0
        visible: !!control.background && control.background.visible && opacity > 0
        hoverEnabled: true
        focusPolicy: Qt.NoFocus
        width: 18
        height: 18
        padding: 0
        x: control.vertical ? (parent.width - width) / 2 : parent.width - width
        y: control.vertical ? parent.height - height : (parent.height - height) / 2
        onClicked: control.increase()
        contentItem: RibbonIcon {
            iconSize: 15
            iconSource: control.vertical ? RibbonIcons_Filled.CaretDown : RibbonIcons_Filled.CaretRight
            color: increaseButton.down ? RibbonTheme.palette.scrollPressed
                  : increaseButton.hovered ? RibbonTheme.palette.scrollHover : RibbonTheme.palette.scrollThumb
        }
    }

    Behavior on verticalPadding {
        enabled: control.hovered
        NumberAnimation {
            duration: 100
            easing.type: Easing.OutSine
        }
    }

    Behavior on horizontalPadding {
        enabled: control.hovered
        NumberAnimation {
            duration: 100
            easing.type: Easing.OutSine
        }
    }
}
