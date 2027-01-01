import QtQuick 2.15
import QtTest 1.2
import RibbonUIQML 1.3

Item {
    id: scene
    width: 480
    height: 300

    Component { id: label; RibbonText { width: 200; height: 32 } }
    Component { id: field; RibbonLineEdit { width: 200; height: 32 } }
    Component { id: multi; RibbonTextEdit { width: 200 } }

    TestCase {
        name: "DeferredTextMenus"
        when: windowShown

        function init() { RibbonTheme.themeMode = RibbonThemeType.Light }
        function cleanup() { scene.forceActiveFocus() }

        function makeEditor(factory) {
            const control = createTemporaryObject(factory, scene, {
                x: 20, y: 20, text: "RibbonUI"
            })
            verify(!!control)
            return control
        }
        function openMenu(editor) {
            mouseClick(editor, 10, 8, Qt.RightButton)
            const menu = findChild(editor, "ribbonTextMenu")
            verify(!!menu)
            tryCompare(menu, "opened", true)
            compare(menu.inputItem, editor)
            compare(menu.parent, editor)
            compare(menu.count, 4)
            return menu
        }

        function test_firstUse_data() {
            return [
                {tag: "label", factory: label, readOnly: true},
                {tag: "line", factory: field, readOnly: false},
                {tag: "multi", factory: multi, readOnly: false}
            ]
        }
        function test_firstUse(data) {
            const control = makeEditor(data.factory)
            const editor = data.factory === multi ? control.textedit : control
            editor.forceActiveFocus()
            editor.select(0, 6)
            compare(editor.selectedText, "Ribbon")
            verify(!findChild(editor, "ribbonTextMenu"))

            const menu = openMenu(editor)
            compare(editor.persistentSelection, true)
            compare(editor.selectedText, "Ribbon")
            compare(menu.itemAt(0).visible, !data.readOnly)
            verify(menu.itemAt(1).visible)
            compare(menu.isDarkMode, false)
            RibbonTheme.themeMode = RibbonThemeType.Dark
            tryCompare(menu, "isDarkMode", true)
            menu.close()
            tryCompare(menu, "visible", false)
            tryCompare(editor, "activeFocus", true)
            compare(editor.persistentSelection, false)

            compare(openMenu(editor), menu)
            editor.text = "Updated"
            tryCompare(menu, "visible", false)
        }

        function test_viewOnly() {
            const control = makeEditor(label)
            control.viewOnly = true
            mouseClick(scene, 30, 28, Qt.RightButton)
            verify(!findChild(control, "ribbonTextMenu"))
            control.viewOnly = false
            const menu = openMenu(control)
            menu.close()
            tryCompare(menu, "visible", false)
        }

        function test_passwordAndLocalTheme() {
            const control = makeEditor(field)
            control.echoMode = TextInput.Password
            mouseClick(control, 10, 8, Qt.RightButton)
            verify(!findChild(control, "ribbonTextMenu"))
            control.echoMode = TextInput.Normal
            control.isDarkMode = true
            const menu = openMenu(control)
            compare(menu.isDarkMode, true)
            control.isDarkMode = false
            tryCompare(menu, "isDarkMode", false)
            menu.close()
            tryCompare(menu, "visible", false)
            control.echoMode = TextInput.Password
            mouseClick(control, 10, 8, Qt.RightButton)
            verify(!menu.visible)
        }
    }
}
