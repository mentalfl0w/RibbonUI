import QtQuick 2.15
import QtQuick.Controls 2.15
import QtTest 1.2
import RibbonUIQML 1.3

Item {
    id: scene
    width: 820
    height: 620

    Component {
        id: page
        RibbonBackStagePage {}
    }
    Component {
        id: panel
        RibbonBackStageView {
            implicitWidth: scene.width
            implicitHeight: scene.height
            RibbonBackStageMenuItem {
                menuText: "Home"
                type: RibbonBackStageView.MenuItemLocation.Head
                sourceComponent: page
                sourceArgs: ({pageName: "Home"})
            }
            RibbonBackStageMenuItem {
                menuText: "File"
                type: RibbonBackStageView.MenuItemLocation.Head
                sourceComponent: page
                sourceArgs: ({pageName: "File"})
            }
            RibbonBackStageMenuItem {
                menuText: "Search"
                type: RibbonBackStageView.MenuItemLocation.Body
                sourceComponent: page
                sourceArgs: ({pageName: "Search"})
            }
            RibbonBackStageMenuItem {
                menuText: "About"
                type: RibbonBackStageView.MenuItemLocation.Tail
                clickOnly: true
                clickFunc: function() { ++test.actions }
            }
            RibbonBackStageMenuItem {
                menuText: "Settings"
                type: RibbonBackStageView.MenuItemLocation.Tail
                sourceComponent: page
                sourceArgs: ({pageName: "Settings"})
            }
        }
    }

    TestCase {
        id: test
        name: "BackstageNavigation"
        when: windowShown
        property int actions: 0

        function findView(item, section) {
            if (section === undefined ? item instanceof SwipeView :
                    item instanceof ListView && item.type === section)
                return item
            for (let i = 0; i < item.children.length; ++i) {
                const found = findView(item.children[i], section)
                if (found)
                    return found
            }
            return null
        }

        function checkPage(view, menu, row, index, title) {
            tryCompare(menu, "currentIndex", row)
            tryVerify(function() { return menu.currentItem && menu.currentItem.isCurrentMenu })
            tryCompare(view, "currentIndex", index)
            tryVerify(function() { return !!view.currentItem && !!view.currentItem.item })
            const content = view.currentItem.item
            tryCompare(content, "pageName", title)
            // A loaded neighbour may have the right name but be off screen.
            tryVerify(function() {
                return content.visible && content.height > 0 &&
                        Math.abs(content.mapToItem(view, 0, 0).y) < 1
            })
        }

        function choose(menu, row) {
            tryVerify(function() { return !!menu.itemAtIndex(row) })
            const button = menu.itemAtIndex(row)
            tryVerify(function() { return button.mapToItem(scene, 0, 0).x >= 0 })
            mouseClick(button, button.width / 2, button.height / 2)
        }

        function test_selectionAndReopen() {
            const popup = createTemporaryObject(panel, scene)
            verify(!!popup)
            popup.open()
            tryCompare(popup, "opened", true)
            const view = findView(popup.contentItem)
            const head = findView(popup.contentItem, RibbonBackStageView.MenuItemLocation.Head)
            const body = findView(popup.contentItem, RibbonBackStageView.MenuItemLocation.Body)
            const tail = findView(popup.contentItem, RibbonBackStageView.MenuItemLocation.Tail)
            verify(!!view && !!head && !!body && !!tail)
            tryCompare(view, "count", 5)
            checkPage(view, head, 0, 0, "Home")
            choose(tail, 1)
            checkPage(view, tail, 1, 4, "Settings")
            popup.hide()
            tryCompare(popup, "visible", false)
            popup.open()
            tryCompare(popup, "opened", true)
            checkPage(view, tail, 1, 4, "Settings")
            choose(tail, 0)
            tryCompare(test, "actions", 1)
            checkPage(view, tail, 1, 4, "Settings")
            choose(body, 0)
            checkPage(view, body, 0, 2, "Search")
            choose(head, 1)
            checkPage(view, head, 1, 1, "File")
            choose(head, 0)
            checkPage(view, head, 0, 0, "Home")
            popup.hide()
            tryCompare(popup, "visible", false)
        }
    }
}
