import QtQuick 2.15
import Qt.labs.qmlmodels 1.0
import RibbonUI 1.3

DelegateChoice {
    id: control
    property real itemWidth
    property real itemHeight
    delegate: Rectangle{
        id: delegate_item
        implicitWidth: control.itemWidth
        implicitHeight: control.itemHeight
        required property var model
        property var view: TableView.view
        property var viewModel: view ? TableView.view.model : undefined
        property bool hasHeader: TableView.view ? TableView.view.showHeader : false
        property bool isHeader: hasHeader && row === 0
        property bool isRowIndex: column === 0 && view ? TableView.view.showRowIndex : false
        property bool showToolTip: view ? view.showCellToolTip : false
        property bool needToolTip: !needConvert && loader.item ? loader.item.needToolTip : false
        property bool needConvert: typeof model.display === "string" ? model.display.startsWith("RibbonTableView: Need convert to $") : false
        property string convertTargetKey: needConvert ? model.display.substring(model.display.indexOf('$') + 1) : ""
        property bool isCurrentCell: delegate_item.view.modelCurrentColumn === column && delegate_item.view.modelCurrentRow === row
        property var currentRowData: delegate_item.view.rowsData[delegate_item.hasHeader && !delegate_item.isHeader ? row - 1 : row] ? delegate_item.view.rowsData[delegate_item.hasHeader && !delegate_item.isHeader ? row - 1 : row] : undefined
        property bool readOnly: !(view && !isRowIndex && !needConvert && !isHeader ? typeof view.columnsReadability === "boolean" ? view.columnsReadability : view.columnsReadability[view.showRowIndex ? column -1 : column] : false)

        readonly property var palette: RibbonTheme.palette
        readonly property bool heading: isHeader || isRowIndex
        clip: true
        color: heading ? (RibbonTheme.modernStyle ? palette.ribbon : palette.panel)
                       : isCurrentCell ? palette.selection : palette.panel

        Rectangle {
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            width: 1
            color: delegate_item.heading && !RibbonTheme.modernStyle ? delegate_item.palette.classicBorder
                   : delegate_item.heading ? delegate_item.palette.stroke : delegate_item.palette.line
        }
        Rectangle {
            anchors.bottom: parent.bottom
            anchors.left: parent.left
            anchors.right: parent.right
            height: 1
            color: delegate_item.heading && !RibbonTheme.modernStyle ? delegate_item.palette.classicBorder
                   : delegate_item.heading ? delegate_item.palette.stroke : delegate_item.palette.line
        }
        Rectangle {
            anchors.fill: parent
            anchors.margins: 1
            z: 1
            visible: delegate_item.isCurrentCell && !delegate_item.heading
            color: "transparent"
            border.width: 2
            border.color: delegate_item.palette.fieldFocus
        }
        Loader{
            id: loader
            anchors.centerIn: parent
            anchors.margins: 5
            width: parent.width - 2 * anchors.margins
            height: parent.height - 2 * anchors.margins
            clip: true
            sourceComponent: delegate_item.needConvert ? delegate_item.currentRowData ? delegate_item.currentRowData[delegate_item.convertTargetKey]  : undefined : text_item
            onLoaded: {
                item["model"] = model
                item["view"] = delegate_item.view
            }
        }
        RibbonToolTip{
            text: delegate_item.needConvert || model.display == null ? "" : model.display
            visible: hover.hovered && !delegate_item.needConvert &&
                     !delegate_item.isHeader && delegate_item.showToolTip &&
                     delegate_item.needToolTip
        }
        HoverHandler{
            id: hover
        }
        TapHandler{
            id: tap
            onSingleTapped: {
                if(delegate_item.view.modelCurrentColumn === column && delegate_item.view.modelCurrentRow === row){
                    delegate_item.view.modelCurrentColumn = -1
                    delegate_item.view.modelCurrentRow = -1
                }
                else{
                    delegate_item.view.modelCurrentColumn = column
                    delegate_item.view.modelCurrentRow = row
                }
            }
            onDoubleTapped: {
                if(!delegate_item.readOnly){
                    if(!delegate_item.needConvert){
                        loader.item.readOnly = false
                        delegate_item.view.editingBegin()
                    }
                    else{
                        delegate_item.view.editingNeedBegin(row, column, delegate_item.convertTargetKey)
                    }
                }
            }
        }
        Component{
            id: text_item
            Flickable {
                id: flick
                property var model
                property var view
                property alias readOnly: edit.readOnly
                property bool needToolTip: edit.width < edit.implicitWidth

                contentWidth: edit.contentWidth
                contentHeight: edit.contentHeight
                clip: true
                boundsBehavior: Flickable.StopAtBounds

                function ensureVisible(r)
                {
                    if (contentX >= r.x)
                        contentX = r.x;
                    else if (contentX+width <= r.x+r.width)
                        contentX = r.x+r.width-width;
                    if (contentY >= r.y)
                        contentY = r.y;
                    else if (contentY+height <= r.y+r.height)
                        contentY = r.y+r.height-height;
                }
                RibbonText{
                    id: edit
                    text: model && model.display != null && !(delegate_item.isHeader && delegate_item.isRowIndex)
                          ? model.display : ""
                    width: flick.width
                    font.pixelSize: 13
                    font.weight: delegate_item.isHeader ? Font.DemiBold : Font.Normal
                    horizontalAlignment: RibbonText.AlignHCenter
                    verticalAlignment: RibbonText.AlignVCenter
                    Component.onCompleted: {
                        if(model){
                            if (!Object.keys(model.args).length)
                                return
                            else if(Object.keys(model.args).length){
                                for (let arg in model.args){
                                    loader.item[arg] = model.args[arg]
                                }
                            }
                        }
                    }
                    onEditingFinished: {
                        model.display = text
                        readOnly = true
                        view.editingFinished()
                    }
                    onCursorRectangleChanged: flick.ensureVisible(cursorRectangle)
                }
            }
        }
    }
}
