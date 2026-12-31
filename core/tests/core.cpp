#include "ribbonstyle.h"
#include "ribboncommand.h"

static_assert(Ribbon::codepoint(Ribbon::Icon::Save) == 60629);
static_assert(Ribbon::codepoint(Ribbon::FilledIcon::Save) == 60628);
static_assert(Ribbon::codepoint(Ribbon::Icon::PresenceUnknown) == 60463);

int main()
{
    const auto light = Ribbon::Palette::light();
    const auto dark = Ribbon::Palette::dark();
    if (light.panel != QColor(0xFFFFFF) || dark.accent != QColor(0x8AAAEB))
        return 1;
    if (light.windowBorder != QColor(0x2C59B7) || dark.windowBorder != QColor(0x7A7A7A)
        || Ribbon::Palette::forAccent(true, QColor()).fieldFocus != dark.fieldFocus)
        return 7;
    for (bool night : {false, true}) {
        const auto original = night ? dark : light;
        for (const QColor &seed : {QColor(0xFFFFFF), QColor(Qt::black), QColor(0x217346), QColor(0xFFE820)}) {
            const auto tint = Ribbon::Palette::forAccent(night, seed);
            const auto fixed = Ribbon::Palette::forAccent(night, seed, false);
            if (tint.stroke != original.stroke || tint.field != original.field
                || fixed.windowBorder != original.windowBorder || fixed.accent != tint.accent
                || tint.selection == original.selection || tint.windowBorder == original.canvas
                || tint.menuHighlight == QColor(Qt::white) || tint.checkFill == tint.onCheckFill)
                return 8;
        }
    }
    const auto teal = Ribbon::Palette::forAccent(true, QColor(0x007E83));
    if (teal.switchFill != QColor(0x007E83) || teal.onSwitchFill != Qt::white
        || Ribbon::Palette::forAccent(true, QColor(0x007E83), false).switchFill != teal.switchFill)
        return 9;
    for (int gray = 0; gray < 256; ++gray) {
        if (Ribbon::Palette::contrastingText(QColor(gray, gray, gray))
            != QColor(gray < 118 ? Qt::white : Qt::black))
            return 10;
    }
    const QColor tint(0, 0, 255, 64);
    if (Ribbon::Palette::contrastingText(tint, Qt::white) != Qt::black
        || Ribbon::Palette::contrastingText(tint, Qt::black) != Qt::white
        || Ribbon::Palette::contrastingText(QColor(0xFFA500)) != Qt::black
        || Ribbon::Palette::contrastingText(QColor(0x0000FF)) != Qt::white)
        return 11;
    QPalette palette;
    palette.setColor(QPalette::Window, dark.canvas);
    if (!Ribbon::isDarkPalette(palette))
        return 2;
    palette.setColor(QPalette::Window, light.canvas);
    if (Ribbon::isDarkPalette(palette))
        return 3;

    const Ribbon::Metrics metrics;
    if (metrics.controlRadius != 5 || metrics.menuRadius != 4
        || metrics.panelRadius != 10 || metrics.indicatorRadius != 3
        || metrics.splitRadius != 3 || metrics.fieldRadius != 4 || metrics.pageRadius != 10)
        return 4;

    for (const auto &p : {light, dark}) {
        if (p.flatPressed == p.flatHover || p.buddyHover == p.flatHover
            || p.ribbon == p.canvas || p.sliderTrack == p.sliderThumb
            || p.sliderFill == p.sliderTrack || p.fieldStroke == p.field)
            return 6;
    }

    Ribbon::Command cmd(QStringLiteral("save"), QStringLiteral("Save"), Ribbon::Icon::Save);
    cmd.enabled = false;
    cmd.checkable = cmd.checked = true;
    const auto values = cmd.toVariantMap();
    if (values.value(QStringLiteral("iconSource")).toInt() != 60629
        || values.value(QStringLiteral("enabled")).toBool()
        || !values.value(QStringLiteral("checked")).toBool())
        return 5;
    return 0;
}
