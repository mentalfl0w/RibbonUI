import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.11
import QtGraphicalEffects 1.15
import RibbonUIQML 1.3

RibbonView {
    id: control
    property int pageWidth: width * 0.7
    property int pageHeight: container.height + pageMargin*2
    property int pageMargin: 50
    property int pageRadius: modernStyle ? RibbonTheme.metrics.pageRadius : RibbonTheme.metrics.controlRadius
    default property alias content: container.data
    Flickable{
        id:flickview
        Layout.preferredWidth: parent.width
        Layout.preferredHeight: parent.height
        contentWidth: control.width
        contentHeight: container_bg.height + container_bg.anchors.topMargin + container_bg.anchors.bottomMargin
        ScrollBar.vertical: RibbonScrollBar {
            anchors.right: flickview.right
            anchors.rightMargin: 2
        }
        boundsBehavior: Flickable.DragOverBounds
        // The shadow only needs the page outline, even for very long documents.
        RectangularGlow {
            anchors.fill: container_bg
            // Match the falloff at the page edge without blurring text and images.
            glowRadius: 7
            cornerRadius: Math.max(10, container_bg.radius)
            color: control.isDarkMode ? "white" : "black"
            opacity: control.modernStyle ? 0.2 : 0.5
        }
        Rectangle{
            id: container_bg
            anchors{
                top: parent.top
                topMargin: modernStyle ? 20 : 30
                bottomMargin: modernStyle ? 20 : 30
                horizontalCenter: parent.horizontalCenter
            }
            radius: Math.max(0, control.pageRadius)
            color: control.ribbonColors.panel
            implicitWidth: control.pageWidth
            implicitHeight: control.pageHeight
            ColumnLayout{
                id:container
                spacing: control.spacing
                clip: true
                anchors{
                    top: parent.top
                    left: parent.left
                    right: parent.right
                }
                width: parent.width
            }
        }
    }
}
