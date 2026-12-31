#include "ribboncontrols.h"
#include "ribbonstyle.h"
#include <QPainter>
#include <QStyle>

namespace Ribbon {
namespace {
Palette theme(const QWidget *widget)
{
    return isDarkPalette(widget->palette()) ? Palette::dark() : Palette::light();
}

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

QRect indicator(QPainter &p, const QAbstractButton *button, QSize size, int radius)
{
    const auto c = theme(button);
    p.setRenderHint(QPainter::Antialiasing);
    if (!button->isEnabled())
        p.setOpacity(0.55);
    QRect box(QPoint(4, (button->height() - size.height()) / 2), size);
    const QRect label = button->rect().adjusted(size.width() + 9, 0, -4, 0);
    const auto direction = button->layoutDirection();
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
    const auto c = theme(this);
    const auto box = indicator(p, this, {16, 16}, 4);
    p.setPen(c.ink);
    p.drawRoundedRect(box, 4, 4);
    if (isChecked() || underMouse() || isDown()) {
        const int d = underMouse() || isDown() ? 3 : 0;
        p.setPen(Qt::NoPen);
        p.setBrush(isDown() ? c.checkFill.darker() : c.checkFill);
        p.drawRoundedRect(box.adjusted(d, d, -d, -d), 3, 3);
    }
    if (isChecked() || isDown()) {
        p.translate(box.topLeft());
        p.setPen(QPen(c.onCheckFill, 1.3));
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
    const auto c = theme(this);
    const auto box = indicator(p, this, {16, 16}, 8);
    const QColor paper(isDarkPalette(palette()) ? Qt::black : Qt::white);
    p.setPen(c.stroke);
    p.setBrush(isChecked() ? c.radioFill : paper);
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
    const bool dark = isDarkPalette(palette());
    const auto c = theme(this);
    const auto box = indicator(p, this, {trackWidth(), 20}, 10);
    const QColor fill = isChecked() ? c.switchFill : dark ? QColor(41, 41, 41) : QColor(Qt::white);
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
        p.setPen(Palette::contrastingText(fill, c.ribbon));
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
    setClearButtonEnabled(true);
    setTextMargins(7, 2, 7, 2);
    setAttribute(Qt::WA_Hover);
    setMinimumHeight(30);
}

void RibbonLineEdit::paintEvent(QPaintEvent *event)
{
    const auto c = theme(this);
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.setBrush(c.field);
        p.setPen(hasFocus() ? c.fieldFocus : underMouse() ? c.mark : c.fieldStroke);
        const int r = Metrics{}.fieldRadius;
        p.drawRoundedRect(QRectF(rect()).adjusted(.5, .5, -.5, -.5), r, r);
    }
    QLineEdit::paintEvent(event);
}
} // namespace Ribbon
