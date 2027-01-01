#pragma once

#include "ribbonwidgettheme.h"
#include <QGraphicsDropShadowEffect>
#include <QPainterPath>
#include <QPointer>
#include <QTextEdit>
#include <QTimer>
#include <QVariantMap>

namespace RibbonUIWidget {

class RibbonObject : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QStringList propertyNames READ propertyNames WRITE setPropertyNames)
    Q_PROPERTY(QVariantMap properties READ properties NOTIFY propertiesChanged)
public:
    explicit RibbonObject(QObject *parent = nullptr) : QObject(parent) {}
    QStringList propertyNames() const { return names; }
    void setPropertyNames(const QStringList &value) { names = value; }
    QVariantMap properties() const { return values; }
    Q_INVOKABLE void getPropertiesReady();
signals:
    void propertiesChanged();
private:
    QStringList names;
    QVariantMap values;
};

class RibbonIcon : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(int iconSource READ iconSource WRITE setIconSource)
    Q_PROPERTY(int iconSourceFilled READ iconSourceFilled WRITE setIconSourceFilled)
    Q_PROPERTY(int iconSize READ iconSize WRITE setIconSize)
    Q_PROPERTY(bool filled READ isFilled WRITE setFilled)
    Q_PROPERTY(QColor color READ color WRITE setColor)
public:
    explicit RibbonIcon(QWidget *parent = nullptr);
    int iconSource() const { return glyph; }
    void setIconSource(int value) { glyph = value; update(); }
    int iconSourceFilled() const { return alternate; }
    void setIconSourceFilled(int value) { alternate = value; update(); }
    int iconSize() const { return pixels; }
    void setIconSize(int value) { pixels = qMax(value, 1); updateGeometry(); update(); }
    bool isFilled() const { return filled; }
    void setFilled(bool value) { filled = value; update(); }
    QColor color() const { return ink.isValid() ? ink : widgetPalette(this).ink; }
    void setColor(QColor value) { ink = value; update(); }
    QSize sizeHint() const override { return QSize(pixels, pixels); }
protected:
    void paintEvent(QPaintEvent *) override;
private:
    int glyph = 0, alternate = 0, pixels = 20;
    bool filled = false;
    QColor ink;
};

class RibbonText : public QTextEdit
{
    Q_OBJECT
    Q_PROPERTY(QString text READ text WRITE setText)
    Q_PROPERTY(bool viewOnly READ viewOnly WRITE setViewOnly)
public:
    explicit RibbonText(QWidget *parent = nullptr);
    QString text() const { return toPlainText(); }
    bool viewOnly() const { return !isEnabled(); }
    void setViewOnly(bool value) { setEnabled(!value); }
    QSize sizeHint() const override;
protected:
    void changeEvent(QEvent *) override;
    void contextMenuEvent(QContextMenuEvent *) override;
private:
    void sync();
};

class RibbonSurface : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(QColor color READ color WRITE setColor)
    Q_PROPERTY(int radius READ radius WRITE setRadius)
    Q_PROPERTY(QColor borderColor READ borderColor WRITE setBorderColor)
    Q_PROPERTY(qreal borderWidth READ borderWidth WRITE setBorderWidth)
public:
    explicit RibbonSurface(QWidget *parent = nullptr);
    QColor color() const { return fill; }
    void setColor(QColor color) { fill = color; update(); }
    QColor borderColor() const { return stroke; }
    void setBorderColor(QColor color) { stroke = color; update(); }
    qreal borderWidth() const { return thickness; }
    void setBorderWidth(qreal value) { thickness = qMax(0., value); update(); }
    int radius() const { return corners[0]; }
    void setRadius(int value) { setCornerRadii(value, value, value, value); }
    void setCornerRadii(int topLeft, int topRight, int bottomRight, int bottomLeft);
protected:
    virtual void outlineChanged() {}
    QPainterPath outline(qreal inset = 0) const;
    void paintEvent(QPaintEvent *) override;
    void paintBorder(QPainter &painter);
private:
    int corners[4] = {};
    qreal thickness = 0;
    QColor fill = Qt::transparent, stroke = Qt::transparent;
};

class RibbonRectangle : public RibbonSurface
{
    Q_OBJECT
    Q_PROPERTY(bool clipToRadius READ clipToRadius WRITE setClipToRadius)
public:
    explicit RibbonRectangle(QWidget *parent = nullptr);
    QWidget *contentItem() const { return container; }
    void setPadding(QMargins padding);
    bool clipToRadius() const { return clip; }
    void setClipToRadius(bool enabled) { clip = enabled; outlineChanged(); }
protected:
    void resizeEvent(QResizeEvent *) override;
    void outlineChanged() override;
private:
    QWidget *container;
    bool clip = true;
};

class RibbonBlur : public RibbonRectangle
{
    Q_OBJECT
    Q_PROPERTY(int blurRadius READ blurRadius WRITE setBlurRadius)
    Q_PROPERTY(qreal maskOpacity READ maskOpacity WRITE setMaskOpacity)
    Q_PROPERTY(bool enableEffect READ enableEffect WRITE setEnableEffect)
    Q_PROPERTY(QWidget *target READ target WRITE setTarget)
public:
    explicit RibbonBlur(QWidget *parent = nullptr);
    QWidget *target() const { return source; }
    void setTarget(QWidget *widget);
    void setTargetRect(QRect region) { area = region; invalidate(); }
    QRect mappedTargetRect() const;
    int blurRadius() const { return blur; }
    void setBlurRadius(int value) { blur = qMax(0, value); invalidate(); }
    void setMaskColor(QColor color) { tint = color; invalidate(); }
    qreal maskOpacity() const { return opacity; }
    void setMaskOpacity(qreal value) { opacity = qBound(0., value, 1.); invalidate(); }
    bool enableEffect() const { return enabled; }
    void setEnableEffect(bool value) { enabled = value; invalidate(); }
    void setUseSolidBg(bool value) { solid = value; update(); }
    bool effectActive() const;
protected:
    void paintEvent(QPaintEvent *) override;
    bool eventFilter(QObject *, QEvent *) override;
    void showEvent(QShowEvent *) override;
    void hideEvent(QHideEvent *) override;
    void resizeEvent(QResizeEvent *) override;
    void moveEvent(QMoveEvent *) override;
private:
    void invalidate();
    void capture();
    QColor maskColor() const;
    bool enabled = true, solid = true, capturing = false;
    int blur = 32;
    qreal opacity = .5;
    QPointer<QWidget> source;
    QRect area;
    QColor tint;
    QImage image;
    QTimer pending;
};

class RibbonShadow : public QGraphicsDropShadowEffect
{
    Q_OBJECT
    Q_PROPERTY(qreal shadowOpacity READ shadowOpacity WRITE setShadowOpacity)
    Q_PROPERTY(QColor shadowColor READ color WRITE setShadowColor)
public:
    explicit RibbonShadow(QWidget *parent = nullptr);
    qreal shadowOpacity() const { return color().alphaF(); }
    void setShadowOpacity(qreal value);
    void setShadowColor(QColor value);
};
} // namespace RibbonUIWidget
