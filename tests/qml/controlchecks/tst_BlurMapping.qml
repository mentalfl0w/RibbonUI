import QtQuick 2.15
import QtQuick.Window 2.15
import QtTest 1.2
import RibbonUIQML 1.3

Item {
    width: 540
    height: 400

    Window {
        id: host
        width: 500
        height: 380
        visible: true
        property Item viewItems: source

        Item {
            id: sourceParent
            y: 210
            Item { id: source; width: 500; height: 100 }
        }
        Item {
            id: barParent
            anchors.fill: parent
            RibbonTabBar { id: tabs; modernStyle: true }
            RibbonBottomBar { id: status; modernStyle: true }
        }
    }

    TestCase {
        name: "BlurMapping"
        when: windowShown && host.visible

        function findBlur(item) {
            if ("effectActive" in item && "targetRect" in item)
                return item
            for (let i = 0; i < item.children.length; ++i) {
                const found = findBlur(item.children[i])
                if (found)
                    return found
            }
            return null
        }

        function test_moveSourceAndBars() {
            const top = findBlur(tabs)
            const bottom = findBlur(status)
            verify(!!top && !!bottom)
            tryCompare(top, "enableEffect", false)
            tryCompare(bottom, "enableEffect", false)
            sourceParent.y = 100
            tryCompare(top, "enableEffect", true)
            compare(top.targetRect, top.mapToItem(source, 0, 0, top.width, top.height))
            sourceParent.y = 300
            tryCompare(top, "enableEffect", false)
            tryCompare(bottom, "enableEffect", true)
            compare(bottom.targetRect, bottom.mapToItem(source, 0, 0, bottom.width, bottom.height))
            sourceParent.x = 520
            tryCompare(bottom, "enableEffect", false)
            sourceParent.x = 0
            tryCompare(bottom, "enableEffect", true)
            barParent.anchors.topMargin = 240
            tryCompare(top, "enableEffect", true)
            compare(top.targetRect, top.mapToItem(source, 0, 0, top.width, top.height))
            host.viewItems = null
            tryCompare(top, "enableEffect", false)
            tryCompare(bottom, "enableEffect", false)
        }
    }
}
