import QtQuick 2.15

// Older Qt versions only need a canvas for unequal corner radii.
Loader {
    id: surface
    property color color
    property real radius: 0
    property real topLeftRadius: radius
    property real topRightRadius: radius
    property real bottomLeftRadius: radius
    property real bottomRightRadius: radius
    property real borderWidth: 0
    property string borderColor: "transparent"

    sourceComponent: topLeftRadius === topRightRadius
                     && topLeftRadius === bottomLeftRadius
                     && topLeftRadius === bottomRightRadius
                     && Number.isInteger(borderWidth) ? uniform : asymmetric

    Component {
        id: uniform
        Rectangle {
            color: surface.color
            radius: Math.max(0, surface.topLeftRadius)
            border.color: surface.borderColor
            border.width: Math.max(0, surface.borderWidth)
        }
    }

    Component {
        id: asymmetric
        Canvas {
            id: canvas
            antialiasing: true
            Connections {
                target: surface
                function onColorChanged() { canvas.requestPaint() }
                function onBorderColorChanged() { canvas.requestPaint() }
                function onBorderWidthChanged() { canvas.requestPaint() }
                function onTopLeftRadiusChanged() { canvas.requestPaint() }
                function onTopRightRadiusChanged() { canvas.requestPaint() }
                function onBottomLeftRadiusChanged() { canvas.requestPaint() }
                function onBottomRightRadiusChanged() { canvas.requestPaint() }
            }
            onWidthChanged: requestPaint()
            onHeightChanged: requestPaint()
            onPaint: {
                var ctx = getContext("2d")
                ctx.clearRect(0, 0, width, height)
                var maxRadius = Math.max(0, Math.min(width, height) / 2)
                var tl = Math.min(maxRadius, Math.max(0, surface.topLeftRadius))
                var tr = Math.min(maxRadius, Math.max(0, surface.topRightRadius))
                var bl = Math.min(maxRadius, Math.max(0, surface.bottomLeftRadius))
                var br = Math.min(maxRadius, Math.max(0, surface.bottomRightRadius))
                ctx.beginPath()
                ctx.moveTo(tl, 0)
                ctx.lineTo(width - tr, 0)
                if (tr > 0) ctx.arc(width - tr, tr, tr, -Math.PI / 2, 0)
                ctx.lineTo(width, height - br)
                if (br > 0) ctx.arc(width - br, height - br, br, 0, Math.PI / 2)
                ctx.lineTo(bl, height)
                if (bl > 0) ctx.arc(bl, height - bl, bl, Math.PI / 2, Math.PI)
                ctx.lineTo(0, tl)
                if (tl > 0) ctx.arc(tl, tl, tl, Math.PI, 1.5 * Math.PI)
                ctx.closePath()
                ctx.fillStyle = surface.color
                ctx.fill()
                if (surface.borderWidth > 0) {
                    ctx.save()
                    ctx.clip()
                    ctx.lineWidth = 2 * surface.borderWidth
                    ctx.strokeStyle = surface.borderColor
                    ctx.stroke()
                    ctx.restore()
                }
            }
        }
    }
}
