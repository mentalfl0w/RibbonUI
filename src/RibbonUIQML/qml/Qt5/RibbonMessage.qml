import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.11
import RibbonUIQML 1.3

Rectangle{
    id: bubble
    color: "transparent"
    property real padding: 10
    default property alias content: message_layout.data
    property var dataModel: model
    property int fontSize: 13
    property string senderText: "sender"
    width: ListView.view.width
    height: bubble_layout.height + padding*2

    ColumnLayout{
        id: bubble_layout
        anchors{
            top: parent.top
            topMargin: parent.padding
        }
        layoutDirection: dataModel.recieved ? Qt.LeftToRight : Qt.RightToLeft
        Component.onCompleted: {
            if (dataModel.recieved)
            {
                anchors.left = parent.left
                anchors.leftMargin = parent.padding
            }
            else{
                anchors.right = parent.right
                anchors.rightMargin = parent.padding
            }
        }
        RibbonText{
            id: senderText
            text: bubble.senderText
            padding: bubble.padding
            color: RibbonTheme.palette.ink
        }
        RibbonRectangle{
            id: bubble_bg
            color: dataModel.recieved ? (RibbonTheme.isDarkMode ? "#202020" : "white")
                                      : RibbonTheme.palette.messageSent
            height: message_layout.height + bubble.padding*2
            width: message_layout.width + bubble.padding*2
            radius: RibbonTheme.metrics.panelRadius
            topLeftRadius: dataModel.recieved ? 2 : bubble.padding
            topRightRadius: !dataModel.recieved ? 2 : bubble.padding
            ColumnLayout{
                id: message_layout
                anchors.centerIn: parent
            }
        }
    }
}
