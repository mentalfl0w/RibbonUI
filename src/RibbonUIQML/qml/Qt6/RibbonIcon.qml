import QtQuick
import QtQuick.Controls
import RibbonUIQML 1.3

Text {
    property int iconSource
    property int iconSize: 20
    property bool filled: false
    property int iconSourceFilled
    clip: true

    color: RibbonTheme.palette.ink
    id:text_icon
    font.family: RibbonTheme.iconFontFamily
    font.pixelSize: iconSize
    horizontalAlignment: Text.AlignHCenter
    verticalAlignment: Text.AlignVCenter
    renderType: RibbonTheme.nativeText ? Text.NativeRendering : Text.QtRendering
    text: String.fromCharCode(!filled ? iconSource : iconSourceFilled > 0
                              ? iconSourceFilled : RibbonTheme.filledIcon(iconSource))

}
