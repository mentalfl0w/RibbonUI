import QtQuick 2.15
import QtQuick.Controls 2.15
import QtTest 1.2
import RibbonUIQML 1.3

Item {
    width: 220
    height: 220
    Loader {
        id: loader
        anchors.centerIn: parent
        asynchronous: true
        active: false
        property int direction: Qt.Vertical
        sourceComponent: RibbonScrollBar {
            orientation: loader.direction
            width: vertical ? implicitWidth : 180
            height: vertical ? 180 : implicitHeight
            policy: ScrollBar.AlwaysOn
            size: 0.3
            position: 0.35
            stepSize: 0.1
        }
    }
    TestCase {
        name: "ScrollArrows"
        when: windowShown
        function cleanup() { loader.active = false }
        function test_arrows_data() {
            return [{tag: "vertical", vertical: true}, {tag: "horizontal", vertical: false}]
        }
        function test_arrows(data) {
            const vertical = data.vertical
            RibbonTheme.themeMode = vertical ? RibbonThemeType.Light : RibbonThemeType.Dark
            loader.direction = vertical ? Qt.Vertical : Qt.Horizontal
            loader.active = true
            tryCompare(loader, "status", Loader.Ready)
            const bar = loader.item
            mouseMove(bar, bar.width / 2, bar.height / 2)
            tryCompare(bar, "hovered", true)
            tryCompare(bar, vertical ? "width" : "height", 18)
            tryVerify(function() { return bar.background.opacity >= 0.74 }, 1500)
            const icons = vertical ? [RibbonIcons_Filled.CaretUp, RibbonIcons_Filled.CaretDown]
                                   : [RibbonIcons_Filled.CaretLeft, RibbonIcons_Filled.CaretRight]
            for (let i = 0; i < 2; ++i) {
                const arrow = findChild(bar, i ? "scrollIncrease" : "scrollDecrease")
                verify(!!arrow)
                compare(arrow.width, 18)
                compare(arrow.height, 18)
                compare(arrow.contentItem.iconSource, icons[i])
                compare(arrow.contentItem.color, RibbonTheme.palette.scrollThumb)
                mouseMove(arrow, arrow.width / 2, arrow.height / 2)
                tryCompare(arrow.contentItem, "color", RibbonTheme.palette.scrollHover)
                mousePress(arrow)
                try {
                    verify(arrow.down && !bar.pressed, "Arrow press must not seek the track")
                    compare(arrow.contentItem.color, RibbonTheme.palette.scrollPressed)
                } finally {
                    mouseRelease(arrow)
                }
                fuzzyCompare(bar.position, i ? 0.35 : 0.25, 0.001)
            }
        }
    }
}
