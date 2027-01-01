#include "ribbonprogress.h"
#include "ribboninputs.h"
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QPainter>
#include <QPainterPath>
#include <QtMath>

namespace RibbonUIWidget {
RibbonAnimation::RibbonAnimation(QWidget *parent) : QWidget(parent)
{
    timer.setTimerType(Qt::PreciseTimer);
    timer.setInterval(16);
    connect(&timer, &QTimer::timeout, this, qOverload<>(&QWidget::update));
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
}

void RibbonAnimation::setAnimating(bool on)
{
    active = on;
    if (on && isVisible()) {
        clock.start();
        timer.start();
    } else {
        timer.stop();
    }
    update();
}

void RibbonAnimation::showEvent(QShowEvent *) { setAnimating(active); }
void RibbonAnimation::hideEvent(QHideEvent *) { timer.stop(); }
int RibbonAnimation::animationDuration() const { return duration ? duration : widgetModern(this) ? 4000 : 1000; }
void RibbonAnimation::setAnimationDuration(int ms)
{
    duration = qMax(1, ms);
    clock.start();
    update();
}

qreal RibbonAnimation::phase(int extra) const
{
    const qint64 period = qint64(animationDuration()) + extra;
    return active && clock.isValid() ? (clock.elapsed() % period) / qreal(period) : 0;
}

RibbonBusyBar::RibbonBusyBar(QWidget *parent) : RibbonAnimation(parent)
{
    duration = 2000;
    setAnimating(true);
}

void RibbonBusyBar::paintEvent(QPaintEvent *)
{
    if (!running() || !count)
        return;
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.translate(2, height() / 2.);
    const int span = qMax(0, width() - 4);
    QPainterPath clip;
    clip.addRoundedRect(QRectF(0, -bar.height() * .5, span, bar.height()), bar.height() * .5, bar.height() * .5);
    p.setClipPath(clip);
    p.setPen(Qt::NoPen);
    p.setBrush(color());
    const int delay = 50 * (count - 1);
    const qreal elapsed = phase(delay) * (duration + delay);
    QEasingCurve ease(QEasingCurve::OutInCubic);
    for (int i = 0; i < count; ++i) {
        const qreal t = (elapsed - 50 * i) / duration;
        if (t < 0 || t > 1)
            continue;
        const int spacing = (i + 1) * dot.width();
        qreal x = -spacing + span * ease.valueForProgress(qMin(1., t / .9));
        p.setOpacity(.5);
        if (t > .9) {
            x += (2 * spacing + count * dot.width()) * ease.valueForProgress((t - .9) * 10);
            p.setOpacity(.5 * (1 - QEasingCurve(QEasingCurve::OutExpo).valueForProgress((t - .9) * 10)));
        }
        if (reverse)
            x = span - x;
        p.drawRoundedRect(QRectF(x, -dot.height() / 2., dot.width(), dot.height()), dot.height() * .5, dot.height() * .5);
    }
}

RibbonBusyRing::RibbonBusyRing(QWidget *parent) : RibbonAnimation(parent) { setAnimating(true); }

void RibbonBusyRing::paintEvent(QPaintEvent *)
{
    if (!running())
        return;
    const bool modern = widgetModern(this);
    const int n = lines ? lines : modern ? 10 : 8;
    const qreal len = length ? length : modern ? stroke : radius * 7. / 12;
    const qreal step = 360. / n;
    const int delay = modern ? (n - 1) * 50 : 0;
    const qreal elapsed = phase(delay) * (animationDuration() + delay);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(Qt::NoPen);
    p.translate(width() * .5, height() * .5);
    const QEasingCurve ease(QEasingCurve::OutInQuad);
    for (int i = 0; i < (modern ? (n + 1) / 2 : n); ++i) {
        qreal angle = step * i, light = 0, alpha = .5;
        if (modern) {
            const qreal t = (elapsed - i * 50) / animationDuration();
            if (t < 0 || t > 1)
                continue;
            const qreal turn = 360 - (i - n / 4. + .5) * step * 1.4;
            angle = t < .5 ? turn * ease.valueForProgress(t * 2) : turn + (720 - turn) * ease.valueForProgress(2 * t - 1);
            if (!clockwise)
                angle = -angle;
            if (t > .95)
                alpha *= 1 - QEasingCurve(QEasingCurve::OutExpo).valueForProgress((t - .95) * 20);
            light = widgetDark(this) ? 1 : 0;
        } else {
            light = std::fmod(i / qreal(n) + (clockwise ? 1 - phase() : phase()), 1.);
        }
        if (reverse)
            light = 1 - light;
        p.save();
        p.rotate(angle);
        p.setBrush(QColor::fromRgbF(light, light, light, alpha));
        p.drawRoundedRect(QRectF(-stroke * .5, radius - len, stroke, len), stroke * .5, stroke * .5);
        p.restore();
    }
}

RibbonProgressBar::RibbonProgressBar(QWidget *parent) : RibbonAnimation(parent), label(tr("Loading"))
{
    duration = 800;
}

RibbonProgressRing::RibbonProgressRing(QWidget *parent) : RibbonProgressBar(parent)
{
    ring = true;
    duration = 2000;
    track = QSize(50, 50);
}

void RibbonProgressBar::setValue(qreal value)
{
    value = qBound(0., value, 1.);
    if (value == progress)
        return;
    progress = value;
    updateGeometry();
    update();
    emit valueChanged(value);
}

void RibbonProgressBar::setIndeterminate(bool value)
{
    if (value != indeterminate()) {
        setAnimating(value);
        updateGeometry();
    }
}

QString RibbonProgressBar::caption() const
{
    return indeterminate() ? label : QString::number(qRound(progress * 100)) + QLatin1Char('%');
}

RibbonProgressBar::LabelPosition RibbonProgressBar::placement() const
{
    if (!drawLabel)
        return NoLabel;
    if (centered)
        return Center;
    return isRightToLeft() && position == Right ? Left : position;
}

QSize RibbonProgressBar::sizeHint() const
{
    const QSize t = fontMetrics().size(Qt::TextSingleLine, caption());
    const int gap = margin < 0 ? 5 : margin;
    const int diameter = qMax(track.width(), t.width() + 2 * gap + qCeil(stroke * 2));
    switch (placement()) {
    case Left:
    case Right: return {track.width() + t.width() + gap, qMax(track.height(), t.height())};
    case Top:
    case Bottom: return {qMax(t.width(), track.width()), track.height() + t.height() + qMax(0, margin)};
    case Center: return {diameter, diameter};
    default: return track;
    }
}

QRect RibbonProgressBar::alignedTrack() const
{
    QRect bounds(QPoint(), placement() == Center ? sizeHint() : track);
    bounds.moveCenter(rect().center());
    switch (placement()) {
    case Left: bounds.moveRight(width() - 1); break;
    case Right: bounds.moveLeft(0); break;
    case Top: bounds.moveBottom(height() - 1); break;
    case Bottom: bounds.moveTop(0); break;
    default: break;
    }
    return bounds;
}

void RibbonProgressBar::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    const auto c = widgetPalette(this);
    const auto ink = fg.isValid() ? fg : c.sliderFill;
    const auto paper = bg.isValid() ? bg : c.progressTrack;
    const QRectF box = alignedTrack();
    p.save();
    if (ring) {
        const auto r = box.adjusted(stroke / 2, stroke / 2, -stroke / 2, -stroke / 2);
        if (stroke > 0 && !r.isEmpty()) {
            p.setPen(QPen(paper, stroke));
            p.drawEllipse(r);
            p.setPen(QPen(ink, stroke, Qt::SolidLine, Qt::RoundCap));
            qreal angle = 0, sweep = progress * 360;
            if (indeterminate()) {
                const qreal t = phase();
                const qreal easing = QEasingCurve(QEasingCurve::OutSine).valueForProgress(t < .5 ? t * 2 : 2 * t - 1);
                angle = t < .5 ? 450 * easing : 450 + 630 * easing;
                sweep = 180 * (t < .5 ? easing : 1 - easing);
            }
            p.drawArc(r, qRound((90 - angle) * 16), qRound(-sweep * 16));
        }
    } else {
        const qreal radius = box.height() * .5;
        QPainterPath mask;
        mask.addRoundedRect(box, radius, radius);
        p.fillPath(mask, paper);
        p.setClipPath(mask);
        const qreal w = indeterminate() ? (blockWidth < 0 ? box.width() / 4 : blockWidth) : box.width() * progress;
        qreal x = indeterminate() ? -w + (box.width() + 2 * w) * QEasingCurve(QEasingCurve::OutInQuad).valueForProgress(phase()) : 0;
        if (isRightToLeft())
            x = box.width() - w - x;
        p.setPen(Qt::NoPen);
        p.setBrush(ink);
        p.drawRoundedRect(QRectF(box.left() + x, box.top(), w, box.height()), radius, radius);
    }
    p.restore();
    if (placement() == NoLabel)
        return;
    QRectF labelBox(rect());
    const int gap = margin < 0 ? 5 : margin;
    Qt::Alignment alignment = Qt::AlignCenter;
    switch (placement()) {
    case Right: labelBox.setLeft(box.right() + gap); alignment = Qt::AlignLeft | Qt::AlignVCenter; break;
    case Left: labelBox.setRight(box.left() - gap); alignment = Qt::AlignRight | Qt::AlignVCenter; break;
    case Top: labelBox.setBottom(box.top() - qMax(0, margin)); break;
    case Bottom: labelBox.setTop(box.bottom() + qMax(0, margin)); break;
    default: break;
    }
    p.setPen(c.ink);
    p.drawText(labelBox, alignment, caption());
}

namespace {
class PageNumber : public QAbstractButton
{
public:
    explicit PageNumber(QWidget *parent) : QAbstractButton(parent) {}
    qreal scale = 1;
    void paintEvent(QPaintEvent *) override
    {
        const auto c = widgetPalette(this);
        const bool numbered = !text().isEmpty();
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.translate(width() * .5, height() * .5);
        if (!numbered)
            p.scale(underMouse() ? 1.1 : scale, underMouse() ? 1.1 : scale);
        const qreal r = qMin(width(), height()) * (numbered ? (widgetModern(this) ? .22 : .15) : .5);
        p.setPen(QPen(isChecked() || hasFocus() ? c.pageOutline : c.classicBorder, isChecked() ? 2 : 1));
        p.setBrush(isDown() ? c.pressed : underMouse() ? c.hover : widgetDark(this) ? QColor(47, 47, 47) : QColor(Qt::white));
        const QRectF box(1 - width() * .5, 1 - height() * .5, width() - 2, height() - 2);
        p.drawRoundedRect(box, r, r);
        p.setPen(c.ink);
        p.drawText(box, Qt::AlignCenter, text());
    }
};
}

RibbonPageIndicator::RibbonPageIndicator(QWidget *parent) : QWidget(parent)
{
    auto *row = new QHBoxLayout(this);
    row->setContentsMargins(6, 6, 6, 6);
    row->setSpacing(6);
    row->setAlignment(Qt::AlignCenter);
    setFocusPolicy(Qt::StrongFocus);
    rebuild();
}

void RibbonPageIndicator::setPageWindow(int h, int p, int t)
{
    head = qMax(1, h);
    preview = qMax(1, p);
    tail = qMax(1, t);
    rebuild();
}

void RibbonPageIndicator::setCount(int value)
{
    pages = qMax(0, value);
    const int old = index;
    index = pages ? qBound(0, index, pages - 1) : -1;
    rebuild();
    if (old != index)
        emit currentIndexChanged(index);
}

void RibbonPageIndicator::setCurrentIndex(int value)
{
    const int next = pages ? qBound(0, value, pages - 1) : -1;
    if (index != next) {
        index = next;
        rebuild();
        emit currentIndexChanged(index);
    }
}

void RibbonPageIndicator::keyPressEvent(QKeyEvent *event)
{
    switch (event->key()) {
    case Qt::Key_Left: setCurrentIndex(index - 1); break;
    case Qt::Key_Right: setCurrentIndex(index + 1); break;
    case Qt::Key_Home: setCurrentIndex(0); break;
    case Qt::Key_End: setCurrentIndex(pages - 1); break;
    default: QWidget::keyPressEvent(event);
    }
}

void RibbonPageIndicator::rebuild()
{
    auto *row = static_cast<QHBoxLayout *>(layout());
    while (auto *item = row->takeAt(0)) {
        item->widget()->hide();
        item->widget()->deleteLater();
        delete item;
    }
    auto nav = [this, row](int delta) {
        auto *button = new RibbonButton(this);
        button->setText(delta < 0 ? tr("Previous") : tr("Next"));
        button->setIconSource(RibbonUICore::codepoint(delta < 0 ? RibbonUICore::Icon::Previous : RibbonUICore::Icon::Next));
        button->setEnabled(delta < 0 ? index > 0 : index < pages - 1);
        connect(button, &QAbstractButton::clicked, this, [this, delta] { setCurrentIndex(index + delta); });
        row->addWidget(button);
    };
    if (numbered)
        nav(-1);
    const bool compact = numbered && pages > head + tail;
    const int begin = index < head - preview ? head : preview;
    const int end = index < head - preview ? pages - tail : pages - preview;
    const int middle = qMax(head, tail);
    const int first = qMax(begin, qMin(index - (middle - 1) / 2, end - middle));
    for (int i = 0; i < pages; ++i) {
        if (compact && i >= begin && i < end && (index < head - preview || i < first || i >= first + middle)) {
            row->addWidget(new QLabel(QStringLiteral("...."), this));
            i = index >= head - preview && i < first ? first - 1 : end - 1;
            continue;
        }
        auto *button = new PageNumber(this);
        button->setAccessibleName(QString::number(i + (zero ? 0 : 1)));
        button->setCheckable(true);
        button->setChecked(i == index);
        if (numbered) {
            button->setText(button->accessibleName());
            QFont f = font();
            f.setBold(i == index);
            button->setFont(f);
            button->setFixedSize(qMax(20, QFontMetrics(f).horizontalAdvance(button->text()) + 12), 25);
        } else {
            button->setFixedSize(dot);
            if (i != index)
                button->scale = 1 - .5 * qAbs(i - index) / (i < index ? index : pages - index - 1);
        }
        connect(button, &QAbstractButton::clicked, this, [this, button, i] {
            button->setChecked(true);
            setCurrentIndex(i);
        });
        row->addWidget(button);
    }
    if (numbered)
        nav(1);
}
} // namespace RibbonUIWidget
