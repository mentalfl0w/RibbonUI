import QtQuick 2.15
import QtGraphicalEffects 1.15
import RibbonUIQML 1.3

RibbonRectangle {
    id: control
    property bool enableEffect: true
    property int blurRadius: 32
    property Item target: null
    property rect targetRect : Qt.rect(control.x, control.y, control.width, control.height)
    property color maskColor: RibbonTheme.modernStyle ? RibbonTheme.palette.blurTint
                                                     : RibbonTheme.palette.classicBlurTint
    property real maskOpacity: 0.5
    property alias maskBorderColor: mask.borderColor
    property alias maskBorderWidth: mask.borderWidth
    property bool useSolidBg: true
    color: control.useSolidBg ? control.maskColor : 'transparent'

    // mapToItem() alone does not subscribe to moves of either item's ancestors.
    // Only callers of mappedTargetRect() opt in. Explicit targetRect bindings stay intact.
    function _canMap(item) {
        for (let p = item; p; p = p.parent) {
            if (!isFinite(p.x) || !isFinite(p.y) || !isFinite(p.rotation) || !p.scale)
                return false
        }
        return true
    }
    function mappedTargetRect() {
        if (!target || !_canMap(control) || !_canMap(target))
            return Qt.rect(0, 0, 0, 0)
        return control.mapToItem(target, 0, 0, control.width, control.height)
    }

    // Keep the public target binding intact when capture is disabled.
    readonly property bool effectActive: enableEffect && visible && target !== null
                                         && GraphicsInfo.api !== GraphicsInfo.Software
                                         && width > 0 && height > 0
                                         && (maskOpacity < 1 || maskColor.a < 1)

    Loader {
        anchors.fill: parent
        active: control.effectActive
        sourceComponent: Item {
            ShaderEffectSource {
                id: capture
                anchors.fill: parent
                sourceItem: control.target
                sourceRect: control.targetRect
                visible: control.blurRadius <= 0
            }
            GaussianBlur {
                anchors.fill: parent
                visible: control.blurRadius > 0
                radius: Math.max(0, control.blurRadius)
                deviation: 8
                // Constant across transitions to avoid changing shaders.
                samples: 24
                source: capture
            }
        }
    }

    RibbonSurface {
        id: mask
        anchors.fill: parent
        color: control.maskColor
        opacity: control.maskOpacity
        radius: control.radius
        topLeftRadius: control.topLeftRadius
        bottomLeftRadius: control.bottomLeftRadius
        topRightRadius: control.topRightRadius
        bottomRightRadius: control.bottomRightRadius
    }
}
