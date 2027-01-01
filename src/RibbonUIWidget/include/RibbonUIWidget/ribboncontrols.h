#pragma once

#include <QCheckBox>
#include <QColor>
#include <QLineEdit>
#include <QRadioButton>
#include <QVariantAnimation>

namespace RibbonUIWidget {

class RibbonCheckBox : public QCheckBox
{
    Q_OBJECT
public:
    explicit RibbonCheckBox(QWidget *parent = nullptr);
    void setTextOnLeft(bool enabled) { textOnLeft = enabled; update(); }
    void setCheckedColors(QColor fill, QColor ink = {}) { checkedFill = fill; checkInk = ink; update(); }
    QSize sizeHint() const override;
protected:
    void paintEvent(QPaintEvent *) override;
    bool hitButton(const QPoint &point) const override { return rect().contains(point); }
private:
    bool textOnLeft = false;
    QColor checkedFill, checkInk;
};

class RibbonRadioButton : public QRadioButton
{
    Q_OBJECT
public:
    explicit RibbonRadioButton(QWidget *parent = nullptr);
    QSize sizeHint() const override;
protected:
    void paintEvent(QPaintEvent *) override;
    bool hitButton(const QPoint &point) const override { return rect().contains(point); }
};

class RibbonSwitchButton : public QCheckBox
{
    Q_OBJECT
    Q_PROPERTY(bool showGrabberText READ showGrabberText WRITE setShowGrabberText)
public:
    explicit RibbonSwitchButton(QWidget *parent = nullptr);
    QSize sizeHint() const override;
    bool showGrabberText() const { return showState; }
    void setShowGrabberText(bool show);
    void setTextOnLeft(bool enabled) { textOnLeft = enabled; update(); }
    void setCheckedColor(QColor color) { checkedFill = color; update(); }
protected:
    void paintEvent(QPaintEvent *) override;
    bool hitButton(const QPoint &point) const override { return rect().contains(point); }
private:
    int trackWidth() const;
    bool showState = true;
    bool textOnLeft = false;
    QColor checkedFill;
    QVariantAnimation motion;
};

class RibbonLineEdit : public QLineEdit
{
    Q_OBJECT
public:
    Q_PROPERTY(int iconSource READ iconSource WRITE setIconSource)
    Q_PROPERTY(bool showClearBtn READ showClearBtn WRITE setShowClearBtn)
    explicit RibbonLineEdit(QWidget *parent = nullptr);
    int iconSource() const { return glyph; }
    void setIconSource(int value);
    bool showClearBtn() const { return clearEnabled; }
    void setShowClearBtn(bool enabled);
    void setClearButtonEnabled(bool enabled) { setShowClearBtn(enabled); }
signals:
    void commit();
protected:
    void paintEvent(QPaintEvent *event) override;
    bool event(QEvent *event) override;
    void contextMenuEvent(QContextMenuEvent *event) override;
private:
    int glyph = 0;
    bool clearEnabled = true;
    QVariantAnimation border;
    QAbstractButton *clearControl = nullptr;
    void arrange();
};

} // namespace RibbonUIWidget
