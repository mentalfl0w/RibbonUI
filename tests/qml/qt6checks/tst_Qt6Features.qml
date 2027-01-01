import QtQuick
import QtTest
import RibbonUIQML 1.3

Item {
    width: 360
    height: 230
    RibbonShadow {
        id: effect
        shadowColor: "#44336eaf"
        shadowOpacity: 0.8
    }
    RibbonPushButton {
        RibbonMenuItem { id: action; text: "Open" }
    }
    TestCase {
        name: "Qt6Features"
        when: windowShown
        function test_shadow() {
            compare(effect.color, Qt.rgba(0x33/255, 0x6e/255, 0xaf/255, 0.8))
            console.log("native Color", typeof Color !== "undefined")
        }
        function test_menu() {
            verify(!!action.menu)
            const supported = "separatorsCollapsible" in action.menu
            console.log("native separators", supported)
            if (supported)
                compare(action.menu.separatorsCollapsible, true)
        }
    }
}
