#pragma once

#include <RibbonUICore/ribbonstyle.h>
#include <RibbonUICore/ribbonicons.h>
#include <QIcon>
#include <QWidget>

namespace RibbonUIWidget {

// Theme overrides belong to a subtree. Unconfigured roots follow the system palette.
bool widgetDark(const QWidget *widget);
bool widgetModern(const QWidget *widget);
QColor widgetAccent(const QWidget *widget);
RibbonUICore::Palette widgetPalette(const QWidget *widget);
void setWidgetTheme(QWidget *scope, bool dark, bool modern, QColor accent = {});
QIcon widgetIcon(int codepoint, int pixelSize, const QColor &color, bool filled = false);

class RibbonThemeCenter : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(bool showWindowBorder READ showWindowBorder WRITE setShowWindowBorder)
public:
    explicit RibbonThemeCenter(QWidget *parent = nullptr);
    bool showWindowBorder() const;
    void setShowWindowBorder(bool visible);
    bool applyAccent(const QString &hex);
    void resetColors();
signals:
    void configurationChanged();
protected:
    bool eventFilter(QObject *, QEvent *) override;
    void changeEvent(QEvent *) override;
    void showEvent(QShowEvent *) override;
private:
    void sync();
};
} // namespace RibbonUIWidget
