#include "ribboncontrols.h"
#include "ribbonwidgettheme.h"
#include <QPainter>
#include <QStyle>
#include <QContextMenuEvent>
#include "ribboninputs.h"

namespace RibbonUIWidget {
namespace {

void prepare(QAbstractButton *button)
{
    button->setAttribute(Qt::WA_Hover);
    QFont f = button->font();
    f.setPixelSize(12);
    button->setFont(f);
}

QSize measure(const QAbstractButton *button, int width, int height)
{
    const auto fm = button->fontMetrics();
    return {width + (button->text().isEmpty() ? 0 : fm.horizontalAdvance(button->text()) + 5),
            qMax(height, fm.height() + 8)};
}

QRect indicator(QPainter &p, const QAbstractButton *button, QSize size, int radius, bool textOnLeft = false)
{
    const auto c = widgetPalette(button);
    p.setRenderHint(QPainter::Antialiasing);
    if (!button->isEnabled())
        p.setOpacity(0.55);
    QRect box(QPoint(4, (button->height() - size.height()) / 2), size);
    const QRect label = button->rect().adjusted(size.width() + 9, 0, -4, 0);
    const auto direction = textOnLeft
            ? (button->layoutDirection() == Qt::LeftToRight ? Qt::RightToLeft : Qt::LeftToRight)
            : button->layoutDirection();
    box = QStyle::visualRect(direction, button->rect(), box);
    p.setPen(c.ink);
    p.drawText(QStyle::visualRect(direction, button->rect(), label),
               Qt::AlignLeading | Qt::AlignVCenter | Qt::TextShowMnemonic, button->text());
    if (button->hasFocus()) {
        p.setPen(c.accent);
        p.drawRoundedRect(box.adjusted(-3, -3, 3, 3), radius + 3, radius + 3);
    }
    return box;
}
}

RibbonCheckBox::RibbonCheckBox(QWidget *parent) : QCheckBox(parent) { prepare(this); }
QSize RibbonCheckBox::sizeHint() const { return measure(this, 24, 24); }

void RibbonCheckBox::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    const auto c = widgetPalette(this);
    const auto box = indicator(p, this, {16, 16}, 4, textOnLeft);
    const QColor fill = checkedFill.isValid() ? checkedFill : c.checkFill;
    p.setPen(c.ink);
    p.drawRoundedRect(box, 4, 4);
    if (isChecked() || underMouse() || isDown()) {
        const int d = underMouse() || isDown() ? 3 : 0;
        p.setPen(Qt::NoPen);
        p.setBrush(isDown() ? fill.darker() : fill);
        p.drawRoundedRect(box.adjusted(d, d, -d, -d), 3, 3);
    }
    if (isChecked() || isDown()) {
        p.translate(box.topLeft());
        p.setPen(QPen(checkInk.isValid() ? checkInk : c.onCheckFill, 1.3));
        if (checkState() == Qt::PartiallyChecked)
            p.drawLine(4, 8, 12, 8);
        else {
            p.drawLine(4, 8, 7, 11);
            p.drawLine(7, 11, 12, 5);
        }
    }
}

RibbonRadioButton::RibbonRadioButton(QWidget *parent) : QRadioButton(parent) { prepare(this); }
QSize RibbonRadioButton::sizeHint() const { return measure(this, 24, 24); }

void RibbonRadioButton::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    const auto c = widgetPalette(this);
    const auto box = indicator(p, this, {16, 16}, 8);
    const QColor paper(widgetDark(this) ? Qt::black : Qt::white);
    p.setPen(c.stroke);
    p.setBrush(isChecked() ? (widgetModern(this) ? c.radioFill : c.classicRadioFill) : paper);
    p.drawEllipse(box);
    p.setPen(Qt::NoPen);
    if (isChecked()) {
        p.setBrush(paper);
        p.drawEllipse(QRectF(box).adjusted(4.5, 4.5, -4.5, -4.5));
    }
    if (underMouse() || isDown()) {
        QColor tint = c.ink;
        tint.setAlpha(isDown() ? 51 : 26);
        p.setBrush(tint);
        p.drawEllipse(box);
    }
}

RibbonSwitchButton::RibbonSwitchButton(QWidget *parent) : QCheckBox(parent)
{
    prepare(this);
    motion.setDuration(150);
    motion.setEasingCurve(QEasingCurve::OutSine);
    connect(&motion, &QVariantAnimation::valueChanged, this, [this] { update(); });
    connect(this, &QCheckBox::toggled, this, [this](bool checked) {
        const qreal start = motion.state() == QAbstractAnimation::Running
                ? motion.currentValue().toReal() : checked ? 0.0 : 1.0;
        motion.stop();
        if (isVisible()) {
            motion.setStartValue(start);
            motion.setEndValue(checked ? 1.0 : 0.0);
            motion.start();
        }
    });
}

void RibbonSwitchButton::setShowGrabberText(bool show)
{
    showState = show;
    updateGeometry();
    update();
}

int RibbonSwitchButton::trackWidth() const
{
    if (!showState)
        return 40;
    QFont f = font();
    f.setPixelSize(9);
    const QFontMetrics fm(f);
    return 28 + qMax(fm.horizontalAdvance(tr("Open")), fm.horizontalAdvance(tr("Close")));
}

QSize RibbonSwitchButton::sizeHint() const { return measure(this, trackWidth() + 8, 28); }

void RibbonSwitchButton::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    const bool dark = widgetDark(this);
    const auto c = widgetPalette(this);
    const auto box = indicator(p, this, {trackWidth(), 20}, 10, textOnLeft);
    const QColor on = checkedFill.isValid() ? checkedFill : c.switchFill;
    const QColor fill = isChecked() ? on : dark ? QColor(41, 41, 41) : QColor(Qt::white);
    const QColor thumb = dark ? QColor(Qt::white) : QColor(97, 97, 97);
    p.setBrush(fill);
    p.setPen(thumb);
    p.drawRoundedRect(box, 10, 10);
    const qreal t = motion.state() == QAbstractAnimation::Running
            ? motion.currentValue().toReal() : isChecked() ? 1.0 : 0.0;
    if (showState) {
        QFont f = font();
        f.setPixelSize(9);
        p.setFont(f);
        p.setPen(RibbonUICore::Palette::contrastingText(fill, c.ribbon));
        p.drawText(box.adjusted(isChecked() ? 4 : 20, 0, isChecked() ? -20 : -4, 0),
                   Qt::AlignCenter, isChecked() ? tr("Open") : tr("Close"));
    }
    p.setPen(Qt::NoPen);
    p.setBrush(thumb);
    const qreal r = isDown() ? 6.6 : underMouse() ? 7.2 : 6.0;
    p.drawEllipse(QPointF(box.x() + 10 + t * (box.width() - 20), box.y() + 10), r, r);
}

RibbonLineEdit::RibbonLineEdit(QWidget *parent) : QLineEdit(parent)
{
    setFrame(false);
    auto colors = palette();
    colors.setColor(QPalette::Base, Qt::transparent);
    setPalette(colors);
    setAttribute(Qt::WA_Hover);
    setPlaceholderText(tr("Please input:"));
    setMinimumHeight(20);
    auto *button = new RibbonButton(this);
    clearControl = button;
    button->setObjectName(QStringLiteral("clearBtn"));
    button->setShowBg(false);
    button->setIconSource(RibbonUICore::codepoint(RibbonUICore::Icon::Dismiss));
    button->setFocusPolicy(Qt::NoFocus);
    button->setToolTip(tr("Clear"));
    connect(button, &QAbstractButton::clicked, this, &QLineEdit::clear);
    connect(this, &QLineEdit::textChanged, this, [this] { arrange(); });
    connect(this, &QLineEdit::returnPressed, this, &RibbonLineEdit::commit);
    border.setDuration(65);
    connect(&border, &QVariantAnimation::valueChanged, this, [this] { update(); });
    arrange();
}

void RibbonLineEdit::setShowClearBtn(bool value)
{
    clearEnabled = value;
    arrange();
}

void RibbonLineEdit::setIconSource(int value)
{
    glyph = value;
    arrange();
    update();
}

void RibbonLineEdit::arrange()
{
    if (!clearControl)
        return;
    const int side = qMax(0, height() - 5);
    const bool visible = clearEnabled && hasFocus() && !text().isEmpty() && !isReadOnly();
    clearControl->setGeometry(width() - side - 5, (height() - side) / 2, side, side);
    clearControl->setVisible(visible);
    setTextMargins(glyph ? side + 8 : 3, 0, visible ? side + 8 : 3, 0);
}

bool RibbonLineEdit::event(QEvent *event)
{
    const bool handled = QLineEdit::event(event);
    switch (event->type()) {
    case QEvent::Resize:
    case QEvent::StyleChange: {
        const auto c = widgetPalette(this);
        auto p = palette();
        // Keep the native text renderer from covering the Ribbon surface.
        p.setColor(QPalette::Base, Qt::transparent);
        p.setColor(QPalette::Text, c.ink);
        p.setColor(QPalette::Highlight, c.selection);
        p.setColor(QPalette::HighlightedText, c.ink);
        setPalette(p);
        break;
    }
    case QEvent::ReadOnlyChange:
    case QEvent::Show:
        arrange();
        break;
    case QEvent::FocusIn:
    case QEvent::FocusOut:
    case QEvent::Enter:
    case QEvent::Leave: {
        arrange();
        const auto c = widgetPalette(this);
        const QColor target = hasFocus() ? c.fieldFocus : underMouse() ? c.mark : c.fieldStroke;
        auto start = border.currentValue();
        border.stop();
        border.setStartValue(start.isValid() ? start : QVariant(c.fieldStroke));
        border.setEndValue(target);
        border.start();
        break;
    }
    default: break;
    }
    return handled;
}

void RibbonLineEdit::contextMenuEvent(QContextMenuEvent *event)
{
    if (echoMode() != Normal)
        return;
    auto *menu = findChild<RibbonTextBoxMenu *>();
    if (!menu) {
        menu = new RibbonTextBoxMenu(this);
        menu->setInputItem(this);
    }
    menu->popup(event->globalPos());
}

void RibbonLineEdit::paintEvent(QPaintEvent *event)
{
    const auto c = widgetPalette(this);
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.setBrush(c.field);
        const QColor line = hasFocus() ? c.fieldFocus : underMouse() ? c.mark : c.fieldStroke;
        p.setPen(border.state() == QAbstractAnimation::Running ? border.currentValue().value<QColor>() : line);
        const int r = RibbonUICore::Metrics{}.fieldRadius;
        p.drawRoundedRect(QRectF(rect()).adjusted(.5, .5, -.5, -.5), r, r);
        if (glyph)
            widgetIcon(glyph, height() - 5, c.ink).paint(&p, 5, 2, height() - 5, height() - 5);
    }
    QLineEdit::paintEvent(event);
}
} // namespace RibbonUIWidget
