import QtQuick

// Paint only. The native per-corner path is available from Qt 6.7.
Rectangle {
    property real borderWidth: 0
    property string borderColor: "transparent"
    border.width: Math.max(0, borderWidth)
    border.color: borderColor
}
