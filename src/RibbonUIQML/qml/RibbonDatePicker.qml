import QtQuick 2.15
import QtQuick.Controls 2.15
import RibbonUI 1.3

Row {
    id: root
    property bool isDarkMode: RibbonTheme.isDarkMode
    readonly property var ribbonColors: isDarkMode ? RibbonTheme.darkPalette : RibbonTheme.lightPalette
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
    AbstractButton {
        id: trigger
        objectName: "calendarButton"
        width: 30
        height: 30
        hoverEnabled: true
        Accessible.name: qsTr("Calendar")
        onClicked: calendar.open()
        background: Rectangle {
            radius: 4
            color: trigger.down ? root.ribbonColors.pressed : trigger.hovered ? root.ribbonColors.hover : root.ribbonColors.field
            border.color: trigger.visualFocus ? root.ribbonColors.fieldFocus : root.ribbonColors.fieldStroke
            Rectangle {
                anchors.centerIn: parent
                width: 15
                height: 14
                radius: 2
                color: "transparent"
                border.color: root.ribbonColors.ink
                Rectangle { y: 4; width: 15; height: 1; color: root.ribbonColors.ink }
                Rectangle { x: 3; y: -2; width: 1; height: 4; color: root.ribbonColors.ink }
                Rectangle { x: 11; y: -2; width: 1; height: 4; color: root.ribbonColors.ink }
            }
        }
    }
    Popup {
        id: calendar
        objectName: "calendarPopup"
        x: root.width - width
        y: root.height + 4
        margins: 4
        padding: 10
        topPadding: RibbonTheme.modernStyle ? 10 : 8
        bottomPadding: topPadding
        focus: true
        width: 272
        height: RibbonTheme.modernStyle ? 309 : 283
        property date month: new Date()
        // Match the native calendar by showing a leading week when the month starts on the first weekday.
        readonly property int offset: (month.getDay() + 13 - Qt.locale().firstDayOfWeek) % 7 + 1
        function moveMonth(delta) {
            var d = new Date(month)
            d.setMonth(d.getMonth() + delta)
            if (d.getFullYear() > 0 && d.getFullYear() <= 9999)
                month = d
        }
        onAboutToShow: {
            const overlay = root.Overlay.overlay
            if (overlay) {
                const top = root.mapToItem(overlay, 0, 0).y
                y = top + root.height + height + 8 > overlay.height && top >= height + 8
                        ? -height - 4 : root.height + 4
            }
            var d = new Date(root.currentDate)
            d.setDate(1)
            month = d
        }
        background: Rectangle {
            color: root.ribbonColors.panel
            border.color: RibbonTheme.modernStyle ? root.ribbonColors.stroke : root.ribbonColors.classicBorder
            radius: RibbonTheme.modernStyle ? RibbonTheme.metrics.panelRadius : RibbonTheme.metrics.menuRadius
        }
        contentItem: Column {
            Row {
                Repeater {
                    model: 3
                    AbstractButton {
                        id: nav
                        width: index === 1 ? 180 : 36
                        height: RibbonTheme.modernStyle ? 36 : 34
                        enabled: index === 0
                                 ? calendar.month.getFullYear() > 1 || calendar.month.getMonth() > 0
                                 : index === 2 && (calendar.month.getFullYear() < 9999 || calendar.month.getMonth() < 11)
                        hoverEnabled: true
                        Accessible.name: index === 0 ? qsTr("Previous month") : index === 2 ? qsTr("Next month") : caption.text
                        onClicked: calendar.moveMonth(index - 1)
                        background: Rectangle {
                            radius: RibbonTheme.metrics.fieldRadius
                            color: nav.down ? root.ribbonColors.pressed
                                           : nav.hovered ? root.ribbonColors.hover : "transparent"
                            border.width: nav.visualFocus ? 1 : 0
                            border.color: root.ribbonColors.fieldFocus
                        }
                        contentItem: Text {
                            id: caption
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                            color: index === 1 || nav.enabled ? root.ribbonColors.ink : root.ribbonColors.disabled
                            font.pixelSize: index === 1 ? 14 : 20
                            font.weight: index === 1 ? Font.DemiBold : Font.Normal
                            text: index === 0 ? "‹" : index === 2 ? "›" : calendar.month.toLocaleDateString(Qt.locale(), "MMMM yyyy")
                        }
                    }
                }
            }
            Row {
                Repeater {
                    model: 7
                    Text {
                        width: 36
                        height: RibbonTheme.modernStyle ? 30 : 26
                        font.pixelSize: 11
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                        color: root.ribbonColors.muted
                        text: Qt.locale().dayName((Qt.locale().firstDayOfWeek + index) % 7, Locale.ShortFormat)
                    }
                }
            }
            Grid {
                columns: 7
                Repeater {
                    model: 42
                    AbstractButton {
                        id: day
                        width: 36
                        height: RibbonTheme.modernStyle ? 32 : 30
                        hoverEnabled: true
                        readonly property date dateValue: {
                            var d = new Date(calendar.month)
                            d.setDate(index - calendar.offset + 1)
                            return d
                        }
                        enabled: dateValue.getFullYear() > 0 && dateValue.getFullYear() <= 9999
                        readonly property bool selected: dateValue.toDateString() === root.currentDate.toDateString()
                        readonly property bool today: dateValue.toDateString() === new Date().toDateString()
                        Accessible.name: dateValue.toLocaleDateString(Qt.locale())
                        onClicked: {
                            calendar.close()
                            root.select(dateValue.getFullYear(), dateValue.getMonth() + 1, dateValue.getDate())
                        }
                        background: Item {
                            Rectangle {
                                anchors.fill: parent
                                anchors.margins: 2
                                radius: RibbonTheme.modernStyle ? RibbonTheme.metrics.fieldRadius : 2
                                color: day.selected ? (RibbonTheme.modernStyle ? root.ribbonColors.accent
                                                                                 : root.ribbonColors.selection)
                                                    : day.down ? root.ribbonColors.pressed
                                                    : day.hovered ? root.ribbonColors.hover : "transparent"
                                border.width: day.visualFocus || (day.today && !day.selected)
                                              || (day.selected && !RibbonTheme.modernStyle) ? 1 : 0
                                border.color: root.ribbonColors.fieldFocus
                            }
                        }
                        contentItem: Text {
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                            font.pixelSize: 13
                            color: day.selected ? (RibbonTheme.modernStyle ? root.ribbonColors.onAccent
                                                                            : root.ribbonColors.ink)
                                  : day.dateValue.getMonth() === calendar.month.getMonth() ? root.ribbonColors.ink : root.ribbonColors.muted
                            text: day.dateValue.getDate()
                        }
                    }
                }
            }
            Rectangle { width: 252; height: 1; color: root.ribbonColors.line }
            RibbonButton {
                objectName: "calendarToday"
                anchors.right: parent.right
                height: RibbonTheme.modernStyle ? 30 : 26
                text: qsTr("Today")
                showBg: false
                textColorReverse: false
                isDarkMode: root.isDarkMode
                onClicked: {
                    const today = new Date()
                    calendar.close()
                    root.select(today.getFullYear(), today.getMonth() + 1, today.getDate())
                }
            }
        }
    }
}
