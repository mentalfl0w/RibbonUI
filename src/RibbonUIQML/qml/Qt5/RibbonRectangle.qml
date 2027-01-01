import QtQuick 2.15
import QtGraphicalEffects 1.15
import RibbonUIQML 1.3

Item {
    id: control
    property color color
    property int radius: 0
    property int topLeftRadius: radius
    property int topRightRadius: radius
    property int bottomLeftRadius: radius
    property int bottomRightRadius: radius
    property int topPadding: 0
    property int leftPadding: 0
    property int rightPadding: 0
    property int bottomPadding: 0
    property real borderWidth: 0
    property string borderColor: "transparent"
    // For icons and other inset content, ordinary rectangular clipping is enough.
    property bool clipToRadius: true
    default property alias contentItem: container.data

    RibbonSurface {
        anchors.fill: parent
        color: control.color
        borderWidth: control.borderWidth
        borderColor: control.borderColor
        topLeftRadius: control.topLeftRadius
        topRightRadius: control.topRightRadius
        bottomLeftRadius: control.bottomLeftRadius
        bottomRightRadius: control.bottomRightRadius
    }

    Item {
        id: clipper
        anchors.fill: parent
        // Padding changes the content rect, not the outline of its mask.
        layer.enabled: control.clipToRadius && container.children.length > 0
                       && GraphicsInfo.api !== GraphicsInfo.Software
                       && (control.topLeftRadius > 0 || control.topRightRadius > 0
                           || control.bottomLeftRadius > 0 || control.bottomRightRadius > 0)
        layer.effect: OpacityMask {
            // Qt 5 needs a visual parent for the asymmetric Canvas mask to
            // paint reliably on first exposure. Keep it local to the effect.
            maskSource: mask
            RibbonSurface {
                id: mask
                visible: false
                width: clipper.width
                height: clipper.height
                // Content opacity must be independent of the background fill.
                color: "white"
                topLeftRadius: control.topLeftRadius
                topRightRadius: control.topRightRadius
                bottomLeftRadius: control.bottomLeftRadius
                bottomRightRadius: control.bottomRightRadius
            }
        }

        Item {
            id: container
            anchors {
                fill: parent
                topMargin: control.topPadding
                bottomMargin: control.bottomPadding
                leftMargin: control.leftPadding
                rightMargin: control.rightPadding
            }
            clip: true
        }
    }
}
