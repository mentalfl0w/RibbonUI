import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import QtQuick.Window
import RibbonUIQML 1.3

Item {
    id:control
    implicitHeight: layout.implicitHeight
    implicitWidth: 300
    property real contentMargins: 20

    ColumnLayout{
        id:layout
        anchors.centerIn: parent
        width: parent.width
        RibbonText{
            Layout.preferredWidth: parent.width - leftPadding - rightPadding
            font.pixelSize: 22
            text: qsTranslate("RibbonTour", popup.targetList[popup.currentIndex].title)
            viewOnly: true
            topPadding: contentMargins * 3 / 4
            leftPadding: contentMargins
            rightPadding: contentMargins
            wrapMode: Text.WrapAtWordBoundaryOrAnywhere
            color: RibbonTheme.modernStyle ? RibbonTheme.palette.primary : RibbonTheme.palette.ink
            verticalAlignment: Text.AlignVCenter
        }
        RibbonText{
            Layout.preferredWidth: parent.width - leftPadding - rightPadding
            font.pixelSize: 13
            wrapMode: Text.WrapAtWordBoundaryOrAnywhere
            verticalAlignment: Text.AlignVCenter
            text: qsTranslate("RibbonTour", popup.targetList[popup.currentIndex].text)
            viewOnly: true
            topPadding: contentMargins * 3 / 4
            leftPadding: contentMargins
            rightPadding: contentMargins
            bottomPadding: contentMargins * 3 / 4
        }
    }
}
