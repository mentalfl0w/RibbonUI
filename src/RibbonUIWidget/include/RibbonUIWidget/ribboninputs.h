#pragma once

#include <QComboBox>
#include <QLabel>
#include <QMenu>
#include <QPlainTextEdit>
#include <QPointer>
#include <QScrollBar>
#include <QSlider>
#include <QTimer>
#include <QToolButton>
#include <QVariantAnimation>

namespace RibbonUIWidget {

class RibbonToolTip;

class RibbonButton : public QToolButton
{
    Q_OBJECT
    Q_PROPERTY(bool showBg READ showBg WRITE setShowBg)
    Q_PROPERTY(bool showHoveredBg READ showHoveredBg WRITE setShowHoveredBg)
    Q_PROPERTY(bool showTooltip READ showTooltip WRITE setShowTooltip)
    Q_PROPERTY(int iconSource READ iconSource WRITE setIconSource)
    Q_PROPERTY(int iconSourceFilled READ iconSourceFilled WRITE setIconSourceFilled)
public:
    explicit RibbonButton(QWidget *parent = nullptr);
    bool showBg() const { return raised; }
    bool showHoveredBg() const { return highlight; }
    bool showTooltip() const { return tips; }
    void setShowBg(bool show);
    void setShowHoveredBg(bool show);
    void setShowTooltip(bool show);
    int iconSource() const;
    int iconSourceFilled() const { return filled; }
    void setIconSource(int glyph);
    void setIconSourceFilled(int glyph);
    QSize sizeHint() const override;
protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *) override;
    QIcon displayIcon(int pixels, const QColor &color) const;
private:
    bool raised = true, highlight = true, tips = true;
    int regular = 0, filled = 0;
    QVariantAnimation background;
    QPointer<RibbonToolTip> tip;
    void transition();
};

class RibbonMenuItem : public RibbonButton
{
    Q_OBJECT
public:
    explicit RibbonMenuItem(QWidget *parent = nullptr);
    QSize sizeHint() const override;
signals:
    void triggered(bool checked);
protected:
    void paintEvent(QPaintEvent *) override;
};

class RibbonMenuSeparator : public QWidget
{
    Q_OBJECT
public:
    explicit RibbonMenuSeparator(QWidget *parent = nullptr);
    QSize sizeHint() const override { return {250, 1}; }
protected:
    void paintEvent(QPaintEvent *) override;
};

class RibbonMenu : public QMenu
{
    Q_OBJECT
public:
    explicit RibbonMenu(QWidget *parent = nullptr);
    // Like QWidgetAction, the menu takes ownership of an inserted widget.
    QAction *addItem(RibbonMenuItem *item);
    QAction *addItem(RibbonMenuSeparator *separator);
protected:
    void showEvent(QShowEvent *event) override;
private:
    QVariantAnimation fade;
};

class RibbonPushButton : public RibbonButton
{
    Q_OBJECT
public:
    explicit RibbonPushButton(QWidget *parent = nullptr);
    RibbonMenu *ribbonMenu() const { return choices; }
    QSize sizeHint() const override;
public slots:
    void openMenu();
protected:
    void paintEvent(QPaintEvent *) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;
    void focusOutEvent(QFocusEvent *event) override;
    bool hitButton(const QPoint &point) const override;
private:
    QRect commandRect() const;
    QRect arrowRect() const;
    RibbonMenu *choices;
    bool arrowDown = false;
    int pressedKey = 0;
};

class RibbonTextBoxMenu : public RibbonMenu
{
    Q_OBJECT
    Q_PROPERTY(QWidget *inputItem READ inputItem WRITE setInputItem)
public:
    explicit RibbonTextBoxMenu(QWidget *parent = nullptr);
    QWidget *inputItem() const { return editor; }
    // Supports QLineEdit, QPlainTextEdit and QTextEdit.
    void setInputItem(QWidget *input);
private:
    void refresh();
    QPointer<QWidget> editor;
    QMetaObject::Connection textConnection;
    QAction *cutAction, *copyAction, *pasteAction, *selectAction;
};

class RibbonComboBox : public QComboBox
{
    Q_OBJECT
    Q_PROPERTY(int iconSource READ iconSource WRITE setIconSource)
public:
    explicit RibbonComboBox(QWidget *parent = nullptr);
    QSize sizeHint() const override;
    int iconSource() const { return glyph; }
    void setIconSource(int code);
    void showPopup() override;
    void hidePopup() override;
protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *) override;
private:
    void syncPalette();
    void rotateArrow(bool open);
    int glyph = 0;
    bool opened = false;
    QVariantAnimation rotation;
};

class RibbonTextEdit : public QPlainTextEdit
{
    Q_OBJECT
    Q_PROPERTY(bool showClearBtn READ showClearBtn WRITE setShowClearBtn)
    Q_PROPERTY(int iconSource READ iconSource WRITE setIconSource)
public:
    explicit RibbonTextEdit(QWidget *parent = nullptr);
    int iconSource() const { return glyph; }
    void setIconSource(int code);
    bool showClearBtn() const { return clearable; }
    void setShowClearBtn(bool show);
    QSize sizeHint() const override;
signals:
    void commit();
protected:
    bool event(QEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void contextMenuEvent(QContextMenuEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
private:
    void syncFrame();
    void layoutButtons();
    bool clearable = true;
    int glyph = 0;
    RibbonButton *clearButton;
    QLabel *leading;
    RibbonTextBoxMenu *textMenu = nullptr;
};

class RibbonSlider : public QSlider
{
    Q_OBJECT
    Q_PROPERTY(bool showButton READ showButton WRITE setShowButton)
    Q_PROPERTY(bool showTooltip READ showTooltip WRITE setShowTooltip)
    Q_PROPERTY(bool showFilledColor READ showFilledColor WRITE setShowFilledColor)
    Q_PROPERTY(int slideWidth READ slideWidth WRITE setSlideWidth)
    Q_PROPERTY(int slideHeight READ slideHeight WRITE setSlideHeight)
public:
    explicit RibbonSlider(QWidget *parent = nullptr);
    bool showButton() const { return buttons; }
    bool showTooltip() const { return tips; }
    bool showFilledColor() const { return fill; }
    int slideWidth() const { return length; }
    int slideHeight() const { return thickness; }
    void setShowButton(bool show);
    void setShowTooltip(bool show);
    void setShowFilledColor(bool show) { fill = show; update(); }
    void setSlideWidth(int width);
    void setSlideHeight(int height);
    QSize sizeHint() const override;
protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
private:
    void sliderChange(SliderChange change) override;
    void layoutButtons();
    void seek(const QPoint &pos);
    void showValue();
    QRect track() const;
    QPoint handle() const;
    bool buttons = true, tips = true, fill = true;
    int length = 150, thickness = 4;
    QVariantAnimation scale;
    QPointer<RibbonToolTip> tip;
    QTimer hideTip;
    RibbonButton *decrease, *increase;
};

class RibbonScrollBar : public QScrollBar
{
    Q_OBJECT
    Q_PROPERTY(bool alwaysOn READ alwaysOn WRITE setAlwaysOn)
public:
    explicit RibbonScrollBar(QWidget *parent = nullptr);
    bool alwaysOn() const { return persistent; }
    void setAlwaysOn(bool show);
    QSize sizeHint() const override;
protected:
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
private:
    void activate();
    void expand(bool on);
    QRect groove() const;
    QRect thumb() const;
    int coordinate(QPoint p) const;
    int arrow(const QPoint &point) const;
    bool persistent = false;
    int pressedArrow = 0, dragOffset = 0;
    QTimer idle;
    QVariantAnimation fade, trackFade;
};

class RibbonScrollIndicator : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(qreal position READ position WRITE setPosition)
    Q_PROPERTY(qreal pageSize READ pageSize WRITE setPageSize)
    Q_PROPERTY(bool active READ isActive WRITE setActive)
    Q_PROPERTY(Qt::Orientation orientation READ orientation WRITE setOrientation)
public:
    explicit RibbonScrollIndicator(QWidget *parent = nullptr);
    Qt::Orientation orientation() const { return axis; }
    qreal position() const { return offset; }
    qreal pageSize() const { return fraction; }
    bool isActive() const { return active; }
    void setOrientation(Qt::Orientation orientation);
    void setPosition(qreal value);
    void setPageSize(qreal size);
    void setActive(bool on);
    QSize sizeHint() const override;
protected:
    void paintEvent(QPaintEvent *) override;
    bool event(QEvent *event) override;
private:
    Qt::Orientation axis = Qt::Vertical;
    qreal offset = 0, fraction = 1;
    bool active = false;
    QVariantAnimation fade, trackFade;
};

} // namespace RibbonUIWidget
