import QtQuick 2.15
import QtQuick.Controls 2.15
import QtTest 1.2
import RibbonUIQML 1.3

Item {
    width: 460
    height: 180
    SwipeView {
        id: pages
        anchors.fill: parent
        interactive: false
        RibbonTabPage {
            id: first
            RibbonTabGroup { width: 100; text: "Group A" }
            RibbonTabGroup { width: 140; text: "Group B" }
            RibbonTabGroup { width: 75; text: "Group C" }
        }
        RibbonTabPage {
            id: second
            RibbonTabGroup { width: 210; text: "Input" }
        }
        RibbonTabPage {
            id: third
            preloadDelay: 1500
            property int loads: 0
            onContainerItemUpdated: ++loads
            RibbonTabGroup { width: 120; text: "Progress" }
        }
    }

    TestCase {
        name: "TabLoading"
        when: windowShown

        function checkWidths() {
            tryVerify(function() { return !!first.contentItem })
            tryCompare(first.contentItem, "width", 315)
            const expected = [100, 140, 75]
            for (let n = 0; n < expected.length; ++n) {
                const group = first.getItem(n)
                compare(group.width, expected[n])
                compare(group.height, pages.height)
                compare(group.parent.width, group.width)
            }
        }
        function test_activation() {
            checkWidths()
            tryVerify(function() { return !!second.contentItem })
            verify(!third.contentItem)
            pages.setCurrentIndex(1)
            verify(!third.contentItem)
            pages.setCurrentIndex(0)
            wait(third.preloadDelay + 50)
            compare(third.loads, 0)

            pages.setCurrentIndex(1)
            pages.setCurrentIndex(2)
            // Selecting a deferred page immediately must bypass its timer.
            verify(!!third.contentItem)
            tryCompare(third, "loads", 1)
            const item = third.getItem(0)
            pages.setCurrentIndex(1)
            compare(third.getItem(0), item)
            checkWidths()
            pages.setCurrentIndex(0)
            tryVerify(function() { return !third.contentItem })

            third.preloadDelay = 80
            pages.setCurrentIndex(1)
            tryCompare(third, "loads", 2)
            compare(third.getItem(0).width, 120)
            pages.setCurrentIndex(0)
            tryVerify(function() { return !third.contentItem })
            checkWidths()
        }
    }
}
