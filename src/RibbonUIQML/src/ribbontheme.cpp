#include "ribbontheme.h"
#include <QEvent>
#include <QMetaEnum>
#include <QFontDatabase>
#include <QGuiApplication>
#if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
#include <QStyleHints>
#endif

namespace RibbonUIQML {


using ThemeMode = RibbonThemeType::ThemeMode;

QString RibbonTheme::iconFontFamily() const
{
    // QFontDatabase is application-wide. Every icon uses the same bundled face.
    static const QString family = []() {
        const int id = QFontDatabase::addApplicationFont(
            QStringLiteral(":/qt/qml/RibbonUIQML/resources/FluentSystemIcons-Resizable.ttf"));
        return QFontDatabase::applicationFontFamilies(id).value(0);
    }();
    return family;
}

// Some regular glyphs have no filled partner. Never guess a code point.
int RibbonTheme::filledIcon(int regular) const
{
    static const auto outline = QMetaEnum::fromType<RibbonIconsRegularEnum::RibbonIcons_Regular>();
    static const auto solid = QMetaEnum::fromType<RibbonIconsFilledEnum::RibbonIcons_Filled>();
    const char *name = outline.valueToKey(regular);
    if (!name)
        return regular;
    bool found = false;
    const int glyph = solid.keyToValue(name, &found);
    return found ? glyph : regular;
}

RibbonTheme::RibbonTheme()
{
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    // Qt 5 resolves the Q_PROPERTY type using the spelling in the header.
    qRegisterMetaType<RibbonThemeType::ThemeMode>("RibbonThemeType::ThemeMode");
#endif
    _themeMode = ThemeMode::System;
    _system_themeMode = currentTheme();
    _modernStyle = false;
    _nativeText = true;
    m_lastDark = isDarkMode();

    connect(this, &RibbonTheme::themeModeChanged, this, [this]() {
        const bool dark = isDarkMode();
        if (dark != m_lastDark) {
            m_lastDark = dark;
            emit isDarkModeChanged();
        }
    });
#if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
    connect(QGuiApplication::styleHints(), &QStyleHints::colorSchemeChanged,
            this, &RibbonTheme::refreshSystemTheme);
#endif
    // A palette change may be the only notification on older Qt or when
    // the platform reports Unknown. Never consume the host's event.
    qApp->installEventFilter(this);
    initialBind();
}

bool RibbonTheme::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == qApp && (event->type() == QEvent::ApplicationPaletteChange
                       || event->type() == QEvent::ThemeChange))
        refreshSystemTheme();
    return false;
}

void RibbonTheme::refreshSystemTheme()
{
    const ThemeMode mode = currentTheme();
    if (_system_themeMode == mode)
        return;
    _system_themeMode = mode;
    if (_themeMode == ThemeMode::System)
        emit themeModeChanged();
}

ThemeMode RibbonTheme::currentTheme()
{
#if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
    const auto scheme = QGuiApplication::styleHints()->colorScheme();
    if (scheme == Qt::ColorScheme::Dark)
        return ThemeMode::Dark;
    if (scheme == Qt::ColorScheme::Light)
        return ThemeMode::Light;
#endif
    return RibbonUICore::isDarkPalette(QGuiApplication::palette()) ? ThemeMode::Dark : ThemeMode::Light;
}

bool RibbonTheme::isDarkMode()
{
    return (_themeMode == ThemeMode::System ? _system_themeMode : _themeMode) == ThemeMode::Dark;
}

void RibbonTheme::updateColors(const QColor &accent, bool follow)
{
    if (m_accent == accent && m_follow == follow)
        return;
    m_accent = accent;
    m_follow = follow;
    // Install both modes before notifying bindings, including local mode overrides.
    m_light.m_values = RibbonUICore::Palette::forAccent(false, accent, follow);
    m_dark.m_values = RibbonUICore::Palette::forAccent(true, accent, follow);
    emit m_light.colorsChanged();
    emit m_dark.colorsChanged();
    emit configurationChanged();
}

void RibbonTheme::setAccentColor(const QColor &color)
{
    if (color.isValid() && color.alpha() == 255)
        updateColors(color.toRgb(), m_follow);
}

bool RibbonTheme::applyAccent(const QString &hex)
{
    const QString value = hex.trimmed();
    if (value.size() != 7 || !value.startsWith(QLatin1Char('#')))
        return false;
    const QColor color(value);
    if (!color.isValid())
        return false;
    setAccentColor(color);
    return true;
}

void RibbonTheme::setBorderFollowsAccent(bool follow)
{
    updateColors(m_accent, follow);
}

void RibbonTheme::resetColors()
{
    updateColors(QColor(), true);
}

} // namespace RibbonUIQML
