import QtQuick 2.15
import QtTest 1.2
import RibbonUIQML 1.3

Item {
    id: scene
    width: 760
    height: 480

    // The bare test window has no application popup overlay.
    RibbonMessageBarGroup { id: group; parent: scene; animationTime: 50 }

    TestCase {
        name: "MessageGroup"
        when: windowShown
        property var list

        function find(item, match) {
            if (match(item))
                return item
            for (let i = 0; i < item.children.length; ++i) {
                const found = find(item.children[i], match)
                if (found)
                    return found
            }
            return null
        }

        function initTestCase() {
            list = find(group, item => item instanceof ListView && item.model === group.messageModel)
            verify(!!list)
        }

        function appendSeven() {
            for (let i = 0; i < 7; ++i)
                group.showMessage(RibbonMessageBar.Info, "Message " + i)
        }

        function checkLatest(index, text) {
            tryCompare(list, "count", index + 1)
            tryCompare(list, "currentIndex", index)
            tryVerify(() => !!list.currentItem && group.currentMessageHeight > 0)
            const bar = find(list.currentItem, item => item instanceof RibbonMessageBar)
            verify(!!bar)
            tryCompare(bar, "text", text)
            compare(group.currentMessageHeight, list.currentItem.height)
        }

        function cleanup() {
            group.clearMessages()
            tryCompare(list, "currentIndex", -1)
            tryCompare(group, "currentMessageHeight", 0)
        }

        function test_expandAndClear() {
            appendSeven()
            checkLatest(6, "Message 6")
            verify(group.folded)
            tryVerify(() => group.height === group.barHeight && group.height > 0)
            const foldedHeight = group.height
            const toggle = find(group, item => item instanceof RibbonButton
                                && item.iconSource === RibbonIcons.TriangleDown)
            verify(!!toggle)
            toggle.checked = false
            toggle.clicked()
            tryCompare(group, "folded", false)
            tryVerify(() => group.height > foldedHeight)
            checkLatest(6, "Message 6")
            group.clearMessages()
            compare(group.messageModel.count, 0)
            tryCompare(group, "folded", true)
            tryCompare(list, "currentIndex", -1)
            tryCompare(group, "currentMessageHeight", 0)
            group.showMessage(RibbonMessageBar.Success, "Ready")
            checkLatest(0, "Ready")
        }

        function test_arrivalBeforeWindowSize() {
            scene.width = 0
            tryCompare(list, "width", 0)
            appendSeven()
            wait(1)
            scene.width = 760
            tryCompare(list, "width", scene.width)
            checkLatest(6, "Message 6")
        }

        function test_rapidReplacement() {
            // Clear while the view may still be creating offscreen delegates.
            for (let i = 0; i < 3; ++i) {
                appendSeven()
                wait(1)
                group.clearMessages()
                compare(group.messageModel.count, 0)
            }
            group.showMessage(RibbonMessageBar.Info, "Last")
            checkLatest(0, "Last")
            wait(group.animationTime * 3)
            checkLatest(0, "Last")
        }
    }
}
