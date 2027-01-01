import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.11
import QtGraphicalEffects 1.15
import RibbonUIQML 1.3

ToolTip {
    id: control
    delay: 1000
    font.pixelSize: 10
    font.family: Qt.platform.os === "osx" ? "PingFang SC" : "Microsoft YaHei UI"
    contentItem: Text {
        text: control.text
        font: control.font
        color: RibbonTheme.palette.ink
        renderType: RibbonTheme.nativeText ? Text.NativeRendering : Text.QtRendering
    }

    background: Rectangle {
        radius: RibbonTheme.metrics.indicatorRadius
        color: RibbonTheme.modernStyle ? RibbonTheme.palette.tooltip : RibbonTheme.palette.classicTooltip
        layer.enabled: !RibbonTheme.modernStyle
        layer.effect: RibbonShadow{}
        border.color: RibbonTheme.modernStyle ? RibbonTheme.palette.tooltipBorder : RibbonTheme.palette.classicBorder
        border.width: 1
    }
}
