import QtQuick 2.15
import QtQuick.Controls 2.15
import QtTest 1.2
import RibbonUIQML 1.3

Item {
    id: scene
    width: 760
    height: 540

    Loader {
        id: delayed
        asynchronous: true
        active: false
        sourceComponent: Rectangle { x: 160; y: 150; width: 150; height: 40 }
    }
    Rectangle { id: shared; x: 60; y: 440; width: 180; height: 40 }
    RibbonTour {
        id: tour
        property string events: ""
        RibbonTourItem {
            title: "Async"
            text: "Wait for the input page"
            target: delayed.item
            enterFunc: function() { tour.events += "A" }
            exitFunc: function() { tour.events += "a" }
        }
        RibbonTourItem {
            title: "Shared"
            text: "First step"
            target: shared
            enterFunc: function() { tour.events += "B" }
            exitFunc: function() { tour.events += "b" }
        }
        RibbonTourItem {
            title: "Shared"
            text: "Second step"
            target: shared
            enterFunc: function() { tour.events += "C" }
            exitFunc: function() { tour.events += "c" }
        }
    }

    TestCase {
        name: "TourTargets"
        when: windowShown

        function init() {
            tour.events = ""
            tour.open()
            tryCompare(tour, "opened", true)
            compare(tour.currentIndex, 0)
            verify(!tour.currentTarget)
            compare(tour.events, "")
        }

        function cleanup() {
            tour.close()
            tryCompare(tour, "visible", false)
            delayed.active = false
        }

        function button(item, title) {
            if (item instanceof RibbonButton && item.text === title)
                return item
            for (let i = 0; i < item.children.length; ++i) {
                const found = button(item.children[i], title)
                if (found)
                    return found
            }
            return null
        }

        function test_lateTarget() {
            delayed.active = true
            tryCompare(tour, "events", "A")
            compare(tour.currentTarget, delayed.item)
            tour.currentIndex++
            tryCompare(tour, "events", "AaB")
            tour.currentIndex--
            tryCompare(tour, "events", "AaBbA")
            tour.close()
            tryCompare(tour, "events", "AaBbAa")
        }

        function test_skipAndShareTarget() {
            const next = button(tour.contentItem, qsTranslate("RibbonTour", "Next"))
            const previous = button(tour.contentItem, qsTranslate("RibbonTour", "Previous"))
            verify(!!next && !!previous)
            next.clicked()
            tryCompare(tour, "events", "B")
            delayed.active = true
            tryCompare(delayed, "status", Loader.Ready)
            compare(tour.currentTarget, shared)
            next.clicked()
            tryCompare(tour, "events", "BbC")
            previous.clicked()
            tryCompare(tour, "events", "BbCcB")
            tour.close()
            tryCompare(tour, "events", "BbCcBb")
        }

        function test_closeWhileWaiting() {
            tour.close()
            delayed.active = true
            tryCompare(delayed, "status", Loader.Ready)
            tryCompare(tour, "visible", false)
            compare(tour.events, "")
            tour.open()
            tour.close()
            tryCompare(tour, "visible", false)
            compare(tour.events, "")
            tour.open()
            tryCompare(tour, "opened", true)
            compare(tour.events, "A")
        }
    }
}
