import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.11
import RibbonUIQML 1.3

MenuSeparator {
    id: control
    property bool isDarkMode: ListView.view && "isDarkMode" in ListView.view
                              ? ListView.view.isDarkMode : RibbonTheme.isDarkMode
    readonly property var ribbonColors: isDarkMode ? RibbonTheme.darkPalette : RibbonTheme.lightPalette
    property string color: isDarkMode ? "#4A4B4C" : "#D1D2D2"
    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset,
                            implicitContentWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset,
                             implicitContentHeight + topPadding + bottomPadding)

    padding: 0
    leftPadding: 10
    rightPadding: leftPadding
    verticalPadding: 0

    contentItem: Rectangle {
        implicitWidth: 230
        implicitHeight: 1
        color: control.color
    }
}
