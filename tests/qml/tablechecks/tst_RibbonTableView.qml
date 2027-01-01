import QtQuick 2.15
import QtTest 1.2
import RibbonUIQML 1.3

Item {
    id: scene
    width: 500
    height: 400

    Component {
        id: actionCell
        Item {
            objectName: "actionCell"
            property var model
            property var view
        }
    }

    Component {
        id: table
        RibbonTableView {
            anchors.fill: parent
            columnsData: ["name", "price", "action"]
            rowsData: [
                { name: "Test 0", price: 5.1, action: actionCell },
                { name: "Test 1", price: 1.9, action: actionCell }
            ]
        }
    }

    TestCase {
        id: suite
        name: "RibbonTableView"
        when: windowShown
        property var view

        SignalSpy {
            id: resets
            target: suite.view ? suite.view.model : null
            signalName: "modelReset"
        }

        function init() {
            view = createTemporaryObject(table, scene)
            verify(view !== null)
            tryCompare(view, "rows", 3)
            tryCompare(view, "columns", 4)
            compare(view.modelRows[0].name, "name")
            compare(view.modelRows[1].rowIndex, 0)
            resets.clear()
        }

        function test_refreshReusesSchema() {
            const model = view.model
            const chooser = view.delegate
            const choice = chooser.choices[1]
            const column = view.modelColumns[1]
            view.columnsData = ["name", "price", "action"]
            view.rowsData = view.rowsData.slice()
            compare(resets.count, 0)
            for (let i = 0; i < 8; ++i) {
                view.rowsData = [{ name: "Updated " + i, price: i, action: actionCell }]
                compare(view.model.getRow(1).name, "Updated " + i)
                compare(view.modelRows.length, 2)
            }
            verify(view.model === model)
            verify(view.delegate === chooser)
            verify(view.delegate.choices[1] === choice)
            verify(view.modelColumns[1] === column)
            compare(view.delegate.choices.length, 4)
            compare(resets.count, 8)
        }

        function test_clearAndAppend() {
            view.modelCurrentRow = 1
            view.modelCurrentColumn = 1
            view.rowsData = []
            compare(view.model.rowCount, 1)
            compare(view.modelCurrentRow, -1)
            compare(view.modelCurrentColumn, -1)
            view.appendRow({ name: "Added", price: 7.2, action: actionCell })
            compare(view.modelRows.length, 2)
            compare(view.modelRows[1].rowIndex, 0)
            compare(view.model.getRow(0).action, "action")
            const added = view.model.getRow(1)
            compare(added.price, 7.2)
            compare(typeof added.action, "string")
            verify(view.rowsData[0].action === actionCell)
            added.name = "Edited"
            view.model.setRow(1, added)
            compare(view.model.getRow(1).name, "Edited")
            tryVerify(function() { return !!findChild(suite.view, "actionCell") })
            view.clear()
            compare(view.rowsData.length, 0)
            compare(view.model.rowCount, 1)
            compare(view.model.getRow(0).price, "price")
            view.showHeader = false
            compare(view.model.rowCount, 0)
            view.appendRow({ name: "First", price: 2.7, action: actionCell })
            compare(view.modelRows[0].name, "First")
            compare(view.modelRows[0].rowIndex, 0)
            view.clear()
            compare(view.model.rowCount, 0)
        }

        function test_dynamicColumns() {
            view.showRowIndex = false
            tryCompare(view, "columns", 3)
            compare(view.modelColumns[0].display, "name")
            view.columnsData = ["price", "name", "quantity"]
            compare(view.modelColumns[0].display, "price")
            compare(view.model.getRow(1).quantity, "")
            view.rowsData = [{ name: "Apple", price: 3.5, quantity: 4 }]
            compare(view.model.getRow(1).quantity, 4)
            view.columnsData = []
            tryCompare(view, "columns", 0)
            compare(view.modelColumns.length, 0)
            compare(view.modelRows.length, 0)
            view.columnsData = ["name"]
            tryCompare(view, "columns", 1)
            tryCompare(view, "rows", 2)
            compare(view.model.getRow(1).name, "Apple")
        }

        function test_geometryAndComponentCell() {
            tryVerify(function() { return !!findChild(suite.view, "actionCell") })
            const item = findChild(view, "actionCell")
            verify(item.view === view)
            view.columnsWidth = [135, 125, 116]
            view.rowsHeight = [31, 30, 30]
            tryCompare(view, "contentWidth", 406)
            tryCompare(view, "contentHeight", 93)
            view.showRowIndex = false
            tryCompare(view, "contentWidth", 376)
            compare(view.delegate.choices[0].itemWidth, 135)
        }
    }
}
