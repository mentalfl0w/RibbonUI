import QtQuick
import Qt5Compat.GraphicalEffects
import RibbonUIQML 1.3

DropShadow {
    property real shadowOpacity: 0.2
    property color shadowColor: RibbonTheme.isDarkMode ? "white" : "black"
    transparentBorder: true
    // Color.transparent replaces (rather than multiplies) alpha, as required here.
    color: typeof Color !== "undefined" ? Color.transparent(shadowColor, shadowOpacity)
                                        : Qt.rgba(shadowColor.r, shadowColor.g, shadowColor.b, shadowOpacity)
    radius: 8
    horizontalOffset: 0
    verticalOffset: 0
    spread: 0
}
