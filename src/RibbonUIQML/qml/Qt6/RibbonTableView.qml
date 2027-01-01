import QtQuick
import QtQuick.Controls
import Qt.labs.qmlmodels
import RibbonUIQML 1.3

TableView {
    id: control

    property var modelColumns: model ? model.columns : []
    property var modelRows: model && model.rowCount ? model.rows : []
    property var columnsData: []
    property var columnsReadability: []
    property var rowsData: []
    property double cellWidth: 100
    property double cellHeight: 30
    property var columnsWidth: []
    property var rowsHeight: []
    property bool showRowIndex: true
    property bool showHeader: true
    property bool showCellToolTip: true
    property double rowIndexWidth: 30
    property double rowIndexHeight: 30
    property int modelCurrentColumn: -1
    property int modelCurrentRow: -1

    boundsBehavior: Flickable.StopAtBounds
    clip: true

    signal editingNeedBegin(row:int, column:int, display:string)
    signal editingBegin()
    signal editNeedFinished(row:int, column:int, display:string)
    signal editingFinished()

    model: internal.chooser ? internal.chooser.tableModel : null
    delegate: internal.chooser

    ScrollBar.horizontal: RibbonScrollBar{}
    ScrollBar.vertical: RibbonScrollBar{}

    Component.onCompleted: {
        internal.ready = true
        internal.rebuild()
    }
    onColumnsDataChanged: internal.rebuild()
    onShowRowIndexChanged: internal.rebuild()
    onShowHeaderChanged: internal.rebuild()
    onRowsDataChanged: internal.refresh()

    Component {
        id: chooserItem
        DelegateChooser {
            property TableModel tableModel
            property bool hasHeader
        }
    }

    Component { id: modelItem; TableModel {} }
    Component { id: columnItem; TableModelColumn {} }

    Component {
        id: choiceItem
        RibbonDelegateChoice {
            readonly property int dataColumn: column - (control.showRowIndex ? 1 : 0)
            itemWidth: dataColumn < 0 ? control.rowIndexWidth : control.columnsWidth[dataColumn] || control.cellWidth
            itemHeight: dataColumn < 0 ? control.rowIndexHeight : control.rowsHeight[dataColumn] || control.cellHeight
            onItemWidthChanged: Qt.callLater(control.forceLayout)
            onItemHeightChanged: Qt.callLater(control.forceLayout)
        }
    }

    QtObject {
        id: internal
        property bool ready: false
        property var chooser: null

        function resetSelection() {
            control.modelCurrentColumn = -1
            control.modelCurrentRow = -1
        }

        function rebuild() {
            if (!ready)
                return

            const keys = control.columnsData ? control.columnsData.slice() : []
            if (keys.length && control.showRowIndex)
                keys.unshift("rowIndex")

            const previous = chooser
            if (previous && previous.hasHeader === control.showHeader &&
                    keys.length === control.modelColumns.length &&
                    keys.every(function(key, i) { return key === control.modelColumns[i].display }))
                return

            // TableModel fixes its column metadata at construction. Give each schema
            // a single owner so its model, columns and choices are released together.
            let next = null
            if (keys.length) {
                next = chooserItem.createObject(control, {hasHeader: control.showHeader})
                const columns = []
                for (let i = 0; i < keys.length; ++i) {
                    columns.push(columnItem.createObject(next, {display: keys[i]}))
                    next.choices.push(choiceItem.createObject(next, {column: i}))
                }
                next.tableModel = modelItem.createObject(next, {columns: columns})
            }
            chooser = next
            if (previous)
                previous.destroy()
            resetSelection()
            refresh()
        }

        function normalizeRow(data, index) {
            const columns = control.columnsData
            const row = {}
            for (let key in data) {
                const value = data[key]
                // Qt 6.12 no longer gives a QML Component the plain Object tag.
                // Keep component cells out of the model's string display role.
                const custom = typeof value === "object" &&
                        (value instanceof Component || Object.prototype.toString.call(value) === "[object Object]")
                row[key] = custom ? "RibbonTableView: Need convert to $" + key : value
            }
            // A new schema may arrive before its matching rows.
            for (let i = 0; i < columns.length; ++i) {
                const key = columns[i]
                if (row[key] === undefined)
                    row[key] = ""
            }
            if (control.showRowIndex)
                row.rowIndex = index
            return row
        }

        function refresh() {
            if (!chooser)
                return
            const rows = []
            if (control.showHeader) {
                const header = {}
                for (let i = 0; i < control.columnsData.length; ++i) {
                    const key = control.columnsData[i]
                    header[key] = key
                }
                if (control.showRowIndex)
                    header.rowIndex = "\\"
                rows.push(header)
            }
            const data = control.rowsData || []
            for (let i = 0; i < data.length; ++i)
                rows.push(normalizeRow(data[i], i))
            // One assignment lets TableModel skip identical rows and coalesce resets.
            chooser.tableModel.rows = rows
            if (!data.length || control.modelCurrentRow >= rows.length)
                resetSelection()
        }
    }

    function clear() {
        if (rowsData)
            rowsData.length = 0
        rowsDataChanged()
    }

    function appendRow(row) {
        if (!rowsData)
            rowsData = []
        const index = rowsData.length
        rowsData.push(row)
        if (model)
            model.appendRow(internal.normalizeRow(row, index))
    }
}
