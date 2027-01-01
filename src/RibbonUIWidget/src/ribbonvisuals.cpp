#include "ribbonvisuals.h"
#include "ribboninputs.h"
#include <QContextMenuEvent>
#include <QGraphicsBlurEffect>
#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QPainter>
#include <QtMath>
#include <QTextDocument>

namespace RibbonUIWidget {
void RibbonObject::getPropertiesReady()
{
    QVariantMap snapshot;
    for (const auto &name : names) {
        const auto v = property(name.toUtf8().constData());
        if (v.isValid())
            snapshot.insert(name, v);
    }
    if (values != snapshot) {
        values = snapshot;
        emit propertiesChanged();
    }
}

RibbonIcon::RibbonIcon(QWidget *parent) : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
}

void RibbonIcon::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    const bool explicitFace = filled && alternate > 0;
    auto icon = widgetIcon(explicitFace ? alternate : glyph, pixels, color(), filled && !explicitFace);
    const QRect square((width() - pixels) / 2, (height() - pixels) / 2, pixels, pixels);
    icon.paint(&painter, square, Qt::AlignCenter, isEnabled() ? QIcon::Normal : QIcon::Disabled);
}

RibbonText::RibbonText(QWidget *parent) : QTextEdit(parent)
{
    setReadOnly(true);
    setFrameShape(QFrame::NoFrame);
    viewport()->setAutoFillBackground(false);
    document()->setDocumentMargin(0);
    setWordWrapMode(QTextOption::WrapAnywhere);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
    connect(this, &QTextEdit::textChanged, this, [this] { updateGeometry(); });
    sync();
}

void RibbonText::sync()
{
    auto pal = palette();
    const auto c = widgetPalette(this);
    pal.setColor(QPalette::Text, c.ink);
    pal.setColor(QPalette::Highlight, c.selection);
    pal.setColor(QPalette::HighlightedText, c.ink);
    if (pal != palette())
        setPalette(pal);
}

void RibbonText::changeEvent(QEvent *event)
{
    QTextEdit::changeEvent(event);
    if (event->type() == QEvent::StyleChange || event->type() == QEvent::PaletteChange)
        sync();
}

QSize RibbonText::sizeHint() const
{
    return QSize(qCeil(document()->idealWidth()), qCeil(document()->size().height()));
}

void RibbonText::contextMenuEvent(QContextMenuEvent *event)
{
    if (viewOnly())
        return;
    auto menu = findChild<RibbonTextBoxMenu *>();
    if (!menu) {
        menu = new RibbonTextBoxMenu(this);
        menu->setInputItem(this);
    }
    menu->popup(event->globalPos());
}

RibbonSurface::RibbonSurface(QWidget *parent) : QWidget(parent) {}

void RibbonSurface::setCornerRadii(int tl, int tr, int br, int bl)
{
    int i = 0;
    for (int value : {tl, tr, br, bl})
        corners[i++] = qMax(0, value);
    outlineChanged();
    update();
}

QPainterPath RibbonSurface::outline(qreal inset) const
{
    const auto r = QRectF(rect()).adjusted(inset, inset, -inset, -inset);
    QPainterPath path;
    if (r.isEmpty())
        return path;
    auto radius = [&](int i) {
        return qBound(0., corners[i] - inset, qMin(r.width(), r.height()) / 2.);
    };
    const qreal a = radius(0), b = radius(1), c = radius(2), d = radius(3);
    const qreal x = r.left(), y = r.top(), w = r.right(), h = r.bottom();
    path.moveTo(x + a, y);
    path.lineTo(w - b, y);
    if (b) path.arcTo(w - b * 2, y, b * 2, b * 2, 90, -90);
    path.lineTo(w, h - c);
    if (c) path.arcTo(w - c * 2, h - c * 2, c * 2, c * 2, 0, -90);
    path.lineTo(x + d, h);
    if (d) path.arcTo(x, h - d * 2, d * 2, d * 2, -90, -90);
    path.lineTo(x, y + a);
    if (a) path.arcTo(x, y, a * 2, a * 2, 180, -90);
    path.closeSubpath();
    return path;
}

void RibbonSurface::paintBorder(QPainter &p)
{
    if (thickness > 0)
        p.strokePath(outline(thickness / 2), QPen(stroke, thickness));
}

void RibbonSurface::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.fillPath(outline(), fill);
    paintBorder(p);
}

RibbonRectangle::RibbonRectangle(QWidget *parent) : RibbonSurface(parent), container(new QWidget(this))
{
    container->setGeometry(rect());
}

void RibbonRectangle::setPadding(QMargins padding)
{
    setContentsMargins(padding);
    outlineChanged();
}

void RibbonRectangle::resizeEvent(QResizeEvent *) { outlineChanged(); }

void RibbonRectangle::outlineChanged()
{
    container->setGeometry(contentsRect());
    if (clip)
        container->setMask(QRegion(outline().toFillPolygon().toPolygon()).translated(-contentsRect().topLeft()));
    else
        container->clearMask();
}

RibbonBlur::RibbonBlur(QWidget *parent) : RibbonRectangle(parent)
{
    pending.setSingleShot(true);
    connect(&pending, &QTimer::timeout, this, &RibbonBlur::capture);
}

void RibbonBlur::setTarget(QWidget *widget)
{
    if (source)
        source->removeEventFilter(this);
    source = widget == this || isAncestorOf(widget) ? nullptr : widget;
    if (source)
        source->installEventFilter(this);
    image = {};
    invalidate();
}

QRect RibbonBlur::mappedTargetRect() const
{
    if (!source)
        return {};
    return QRect(source->mapFromGlobal(mapToGlobal(QPoint())), size());
}

QColor RibbonBlur::maskColor() const
{
    if (tint.isValid())
        return tint;
    const auto c = widgetPalette(this);
    return widgetModern(this) ? c.blurTint : c.classicBlurTint;
}

bool RibbonBlur::effectActive() const
{
    return enabled && source && isVisible() && !size().isEmpty() &&
            (opacity < 1 || maskColor().alpha() < 255);
}

void RibbonBlur::invalidate()
{
    if (effectActive()) {
        if (!pending.isActive())
            pending.start(0);
    } else {
        pending.stop();
        image = {};
    }
    update();
}

bool RibbonBlur::eventFilter(QObject *object, QEvent *event)
{
    if (object == source && !capturing) {
        switch (event->type()) {
        case QEvent::Destroy:
            source = nullptr;
            invalidate();
            break;
        case QEvent::Resize:
        case QEvent::Move:
        case QEvent::Show:
            invalidate();
            break;
        case QEvent::Paint:
            if (effectActive() && !source->isAncestorOf(this) && !pending.isActive())
                pending.start(16);
            break;
        default: break;
        }
    }
    return false;
}

void RibbonBlur::showEvent(QShowEvent *) { invalidate(); }
void RibbonBlur::hideEvent(QHideEvent *) { pending.stop(); image = {}; }
void RibbonBlur::moveEvent(QMoveEvent *) { invalidate(); }
void RibbonBlur::resizeEvent(QResizeEvent *event)
{
    RibbonRectangle::resizeEvent(event);
    invalidate();
}

void RibbonBlur::capture()
{
    if (!effectActive())
        return;
    const QRect r = area.isValid() ? area : mappedTargetRect();
    // Capture outside paintEvent. Never include this overlay in its own backdrop.
    capturing = true;
    QPixmap sample(r.size());
    sample.fill(Qt::transparent);
    if (source->isAncestorOf(this)) {
        source->render(&sample, -r.topLeft(), {}, QWidget::DrawWindowBackground);
        for (auto *child : source->findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly)) {
            if (child == this || child->isAncestorOf(this))
                break;
            if (child->isVisible() && !child->isWindow() && child->geometry().intersects(r))
                child->render(&sample, child->pos() - r.topLeft());
        }
    } else {
        source->render(&sample, -r.topLeft());
    }
    capturing = false;
    if (!blur) {
        image = sample.toImage();
    } else {
        QGraphicsScene scene;
        auto *effect = new QGraphicsBlurEffect;
        effect->setBlurRadius(blur);
        scene.addPixmap(sample)->setGraphicsEffect(effect);
        image = QImage(size(), QImage::Format_ARGB32_Premultiplied);
        image.fill(Qt::transparent);
        QPainter painter(&image);
        scene.render(&painter, QRectF(rect()), QRectF(sample.rect()), Qt::IgnoreAspectRatio);
    }
    update();
}

void RibbonBlur::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.setClipPath(outline());
    if (solid)
        p.fillRect(rect(), maskColor());
    if (effectActive() && !image.isNull())
        p.drawImage(rect(), image);
    p.setOpacity(opacity);
    p.fillRect(rect(), maskColor());
    paintBorder(p);
}

RibbonShadow::RibbonShadow(QWidget *parent) : QGraphicsDropShadowEffect(parent)
{
    setBlurRadius(8);
    setOffset(0, 0);
    auto tint = widgetPalette(parent).ink;
    tint.setAlphaF(.2);
    setColor(tint);
}

void RibbonShadow::setShadowOpacity(qreal value)
{
    auto tint = color();
    tint.setAlphaF(qBound(0., value, 1.));
    setColor(tint);
}

void RibbonShadow::setShadowColor(QColor value)
{
    value.setAlphaF(shadowOpacity());
    setColor(value);
}
} // namespace RibbonUIWidget
