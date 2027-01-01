import QtQuick 2.15
import QtQuick.Controls 2.15
import QtTest 1.2
import RibbonUIQML 1.3

Item {
    id: scene
    width: 740
    height: 540

    Rectangle {
        id: target
        x: 160
        y: 280
        width: 180
        height: 40
        color: "#2b579a"
    }
    RibbonTour {
        id: tour
        property int entries: 0
        property int exits: 0
        RibbonTourItem {
            title: "Tab bar"
            text: "Test a delayed refresh"
            target: scene.targetItem
            enterFunc: function() { ++tour.entries }
            exitFunc: function() {
                ++tour.exits
                // An exit callback can request repositioning before another step.
                tour.refresh(180)
            }
        }
    }
    readonly property Item targetItem: target
    RibbonTabBar {
        id: bar
        RibbonTabPage {
            id: pageA
            title: "First"
            RibbonTabGroup { text: "A"; width: 110 }
        }
        RibbonTabPage {
            id: pageB
            title: "Second"
            preloadDelay: 30
            RibbonTabGroup { text: "B"; width: 170 }
        }
    }
    TestCase {
        name: "GraphicsLifetime"
        when: windowShown

        function captures(item) {
            if (!item || !item.visible)
                return 0
            let n = item instanceof ShaderEffectSource && item.sourceItem === target ? 1 : 0
            for (let i = 0; i < item.children.length; ++i)
                n += captures(item.children[i])
            return n
        }
        function count() { return captures(scene.Overlay.overlay) }

        function visibleOverlays() {
            const items = scene.Overlay.overlay.children
            let n = 0
            for (let i = 0; i < items.length; ++i)
                if (items[i].visible) ++n
            return n
        }

        function test_tourCleanup() {
            const before = visibleOverlays()
            compare(count(), 0)
            tour.open()
            tryCompare(tour, "opened", true)
            tryCompare(tour, "entries", 1)
            tryVerify(function() { return count() === 1 })
            tour.refresh(230)
            tour.close()
            tryCompare(tour, "visible", false)
            wait(320)
            compare(tour.exits, 1)
            compare(count(), 0)
            compare(visibleOverlays(), before)
            tour.refresh(25)
            wait(70)
            compare(count(), 0)
            compare(visibleOverlays(), before)

            tour.open()
            tryCompare(tour, "opened", true)
            tryCompare(tour, "entries", 2)
            tour.refresh(80)
            tryVerify(function() { return count() === 1 })
            tour.close()
            tryCompare(tour, "visible", false)
            wait(240)
            compare(count(), 0)
            compare(visibleOverlays(), before)
            compare(tour.exits, 2)
        }

        function test_delayedPage() {
            bar.setPage(0)
            tryVerify(function() { return !!pageB.contentItem })
            const viewport = pageB.SwipeView.view.contentItem
            compare(viewport.highlightResizeDuration, 0)
            compare(viewport.highlightMoveDuration, 250)
            const item = pageB.getItem(0)
            tryCompare(item, "width", 170)
            tryCompare(item, "visible", false)
            bar.setPage(1)
            tryCompare(item, "visible", true)
            tryVerify(function() { return Math.abs(viewport.contentX - pageB.x) < 1 })
            bar.setPage(0)
            // The outgoing page must not vanish at the start of the slide.
            if (viewport.contentX > pageA.x + 1)
                verify(item.visible)
            tryCompare(item, "visible", false)
            compare(pageB.getItem(0), item)
            compare(item.width, 170)
        }
    }
}
