#ifndef RIBBONTHEME_H
#define RIBBONTHEME_H

#include "ribbonsingleton.h"
#include <RibbonUIQML/definitions.h>
#include <RibbonUICore/ribbonstyle.h>

namespace RibbonUIQML {

// Keep the view identity stable, including controls bound to a specific mode.
class RibbonPaletteView : public QObject
{
    Q_OBJECT
    QML_ANONYMOUS
public:
    explicit RibbonPaletteView(const RibbonUICore::Palette &values, QObject *parent)
        : QObject(parent), m_values(values) {}

#define RIBBON_FIXED(role, light, dark) \
    Q_PROPERTY(QColor role READ role CONSTANT FINAL) \
    QColor role() const { return m_values.role; }
#define RIBBON_TINT(role, light, dark) \
    Q_PROPERTY(QColor role READ role NOTIFY colorsChanged FINAL) \
    QColor role() const { return m_values.role; }
    RIBBON_PALETTE_ROLES(RIBBON_FIXED, RIBBON_TINT)
#undef RIBBON_FIXED
#undef RIBBON_TINT

    Q_SIGNAL void colorsChanged();
private:
    friend class RibbonTheme;
    RibbonUICore::Palette m_values;
};

class RibbonMetricsView : public QObject
{
    Q_OBJECT
    QML_ANONYMOUS
    Q_PROPERTY(int controlRadius READ controlRadius CONSTANT FINAL)
    Q_PROPERTY(int menuRadius READ menuRadius CONSTANT FINAL)
    Q_PROPERTY(int panelRadius READ panelRadius CONSTANT FINAL)
    Q_PROPERTY(int indicatorRadius READ indicatorRadius CONSTANT FINAL)
    Q_PROPERTY(int splitRadius READ splitRadius CONSTANT FINAL)
    Q_PROPERTY(int fieldRadius READ fieldRadius CONSTANT FINAL)
    Q_PROPERTY(int pageRadius READ pageRadius CONSTANT FINAL)
public:
    explicit RibbonMetricsView(QObject *parent) : QObject(parent) {}
    int controlRadius() const { return m_values.controlRadius; }
    int menuRadius() const { return m_values.menuRadius; }
    int panelRadius() const { return m_values.panelRadius; }
    int indicatorRadius() const { return m_values.indicatorRadius; }
    int splitRadius() const { return m_values.splitRadius; }
    int fieldRadius() const { return m_values.fieldRadius; }
    int pageRadius() const { return m_values.pageRadius; }
private:
    const RibbonUICore::Metrics m_values{};
};

class RibbonTheme : public QObject
{
    Q_OBJECT
    QML_NAMED_ELEMENT(RibbonTheme)
    QML_SINGLETON

    Q_PROPERTY(QString iconFontFamily READ iconFontFamily CONSTANT FINAL)
    Q_PROPERTY(bool isDarkMode READ isDarkMode NOTIFY isDarkModeChanged FINAL)
    Q_PROPERTY(RibbonPaletteView *palette READ palette NOTIFY isDarkModeChanged FINAL)
    Q_PROPERTY(RibbonPaletteView *lightPalette READ lightPalette CONSTANT FINAL)
    Q_PROPERTY(RibbonPaletteView *darkPalette READ darkPalette CONSTANT FINAL)
    Q_PROPERTY(RibbonMetricsView *metrics READ metrics CONSTANT FINAL)
    Q_PROPERTY(QColor accentColor READ accentColor WRITE setAccentColor NOTIFY configurationChanged FINAL)
    Q_PROPERTY(bool customAccent READ customAccent NOTIFY configurationChanged FINAL)
    Q_PROPERTY(bool borderFollowsAccent READ borderFollowsAccent WRITE setBorderFollowsAccent NOTIFY configurationChanged FINAL)
    Q_PROPERTY_RW(RibbonThemeType::ThemeMode,themeMode)
    Q_PROPERTY_RW(bool,modernStyle)
    Q_PROPERTY_RW(bool,nativeText)

    RIBBON_SINGLETON(RibbonTheme)
public:
    QString iconFontFamily() const;
    Q_INVOKABLE int filledIcon(int regular) const;
    Q_SIGNAL void isDarkModeChanged();
    Q_SIGNAL void configurationChanged();
    bool customAccent() const { return m_accent.isValid(); }
    QColor accentColor() const { return customAccent() ? m_accent : RibbonUICore::Palette::light().windowBorder; }
    bool borderFollowsAccent() const { return m_follow; }
    void setAccentColor(const QColor &color);
    void setBorderFollowsAccent(bool follow);
    Q_INVOKABLE QColor contrastingText(const QColor &fill, const QColor &surface = Qt::white) const
    {
        return RibbonUICore::Palette::contrastingText(fill, surface);
    }
    Q_INVOKABLE void resetColors();
    Q_INVOKABLE bool applyAccent(const QString &hex);
    bool isDarkMode();
    RibbonPaletteView *palette() { return isDarkMode() ? darkPalette() : lightPalette(); }
    RibbonPaletteView *lightPalette() { return &m_light; }
    RibbonPaletteView *darkPalette() { return &m_dark; }
    RibbonMetricsView *metrics() { return &m_metrics; }
#if (QT_VERSION >= QT_VERSION_CHECK(6, 0, 0))
private:
#endif
    RibbonTheme();
private:
    bool eventFilter(QObject *obj, QEvent *event) override;
    bool bindEngine(){return bindEngineBegin();};
    void refreshSystemTheme();
    static RibbonThemeType::ThemeMode currentTheme();

    RibbonThemeType::ThemeMode _system_themeMode;
    void updateColors(const QColor &accent, bool follow);
    QColor m_accent;
    bool m_follow = true;
    bool m_lastDark;
    RibbonPaletteView m_light{RibbonUICore::Palette::light(), this};
    RibbonPaletteView m_dark{RibbonUICore::Palette::dark(), this};
    RibbonMetricsView m_metrics{this};
};
} // namespace RibbonUIQML

#endif // RIBBONTHEME_H
