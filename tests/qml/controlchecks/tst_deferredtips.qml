import QtQuick 2.15
import QtQuick.Controls 2.15
import QtTest 1.2
import RibbonUIQML 1.3

Item {
    id: scene
    width: 480
    height: 320

    RibbonButton {
        id: action
        x: 24; y: 70
        text: "Open"
        tipText: ""
    }
    RibbonPushButton {
        id: split
        x: 160; y: 70
        text: "Save"
        iconSource: RibbonIcons.Save
        showTooltip: false
        RibbonMenuItem { id: entry; text: "Copy"; showTooltip: false }
    }

    TestCase {
        name: "DeferredTips"
        when: windowShown

        function leave() { mouseMove(scene, 445, 280) }
        function init() {
            leave()
            RibbonTheme.themeMode = RibbonThemeType.Light
        }
        function cleanup() {
            leave()
            entry.menu.close()
            tryCompare(entry.menu, "visible", false)
            split.showTooltip = false
            RibbonTheme.themeMode = RibbonThemeType.Light
        }

        function test_button() {
            const host = action.contentItem
            action.forceActiveFocus(Qt.TabFocusReason)
            mouseMove(action, 8, 8)
            tryCompare(action, "hovered", true)
            compare(host.tipInstance, null)
            action.showTooltip = false
            action.tipText = "Open file"
            compare(host.tipInstance, null)
            action.showTooltip = true
            tryVerify(function() { return !!host.tipInstance })
            const tip = host.tipInstance
            compare(tip.parent, host)
            compare(tip.delay, 1000)
            compare(tip.text, "Open file")
            verify(!tip.visible)

            // Leaving before the original delay expires must cancel the popup.
            leave()
            tryCompare(action, "hovered", false)
            wait(tip.delay + 100)
            verify(!tip.visible)
            mouseMove(action, 8, 8)
            tryCompare(tip, "visible", true)
            compare(host.tipInstance, tip)
            action.tipText = "Open document"
            compare(tip.text, "Open document")
            RibbonTheme.themeMode = RibbonThemeType.Dark
            compare(tip.contentItem.color, RibbonTheme.palette.ink)
            compare(tip.background.radius, RibbonTheme.metrics.indicatorRadius)
            mousePress(action, 8, 8)
            try {
                tryCompare(tip, "visible", false)
            } finally {
                mouseRelease(action, 8, 8)
            }
            action.enabled = false
            verify(!host.tipRequested)
        }

        function test_menuItem() {
            entry.menu.popup(split, 0, split.height)
            tryCompare(entry.menu, "opened", true)
            const host = entry.contentItem.children[0]
            mouseMove(entry, 15, 8)
            tryCompare(entry, "hovered", true)
            compare(host.tipInstance, null)
            entry.showTooltip = true
            tryVerify(function() { return !!host.tipInstance })
            const tip = host.tipInstance
            compare(tip.parent, host)
            compare(tip.delay, 1000)
            compare(tip.text, entry.text)
            tryCompare(tip, "visible", true)
            entry.showTooltip = false
            tryCompare(tip, "visible", false)
        }

        function test_split() {
            const row = split.children[0]
            mouseMove(split, 8, 6)
            compare(row.tipInstance, null)
            split.showTooltip = true
            tryVerify(function() { return !!row.tipInstance })
            const tip = row.tipInstance
            compare(tip.parent, split)
            compare(tip.delay, 1000)
            tryCompare(tip, "visible", true)
            mouseMove(split, split.width - 6, 6)
            compare(row.tipInstance, tip)
            mouseClick(split, split.width - 6, 6)
            tryCompare(entry.menu, "opened", true)
            tryCompare(tip, "visible", false)
            verify(!row.tipRequested)
        }
    }
}
