#ifndef RIBBONSTYLE_H
#define RIBBONSTYLE_H

#include <QColor>
#include <QPalette>
#include <cmath>

namespace RibbonUICore {

// Values are in logical pixels. Qt applies the device pixel ratio at paint time.
struct Metrics
{
    int controlRadius = 5;
    int menuRadius = 4;
    int panelRadius = 10;
    int indicatorRadius = 3;
    int splitRadius = 3;
    int fieldRadius = 4;
    int pageRadius = 10;
};

// Word defaults sampled for RibbonUI 1.1.1. Columns are role, light RGB, dark RGB.
// TINT roles can change at runtime. FIXED roles change only with the mode.
#define RIBBON_PALETTE_ROLES(FIXED, TINT) \
    FIXED(canvas, 0xEFF0F2, 0x171717) \
    FIXED(panel, 0xFFFFFF, 0x262626) \
    FIXED(field, 0xFFFFFF, 0x383838) \
    FIXED(stroke, 0xD1D1D0, 0x595959) \
    FIXED(line, 0xD4D4D4, 0x525252) \
    FIXED(ink, 0x000000, 0xFFFFFF) \
    FIXED(muted, 0x5F5F5F, 0xC4C4C4) \
    TINT(accent, 0x2E4C93, 0x8AAAEB) \
    TINT(onAccent, 0xFFFFFF, 0x152442) \
    TINT(checked, 0xCCCBCB, 0x424242) \
    FIXED(hover, 0xECEAE9, 0x818181) \
    FIXED(pressed, 0xCCCBCB, 0x424242) \
    FIXED(disabled, 0x838383, 0x949494) \
    FIXED(mark, 0x797979, 0xB4B4B4) \
    TINT(brand, 0x2C59B7, 0x282828) \
    TINT(onBrand, 0xFFFFFF, 0xFFFFFF) \
    FIXED(flatHover, 0xB0B0B1, 0x5E5D5D) \
    FIXED(flatPressed, 0x9D9B9B, 0x5C5C5C) \
    FIXED(buddyHover, 0xE1E1E1, 0x383838) \
    TINT(menuHighlight, 0x506BBD, 0x2A4299) \
    FIXED(fieldStroke, 0xB9B9B8, 0x5E5F5E) \
    FIXED(ribbon, 0xF4F5F3, 0x2D2D2D) \
    TINT(sliderFill, 0x5DA3E8, 0x8AAAEB) \
    FIXED(sliderTrack, 0x8F8F8F, 0x7C7C7C) \
    FIXED(sliderThumb, 0xEDEEEE, 0xA1A2A1) \
    TINT(windowBorder, 0x2C59B7, 0x7A7A7A) \
    TINT(primary, 0x2C59B7, 0x8AAAEB) \
    TINT(onPrimary, 0xFFFFFF, 0x152442) \
    TINT(selection, 0xBECDE8, 0x4F5E7F) \
    TINT(fieldFocus, 0x486495, 0x869CCD) \
    TINT(checkFill, 0x2143AB, 0x2143AB) \
    TINT(onCheckFill, 0xFFFFFF, 0xFFFFFF) \
    TINT(radioFill, 0x2C59B7, 0x658EE5) \
    TINT(classicRadioFill, 0x2E4FB1, 0x2E4BB3) \
    TINT(flatChecked, 0x9D9B9B, 0x5C5C5C) \
    FIXED(menuPanel, 0xE8E9E9, 0x303131) \
    FIXED(buttonFace, 0xFFFFFF, 0x626262) \
    FIXED(buttonStroke, 0xD2D1CE, 0x7F7F7F) \
    FIXED(splitHover, 0xD8D9D9, 0x414140) \
    FIXED(splitPressed, 0xBCBCBC, 0x5B5B5C) \
    FIXED(blurTint, 0xF5F5F5, 0x292929) \
    FIXED(classicBlurTint, 0xFFFFFF, 0x212629) \
    FIXED(classicBorder, 0xB5B4B5, 0x5C5D5D) \
    FIXED(tooltip, 0xFFFFFF, 0x000000) \
    FIXED(tooltipBorder, 0x616161, 0xADADAD) \
    FIXED(classicTooltip, 0xE0E0E2, 0x2C2C29) \
    TINT(tourHighlight, 0x2C59B7, 0x3B69DA) \
    TINT(backstageBrand, 0x365695, 0x363636) \
    TINT(backstageSelected, 0x5882BB, 0x779CDB) \
    TINT(backstageIndicator, 0x1651AA, 0x82ABF1) \
    TINT(tabHighlight, 0x355795, 0xFFFFFF) \
    TINT(styleSwitch, 0x334668, 0x334668) \
    TINT(messageSent, 0x4397F7, 0x2F2F2F) \
    TINT(tableFocus, 0x3A714A, 0x3A714A) \
    TINT(pageOutline, 0xB5B4B5, 0x5C5D5D) \
    FIXED(progressTrack, 0xEFEFEF, 0x6C6C6C) \
    FIXED(scrollThumb, 0x707070, 0x999999) \
    FIXED(scrollTrack, 0xF5F5F5, 0x141414) \
    FIXED(scrollHover, 0x424242, 0xD6D6D6) \
    FIXED(scrollPressed, 0x333333, 0xE5E5E5) \
    TINT(switchFill, 0x2850A4, 0x8AAAEB) \
    TINT(onSwitchFill, 0xFFFFFF, 0x000000) \
    TINT(link, 0x255999, 0x7EB6F1) \
    TINT(linkHover, 0x1A4474, 0x91C5FA)

struct Palette
{
#define RIBBON_FIXED(role, light, dark) QColor role;
#define RIBBON_TINT RIBBON_FIXED
    RIBBON_PALETTE_ROLES(RIBBON_FIXED, RIBBON_TINT)
#undef RIBBON_TINT
#undef RIBBON_FIXED

    static Palette light() { return defaults(false); }
    static Palette dark() { return defaults(true); }

    // Compare the two sRGB contrast ratios after compositing a translucent fill.
    static QColor contrastingText(const QColor &fill, const QColor &surface = Qt::white)
    {
        const QColor background = fill.alpha() == 255 ? fill : mix(surface, fill, fill.alphaF());
        const double level = luminance(background) + 0.05;
        return level / 0.05 >= 1.05 / level ? QColor(Qt::black) : QColor(Qt::white);
    }

    // A null seed preserves the independently sampled colours, including the
    // neutral dark outline. An explicit seed can be shared by Quick and Widgets.
    static Palette forAccent(bool darkMode, const QColor &seed, bool tintBorder = true)
    {
        Palette p = defaults(darkMode);
        if (!seed.isValid() || seed.alpha() != 255)
            return p;

        const QColor white(Qt::white), black(Qt::black);
        const QColor base = seed.toRgb();
        const QColor ui = readable(base, p.ribbon, 3.2);
        const QColor solid = readable(base, white, 4.6);
        const QColor ink = readable(base, p.ribbon, 4.6);
        p.accent = p.primary = p.radioFill = p.classicRadioFill = ui;
        p.onAccent = p.onPrimary = contrastingText(ui);
        p.menuHighlight = p.styleSwitch = solid;
        p.checkFill = readable(base, p.panel, 3.1);
        p.onCheckFill = contrastingText(p.checkFill);
        p.sliderFill = p.tabHighlight = ink;
        p.fieldFocus = readable(base, p.field, 3.2);
        p.selection = mix(p.field, ui, darkMode ? 0.32 : 0.25);
        p.checked = p.flatChecked = mix(p.ribbon, ui, darkMode ? 0.32 : 0.18);
        p.brand = darkMode ? mix(p.canvas, solid, 0.44) : solid;
        p.onBrand = white;
        p.backstageBrand = mix(p.brand, black, 0.14);
        const QColor sidebar = darkMode ? p.backstageBrand : p.panel;
        p.backstageSelected = readable(base, sidebar, 4.6);
        p.backstageIndicator = readable(base, sidebar, 3.2);
        p.tableFocus = p.pageOutline = p.tourHighlight = ui;
        // A switch has its own outline and label. Keep the seed closer to the
        // chosen color than the brighter accent used for a thin tab underline.
        p.switchFill = readable(base, p.canvas, 3.0);
        p.onSwitchFill = contrastingText(p.switchFill);
        p.link = readable(base, p.panel, 4.6);
        p.linkHover = mix(p.link, p.ink, 0.20);
        p.messageSent = darkMode ? mix(p.panel, ui, 0.25) : mix(white, solid, 0.55);
        if (tintBorder)
            p.windowBorder = p.switchFill;
        return p;
    }

private:
    static Palette defaults(bool darkMode)
    {
        return {
#define RIBBON_FIXED(role, light, dark) QColor(darkMode ? dark : light),
#define RIBBON_TINT RIBBON_FIXED
            RIBBON_PALETTE_ROLES(RIBBON_FIXED, RIBBON_TINT)
#undef RIBBON_TINT
#undef RIBBON_FIXED
        };
    }

    static QColor mix(const QColor &a, const QColor &b, double fraction)
    {
        const auto blend = [fraction](int x, int y) { return qRound(x + (y - x) * fraction); };
        return QColor(blend(a.red(), b.red()), blend(a.green(), b.green()), blend(a.blue(), b.blue()));
    }

    static double luminance(const QColor &c)
    {
        const auto linear = [](double v) {
            return v <= 0.04045 ? v / 12.92 : std::pow((v + 0.055) / 1.055, 2.4);
        };
        return 0.2126 * linear(c.redF()) + 0.7152 * linear(c.greenF()) + 0.0722 * linear(c.blueF());
    }

    static double contrast(const QColor &a, const QColor &b)
    {
        const double x = luminance(a) + 0.05, y = luminance(b) + 0.05;
        return x > y ? x / y : y / x;
    }

    // Keep the requested hue whenever possible. This runs only on colour changes.
    static QColor readable(const QColor &color, const QColor &background, double minimum)
    {
        if (contrast(color, background) >= minimum)
            return color;
        const QColor end(luminance(background) > 0.18 ? Qt::black : Qt::white);
        double low = 0, high = 1;
        for (int i = 0; i < 10; ++i) {
            const double mid = (low + high) / 2;
            if (contrast(mix(color, end, mid), background) >= minimum)
                high = mid;
            else
                low = mid;
        }
        return mix(color, end, high);
    }
};

// Also used when the platform cannot report an explicit color scheme.
inline bool isDarkPalette(const QPalette &palette)
{
    const QColor window = palette.color(QPalette::Window);
    return 0.2126 * window.redF() + 0.7152 * window.greenF() + 0.0722 * window.blueF() < 0.5;
}

} // namespace RibbonUICore

#endif // RIBBONSTYLE_H
