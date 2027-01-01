#pragma once

#include "ribbonwidgettheme.h"
#include <QElapsedTimer>
#include <QTimer>

namespace RibbonUIWidget {

class RibbonAnimation : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(int animationDuration READ animationDuration WRITE setAnimationDuration)
public:
    int animationDuration() const;
    void setAnimationDuration(int ms);
protected:
    explicit RibbonAnimation(QWidget *parent);
    void setAnimating(bool enabled);
    bool animating() const { return active; }
    qreal phase(int extra = 0) const;
    void showEvent(QShowEvent *) override;
    void hideEvent(QHideEvent *) override;
    int duration = 0;
private:
    QTimer timer;
    QElapsedTimer clock;
    bool active = false;
};

class RibbonBusyBar : public RibbonAnimation
{
    Q_OBJECT
    Q_PROPERTY(bool running READ running WRITE setRunning)
    Q_PROPERTY(QColor color READ color WRITE setColor)
    Q_PROPERTY(bool reversed READ reversed WRITE setReversed)
public:
    explicit RibbonBusyBar(QWidget *parent = nullptr);
    bool running() const { return animating(); }
    void setRunning(bool value) { setAnimating(value); }
    QColor color() const { return ink.isValid() ? ink : widgetPalette(this).ink; }
    void setColor(QColor value) { ink = value; update(); }
    void setBarWidth(int value) { bar.setWidth(qMax(1, value)); updateGeometry(); update(); }
    void setBarHeight(int value) { bar.setHeight(qMax(1, value)); updateGeometry(); update(); }
    void setIndicatorSize(QSize value) { dot = value; update(); }
    void setIndicatorNumber(int value) { count = qMax(0, value); update(); }
    bool reversed() const { return reverse; }
    void setReversed(bool value) { reverse = value; update(); }
    QSize sizeHint() const override { return bar + QSize(4, 4); }
protected:
    void paintEvent(QPaintEvent *) override;
private:
    QSize bar{200, 4}, dot{4, 4};
    int count = 5;
    bool reverse = false;
    QColor ink;
};

class RibbonBusyRing : public RibbonAnimation
{
    Q_OBJECT
    Q_PROPERTY(bool running READ running WRITE setRunning)
public:
    explicit RibbonBusyRing(QWidget *parent = nullptr);
    bool running() const { return animating(); }
    void setRunning(bool value) { setAnimating(value); }
    void setRadiusLength(int value) { radius = qMax(1, value); updateGeometry(); update(); }
    void setRadiusWidth(int value) { stroke = qMax(1, value); update(); }
    void setRingWidth(int value) { length = qMax(0, value); update(); }
    void setClockwise(bool value) { clockwise = value; update(); }
    void setReverseColor(bool value) { reverse = value; update(); }
    void setLineNumber(int value) { lines = qMax(0, value); update(); }
    QSize sizeHint() const override { return QSize(radius * 2 + 12, radius * 2 + 12); }
protected:
    void paintEvent(QPaintEvent *) override;
private:
    int radius = 15, stroke = 4, length = 0, lines = 0;
    bool clockwise = true, reverse = false;
};

class RibbonProgressBar : public RibbonAnimation
{
    Q_OBJECT
    Q_PROPERTY(qreal value READ value WRITE setValue NOTIFY valueChanged)
    Q_PROPERTY(bool indeterminate READ indeterminate WRITE setIndeterminate)
    Q_PROPERTY(bool showText READ showText WRITE setShowText)
    Q_PROPERTY(QString text READ text WRITE setText)
public:
    enum LabelPosition { NoLabel, Top, Left, Right, Bottom, Center };
    Q_ENUM(LabelPosition)
    explicit RibbonProgressBar(QWidget *parent = nullptr);
    qreal value() const { return progress; }
    void setValue(qreal value);
    bool indeterminate() const { return animating(); }
    void setIndeterminate(bool value);
    bool showText() const { return drawLabel; }
    void setShowText(bool value) { drawLabel = value; updateGeometry(); update(); }
    QString text() const { return label; }
    void setText(const QString &value) { label = value; updateGeometry(); update(); }
    void setTextLabelPosition(LabelPosition pos) { position = pos; updateGeometry(); update(); }
    void setTextLabelMargin(int value) { margin = value; updateGeometry(); update(); }
    void setBarWidth(int value) {
        track.setWidth(qMax(1, value));
        if (ring)
            track.setHeight(track.width());
        updateGeometry();
        update();
    }
    void setBarHeight(int value) { track.setHeight(qMax(1, value)); updateGeometry(); update(); }
    void setIndicatorColor(QColor value) { fg = value; update(); }
    void setBgColor(QColor value) { bg = value; update(); }
    void setIndeterminateWidth(int value) { blockWidth = value; update(); }
    QSize sizeHint() const override;
signals:
    void valueChanged(qreal value);
protected:
    void paintEvent(QPaintEvent *) override;
    QSize track{200, 6};
    bool ring = false, centered = false;
    qreal stroke = 6;
private:
    QString caption() const;
    LabelPosition placement() const;
    QRect alignedTrack() const;
    QString label;
    QColor fg, bg;
    LabelPosition position = Right;
    bool drawLabel = true;
    int margin = -1, blockWidth = -1;
    qreal progress = 0;
};

class RibbonProgressRing : public RibbonProgressBar
{
    Q_OBJECT
    Q_PROPERTY(qreal ringWidth READ ringWidth WRITE setRingWidth)
    Q_PROPERTY(bool centerInTextLabel READ centerInTextLabel WRITE setCenterInTextLabel)
public:
    explicit RibbonProgressRing(QWidget *parent = nullptr);
    qreal ringWidth() const { return stroke; }
    void setRingWidth(qreal value) { stroke = qMax(0., value); updateGeometry(); update(); }
    bool centerInTextLabel() const { return centered; }
    void setCenterInTextLabel(bool value) { centered = value; updateGeometry(); update(); }
};

class RibbonPageIndicator : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(int count READ count WRITE setCount)
    Q_PROPERTY(int currentIndex READ currentIndex WRITE setCurrentIndex NOTIFY currentIndexChanged)
    Q_PROPERTY(bool showPagination READ showPagination WRITE setShowPagination)
public:
    explicit RibbonPageIndicator(QWidget *parent = nullptr);
    int currentIndex() const { return index; }
    int count() const { return pages; }
    void setCurrentIndex(int value);
    void setCount(int value);
    bool showPagination() const { return numbered; }
    void setShowPagination(bool value) { numbered = value; rebuild(); }
    void setStartWithZero(bool value) { zero = value; rebuild(); }
    void setPageWindow(int headCount, int previewWindow, int tailCount);
    void setPaginationSize(QSize size) { dot = size; rebuild(); }
signals:
    void currentIndexChanged(int index);
protected:
    void keyPressEvent(QKeyEvent *) override;
private:
    void rebuild();
    int pages = 0, index = -1, head = 4, tail = 4, preview = 2;
    QSize dot{12, 12};
    bool numbered = true, zero = false;
};
} // namespace RibbonUIWidget
