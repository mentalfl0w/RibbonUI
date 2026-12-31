import QtQuick 2.15
import RibbonUI 1.1

Row {
    id: root
    property bool isDarkMode: RibbonTheme.isDarkMode
    property date currentDate: new Date()
    signal activated(date value)
    spacing: 4

    // Set all fields together to avoid JavaScript's special handling of years 1..99.
    function select(year, month, day) {
        var date = new Date(currentDate)
        date.setFullYear(year, month, 0)
        date.setDate(Math.min(day, date.getDate()))
        currentDate = date
        activated(date)
    }

    RibbonSpinBox {
        width: 104
        height: 30
        isDarkMode: root.isDarkMode
        Accessible.name: qsTr("Year")
        editable: true
        from: 1
        to: 9999
        value: root.currentDate.getFullYear()
        textFromValue: function(value) { return String(value) }
        onValueModified: root.select(value, root.currentDate.getMonth() + 1, root.currentDate.getDate())
    }
    RibbonSpinBox {
        width: 80
        height: 30
        isDarkMode: root.isDarkMode
        Accessible.name: qsTr("Month")
        editable: true
        from: 1
        to: 12
        value: root.currentDate.getMonth() + 1
        onValueModified: root.select(root.currentDate.getFullYear(), value, root.currentDate.getDate())
    }
    RibbonSpinBox {
        width: 80
        height: 30
        isDarkMode: root.isDarkMode
        Accessible.name: qsTr("Day")
        editable: true
        from: 1
        to: {
            var date = new Date(root.currentDate)
            date.setFullYear(date.getFullYear(), date.getMonth() + 1, 0)
            return date.getDate()
        }
        value: root.currentDate.getDate()
        onValueModified: root.select(root.currentDate.getFullYear(), root.currentDate.getMonth() + 1, value)
    }
}
