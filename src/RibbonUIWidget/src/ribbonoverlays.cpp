#include "ribbonoverlays.h"
#include "ribboncontrols.h"
#include "ribboninputs.h"
#include "ribbonprogress.h"
#include "ribbonvisuals.h"
#include "ribbonwidgettheme.h"

#include <QApplication>
#include <QBoxLayout>
#include <QCloseEvent>
#include <QDesktopServices>
#include <QGraphicsDropShadowEffect>
#include <QGraphicsOpacityEffect>
#include <QPainter>
#include <QPainterPath>
#include <QScreen>

namespace RibbonUIWidget {
namespace {
QFont fontFor(const QWidget *widget, int size, bool bold = false)
{
    QFont f = widget->font();
    f.setPixelSize(size);
    f.setBold(bold);
    return f;
}

RibbonButton *iconButton(QWidget *parent, RibbonUICore::Icon glyph, const QString &name)
{
    auto *button = new RibbonButton(parent);
    button->setShowBg(false);
    button->setShowHoveredBg(false);
    button->setIconSource(RibbonUICore::codepoint(glyph));
    button->setToolTip(name);
    button->setAccessibleName(name);
    button->setFixedSize(24, 22);
    return button;
}

QVBoxLayout *initList(QScrollArea *area, int spacing)
{
    area->setFrameShape(QFrame::NoFrame);
    area->setWidgetResizable(true);
    area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    area->setVerticalScrollBar(new RibbonScrollBar);
    auto *container = new QWidget;
    area->setWidget(container);
    container->setAutoFillBackground(false);
    area->viewport()->setAutoFillBackground(false);
    auto *rows = new QVBoxLayout(container);
    rows->setContentsMargins(0, 0, 0, 0);
    rows->setSpacing(spacing);
    rows->setAlignment(Qt::AlignTop);
    return rows;
}

// The layout retains the actual row positions while the row slides in.
class Arrival : public QGraphicsEffect
{
public:
    Arrival(QWidget *row, int offset, int duration) : QGraphicsEffect(row)
    {
        row->setGraphicsEffect(this);
        motion.setDuration(duration);
        motion.setStartValue(offset);
        motion.setEndValue(0);
        connect(&motion, &QVariantAnimation::valueChanged, this, [this] { update(); });
        connect(&motion, &QVariantAnimation::finished, this, [this] { setEnabled(false); });
        motion.start();
    }
    void draw(QPainter *p) override
    {
        p->save();
        p->translate(0, motion.currentValue().toInt());
        drawSource(p);
        p->restore();
    }
private:
    QVariantAnimation motion;
};

struct SeverityStyle {
    QRgb light, dark, iconLight, iconDark;
    RibbonUICore::Icon icon;
};
constexpr SeverityStyle colors[] = {
    {0xf3f2f1, 0x323130, 0x605e5c, 0xc8c6c4, RibbonUICore::Icon::Info},
    {0xe3f5df, 0x3a3d1f, 0x387a26, 0x9cc262, RibbonUICore::Icon::CheckmarkCircle},
    {0xf8dace, 0x4a2c15, 0xc74821, 0xf8e24b, RibbonUICore::Icon::Warning},
    {0xf9e8e9, 0x402827, 0x9a1e13, 0xe1777e, RibbonUICore::Icon::SubtractCircle},
    {0xf9e8e9, 0x402827, 0x9a1e13, 0xe1777e, RibbonUICore::Icon::DismissCircle},
    {0xfdf4d2, 0x41361d, 0x605e5c, 0xc8c6c4, RibbonUICore::Icon::Info}
};
}

RibbonMessage::RibbonMessage(QWidget *parent) : QWidget(parent)
{
    column = new QVBoxLayout(this);
    column->setContentsMargins(10, 10, 10, 10);
    column->setSpacing(5);
    senderLabel = new QLabel(tr("sender"), this);
    senderLabel->setTextFormat(Qt::PlainText);
    senderLabel->setMargin(10);
    column->addWidget(senderLabel);
    bubble = new QWidget(this);
    auto *contents = new QVBoxLayout(bubble);
    contents->setContentsMargins(10, 10, 10, 10);
    body = new QLabel(bubble);
    body->setTextFormat(Qt::PlainText);
    body->setWordWrap(true);
    body->setFont(fontFor(this, 13));
    contents->addWidget(body);
    body->hide();
    column->addWidget(bubble);
    setReceived(true);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
}

QString RibbonMessage::senderText() const { return senderLabel->text(); }
void RibbonMessage::setSenderText(const QString &text) { senderLabel->setText(text); }
void RibbonMessage::setText(const QString &text)
{
    body->setText(text);
    body->setVisible(!text.isEmpty());
}
void RibbonMessage::addContent(QWidget *widget) { bubble->layout()->addWidget(widget); }

void RibbonMessage::setReceived(bool value)
{
    incoming = value;
    const auto alignment = incoming ? Qt::AlignLeft : Qt::AlignRight;
    column->setAlignment(senderLabel, alignment);
    column->setAlignment(bubble, alignment);
    update();
}

void RibbonMessage::paintEvent(QPaintEvent *)
{
    const auto rect = QRectF(bubble->geometry());
    QPainterPath path;
    path.addRoundedRect(rect, 10, 10);
    const QRectF corner(incoming ? rect.left() : rect.right() - 12, rect.top(), 12, 12);
    QPainterPath tail;
    tail.addRoundedRect(corner, 2, 2);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.fillPath(path.united(tail), incoming ? widgetDark(this) ? QColor(32, 32, 32) : QColor(Qt::white)
                                          : widgetPalette(this).messageSent);
}

RibbonMessageListView::RibbonMessageListView(QWidget *parent) : QScrollArea(parent)
{
    rows = initList(this, 0);
    scrollTimer.setSingleShot(true);
    connect(&scrollTimer, &QTimer::timeout, this, [this] {
        if (autoScrollToBottom)
            scrollToBottom();
    });
}

RibbonMessage *RibbonMessageListView::append(const QString &sender, const QString &text, bool received)
{
    auto *message = new RibbonMessage;
    message->setSenderText(sender);
    message->setText(text);
    message->setReceived(received);
    addMessage(message);
    return message;
}

void RibbonMessageListView::addMessage(RibbonMessage *message)
{
    if (!message)
        return;
    rows->addWidget(message);
    if (isVisible() && animationTime > 0)
        new Arrival(message, viewport()->height(), animationTime);
    scrollTimer.start(qMax(0, animationTime));
}

int RibbonMessageListView::count() const { return rows->count(); }
void RibbonMessageListView::scrollToUp() { verticalScrollBar()->setValue(0); }
void RibbonMessageListView::scrollToBottom() { verticalScrollBar()->setValue(verticalScrollBar()->maximum()); }
void RibbonMessageListView::clearMessages()
{
    scrollTimer.stop();
    while (auto *item = rows->takeAt(0)) {
        item->widget()->hide();
        item->widget()->deleteLater();
        delete item;
    }
}

RibbonMessageBar::RibbonMessageBar(QWidget *parent) : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    setFont(fontFor(this, 12));
    first = new RibbonButton(this);
    second = new RibbonButton(this);
    first->hide();
    second->hide();
    more = iconButton(this, RibbonUICore::Icon::ChevronDoubleDown, tr("See More"));
    more->setCheckable(true);
    more->hide();
    dismissButton = iconButton(this, RibbonUICore::Icon::Dismiss, tr("Close"));
    linkLabel = new QLabel(this);
    linkLabel->hide();
    linkLabel->setTextInteractionFlags(Qt::TextBrowserInteraction);
    linkLabel->setCursor(Qt::PointingHandCursor);
    connect(linkLabel, &QLabel::linkActivated, this, [this] { QDesktopServices::openUrl(link); });
    connect(first, &RibbonButton::clicked, this, &RibbonMessageBar::actionAClicked);
    connect(second, &RibbonButton::clicked, this, &RibbonMessageBar::actionBClicked);
    connect(more, &RibbonButton::toggled, this, [this](bool expanded) {
        more->setIconSource(RibbonUICore::codepoint(expanded ? RibbonUICore::Icon::ChevronDoubleUp : RibbonUICore::Icon::ChevronDoubleDown));
        relayout();
    });
    connect(dismissButton, &RibbonButton::clicked, this, &RibbonMessageBar::dismiss);
    for (auto *animation : {&fade, &colorChange}) {
        animation->setDuration(200);
        animation->setEasingCurve(QEasingCurve::OutSine);
    }
    connect(&colorChange, &QVariantAnimation::valueChanged, this, [this] { update(); });
    connect(&fade, &QVariantAnimation::finished, this, [this] {
        hide();
        emit dismissed();
    });
}

void RibbonMessageBar::dismiss()
{
    if (fade.state() == QAbstractAnimation::Running)
        return;
    auto *opacity = new QGraphicsOpacityEffect(this);
    setGraphicsEffect(opacity);
    connect(&fade, &QVariantAnimation::valueChanged, opacity, [opacity](const QVariant &v) {
        opacity->setOpacity(v.toReal());
    });
    fade.setStartValue(1.0);
    fade.setEndValue(0.0);
    fade.start();
    emit dismissClicked();
}

void RibbonMessageBar::showEvent(QShowEvent *)
{
    if (qobject_cast<QGraphicsOpacityEffect *>(graphicsEffect())) {
        fade.stop();
        setGraphicsEffect(nullptr);
    }
    relayout();
}

QColor RibbonMessageBar::fill() const
{
    const auto &style = colors[severity];
    return QColor::fromRgb(widgetDark(this) ? style.dark : style.light);
}

void RibbonMessageBar::setType(Type type)
{
    if (severity == type || type < Info || type > Warning)
        return;
    const auto old = fill();
    severity = type;
    if (isVisible()) {
        colorChange.stop();
        colorChange.setStartValue(old);
        colorChange.setEndValue(fill());
        colorChange.start();
    }
    more->setChecked(false);
    relayout();
}

void RibbonMessageBar::setText(const QString &text)
{
    message = text;
    setAccessibleName(text);
    relayout();
}

bool RibbonMessageBar::isMultiline() const
{
    return multiline < 0 ? (severity == Warning || severity == SevereWarning) : multiline != 0;
}

void RibbonMessageBar::setMultiline(bool value) { multiline = value; relayout(); }

void RibbonMessageBar::setExternalURL(const QUrl &url, const QString &label)
{
    link = url;
    linkLabel->setVisible(url.isValid() && !url.isEmpty());
    const auto caption = label.isEmpty() ? tr("Link") : label;
    linkLabel->setText(QStringLiteral("<a href=\"link\" style=\"color:%1\">%2</a>")
                       .arg(widgetPalette(this).link.name(), caption.toHtmlEscaped()));
    linkLabel->setToolTip(url.toDisplayString());
    relayout();
}

void RibbonMessageBar::setActionALabel(const QString &label)
{
    first->setText(label);
    first->setVisible(!label.isEmpty());
    relayout();
}

void RibbonMessageBar::setActionBLabel(const QString &label)
{
    second->setText(label);
    second->setVisible(!label.isEmpty());
    relayout();
}

void RibbonMessageBar::setDismissLabel(const QString &label) { dismissButton->setToolTip(label); }
void RibbonMessageBar::setOverflowLabel(const QString &label) { more->setToolTip(label); }

int RibbonMessageBar::textWidth(int width) const
{
    int room = width - 12 * 2 - 21 - 29;
    if (!linkLabel->isHidden())
        room -= qMin(150, linkLabel->sizeHint().width()) + 5;
    if (!isMultiline()) {
        for (auto *action : {first, second})
            if (!action->isHidden())
                room -= action->sizeHint().width() + 5;
    }
    return qMax(1, room);
}

int RibbonMessageBar::heightForWidth(int width) const
{
    int h = qMax(15, fontMetrics().height());
    if (isMultiline() || more->isChecked()) {
        const int room = qMax(1, textWidth(width) - (more->isChecked() ? 29 : 0));
        h = qMax(h, fontMetrics().boundingRect(0, 0, room, 100000, Qt::TextWrapAnywhere, message).height());
    }
    if (isMultiline() && (!first->isHidden() || !second->isHidden()))
        h += 30;
    return h + 16;
}

QSize RibbonMessageBar::sizeHint() const { return {100, heightForWidth(width())}; }

void RibbonMessageBar::resizeEvent(QResizeEvent *event)
{
    if (event->oldSize().width() != width())
        relayout();
}

void RibbonMessageBar::relayout()
{
    int right = width() - 12;
    auto place = [&](QWidget *widget, int w, int h, int y) {
        if (widget->isHidden())
            return;
        widget->setGeometry(right - w, y, w, h);
        right -= w + 5;
    };
    const bool truncated = severity == Blocked && !isMultiline() && first->isHidden() && second->isHidden()
                           && fontMetrics().horizontalAdvance(message) > textWidth(width());
    more->setVisible(truncated);
    if (!truncated && more->isChecked())
        more->setChecked(false);
    dismissButton->move(right - 21, 5);
    right -= 28;
    place(more, 24, 22, 5);
    place(linkLabel, qMin(150, linkLabel->sizeHint().width()), fontMetrics().height(), 8);
    if (isMultiline())
        right = width() - 12;

    const int y = isMultiline() ? heightForWidth(width()) - 33 : 2;
    for (auto *action : {second, first})
        place(action, action->sizeHint().width() + 2, 25, y);
    updateGeometry();
    update();
    emit contentHeightChanged();
}

void RibbonMessageBar::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    const bool modern = widgetModern(this);
    const auto base = colorChange.state() == QAbstractAnimation::Running
                    ? colorChange.currentValue().value<QColor>() : fill();
    QLinearGradient gradient(0, 0, 0, height());
    gradient.setColorAt(0, modern ? base : QColor(base.red(), qMin(255, base.green() + 3), qMin(255, base.blue() + 18)));
    gradient.setColorAt(1, modern ? base : QColor(qMax(0, base.red() - 5), qMax(0, base.green() - 1), qMin(255, base.blue() + 12)));
    p.setPen(Qt::NoPen);
    p.setBrush(gradient);
    const int radius = round ? RibbonUICore::Metrics{}.indicatorRadius : 0;
    p.drawRoundedRect(rect(), radius, radius);
    const QColor edge(0, 0, 0, 26);
    if (modern)
        p.fillRect(radius, 0, width() - 2 * radius, 1, edge);
    p.fillRect(radius, height() - 1, width() - 2 * radius, 1, edge);
    const auto &style = colors[severity];
    const auto ink = QColor::fromRgb(widgetDark(this) ? style.iconDark : style.iconLight);
    widgetIcon(RibbonUICore::codepoint(style.icon), 16, ink).paint(&p, QRect(11, 8, 16, 16));
    p.setPen(widgetPalette(this).ink);
    const bool wrap = isMultiline() || more->isChecked();
    const int w = qMax(1, textWidth(width()) - (more->isHidden() ? 0 : 29));
    p.drawText(QRect(32, 8, w, height() - 16), Qt::AlignTop | (wrap ? Qt::TextWrapAnywhere : Qt::TextSingleLine),
               wrap ? message : fontMetrics().elidedText(message, Qt::ElideRight, w));
}

RibbonMessageBarGroup::RibbonMessageBarGroup(QWidget *parent) : QWidget(parent)
{
    backdrop = new RibbonBlur(this);
    backdrop->setTarget(parent);
    backdrop->setMaskOpacity(0);
    backdrop->setEnableEffect(false);
    backdrop->hide();
    list = new QScrollArea(this);
    rows = initList(list, 0);
    handler = new RibbonSurface(this);
    toggle = iconButton(handler, RibbonUICore::Icon::TriangleDown, tr("Show all messages"));
    toggle->setObjectName(QStringLiteral("messageGroupToggle"));
    toggle->setIconSource(RibbonUICore::codepoint(RibbonUICore::Icon::TriangleDown));
    clear = iconButton(handler, RibbonUICore::Icon::DismissCircle, tr("Clear All"));
    clear->hide();
    handler->hide();
    connect(toggle, &RibbonButton::clicked, this, [this] { setFolded(!collapsed); });
    connect(clear, &RibbonButton::clicked, this, &RibbonMessageBarGroup::clearMessages);
    extent.setEasingCurve(QEasingCurve::OutSine);
    connect(&extent, &QVariantAnimation::valueChanged, this, [this](const QVariant &value) {
        setFixedHeight(value.toInt());
    });
    if (parent) {
        parent->installEventFilter(this);
        resize(parent->width(), 0);
    }
    setFixedHeight(0);
}

bool RibbonMessageBarGroup::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == parentWidget() && event->type() == QEvent::Resize) {
        if (!parentWidget()->layout())
            resize(parentWidget()->width(), height());
        refresh();
    }
    return QWidget::eventFilter(obj, event);
}

RibbonMessageBar *RibbonMessageBarGroup::currentMessage() const
{
    return messages.isEmpty() ? nullptr : messages.last();
}

int RibbonMessageBarGroup::currentMessageHeight() const
{
    return currentMessage() ? currentMessage()->heightForWidth(qMax(1, width() - 2 * panelInset)) : 0;
}

int RibbonMessageBarGroup::barHeight() const
{
    return collapsed && count() ? currentMessageHeight() + 10 : 0;
}

bool RibbonMessageBarGroup::event(QEvent *event)
{
    const bool handled = QWidget::event(event);
    if (event->type() == QEvent::Enter || event->type() == QEvent::Leave)
        updateHandler();
    if (handler && (event->type() == QEvent::PaletteChange || event->type() == QEvent::StyleChange))
        updateHandler();
    return handled;
}

void RibbonMessageBarGroup::updateHandler()
{
    auto *surface = static_cast<RibbonSurface *>(handler);
    surface->setColor(widgetDark(this) ? Qt::black : Qt::white);
    surface->setCornerRadii(0, 0, collapsed ? 10 : 0, collapsed ? 10 : 0);
    const bool overGroup = rect().contains(mapFromGlobal(QCursor::pos()));
    surface->setVisible(count() > 1 && overGroup);
    surface->raise();
}

void RibbonMessageBarGroup::setPanelGeometry(int inset, bool roundTop, int availableHeight)
{
    if (panelInset == inset && roundPanelTop == roundTop && panelHeight == availableHeight)
        return;
    panelInset = inset;
    roundPanelTop = roundTop;
    panelHeight = availableHeight;
    layoutRows();
    refresh();
}

QSize RibbonMessageBarGroup::sizeHint() const
{
    return {parentWidget() ? parentWidget()->width() : 300,
            collapsed ? barHeight() : panelHeight >= 0 ? panelHeight : parentWidget() ? qMax(0, parentWidget()->height() - y()) : 300};
}

RibbonMessageBar *RibbonMessageBarGroup::showMessage(RibbonMessageBar::Type type, const QString &text,
    const QString &actionA, const QString &actionB, const QUrl &url, const QString &label,
    bool disableMultiline, bool rounded)
{
    auto *bar = new RibbonMessageBar;
    bar->setType(type);
    bar->setText(text);
    bar->setRounded(rounded);
    bar->setExternalURL(url, label);
    bar->setActionALabel(actionA);
    bar->setActionBLabel(actionB);
    if (disableMultiline)
        bar->setMultiline(false);
    rows->insertWidget(0, bar);
    messages.append(bar);
    connect(bar, &RibbonMessageBar::contentHeightChanged, this, [this] {
        updateGeometry();
        QTimer::singleShot(0, this, &RibbonMessageBarGroup::refresh);
    });
    connect(bar, &RibbonMessageBar::dismissed, this, [this, bar] {
        if (!messages.removeOne(bar))
            return;
        rows->removeWidget(bar);
        bar->deleteLater();
        if (messages.size() <= 1)
            setFolded(true);
        refresh();
        emit countChanged(count());
    });
    refresh();
    if (animationTime > 0 && isVisible())
        new Arrival(bar, -currentMessageHeight(), animationTime);
    emit countChanged(count());
    return bar;
}

void RibbonMessageBarGroup::clearMessages()
{
    while (!messages.isEmpty()) {
        auto *bar = messages.takeLast();
        rows->removeWidget(bar);
        bar->hide();
        bar->deleteLater();
    }
    setFolded(true);
    refresh();
    emit countChanged(0);
}

void RibbonMessageBarGroup::setFolded(bool folded)
{
    if (collapsed == folded || (!folded && !count()))
        return;
    collapsed = folded;
    if (!folded && parentWidget())
        backdrop->setTarget(parentWidget());
    backdrop->setMaskColor(widgetDark(this) ? QColor(Qt::black) : QColor(Qt::white));
    backdrop->setUseSolidBg(false);
    backdrop->setVisible(!folded);
    backdrop->setEnableEffect(!folded);
    toggle->setIconSource(RibbonUICore::codepoint(folded ? RibbonUICore::Icon::TriangleDown : RibbonUICore::Icon::TriangleUp));
    toggle->setToolTip(folded ? tr("Show all messages") : tr("Hide all messages"));
    refresh();
    emit foldedChanged(folded);
}

void RibbonMessageBarGroup::refresh()
{
    for (auto *bar : messages)
        bar->setVisible(!collapsed || bar == currentMessage());
    rows->setSpacing(collapsed ? 0 : 10);
    rows->setAlignment(collapsed ? Qt::AlignTop : Qt::AlignBottom);
    list->setVerticalScrollBarPolicy(collapsed ? Qt::ScrollBarAlwaysOff : Qt::ScrollBarAsNeeded);
    clear->setVisible(!collapsed);
    layoutRows();
    updateHandler();
    const int h = sizeHint().height();
    if (animationTime > 0 && isVisible() && h != height()) {
        if (extent.state() == QAbstractAnimation::Running && extent.endValue().toInt() == h)
            return;
        extent.stop();
        extent.setDuration(animationTime);
        extent.setStartValue(height());
        extent.setEndValue(h);
        extent.start();
    } else {
        extent.stop();
        setFixedHeight(h);
    }
}

void RibbonMessageBarGroup::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    layoutRows();
}

void RibbonMessageBarGroup::layoutRows()
{
    backdrop->setGeometry(rect());
    const int h = collapsed ? 10 : 20;
    const int w = collapsed ? 100 : width();
    handler->setGeometry((width() - w) / 2, collapsed ? height() - h : 0, w, h);
    toggle->setFixedSize(collapsed ? w : 24, h);
    toggle->setIconSize(QSize(h - 2, h - 2));
    toggle->move(collapsed ? 0 : w / 2 + 2, 0);
    clear->setFixedSize(24, h);
    clear->move(w / 2 - 26, 0);
    list->setGeometry(panelInset, collapsed ? 0 : h, qMax(0, width() - 2 * panelInset), qMax(0, height() - h));
    if (collapsed && widgetModern(this) && list->width() >= 20 && list->height() >= 20) {
        QPainterPath clip;
        const int r = 10;
        const QRectF box(list->rect());
        clip.addRoundedRect(box, r, r);
        QRegion region(clip.toFillPolygon().toPolygon());
        if (!roundPanelTop)
            region += QRect(0, 0, list->width(), r);
        list->setMask(region);
    } else {
        list->clearMask();
    }
}

RibbonToolTip::RibbonToolTip(QWidget *parent) : QLabel(parent, Qt::ToolTip | Qt::FramelessWindowHint)
{
    setAttribute(Qt::WA_ShowWithoutActivating);
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_TransparentForMouseEvents);
    setFont(fontFor(this, 10));
    setMargin(5);
    setTextFormat(Qt::PlainText);
    timer.setSingleShot(true);
    connect(&timer, &QTimer::timeout, this, [this] {
        if (target && target->isVisible() && target->isEnabled())
            showAt(target->mapToGlobal(QPoint(0, target->height() + 4)));
    });
    attach(parent);
}

void RibbonToolTip::attach(QWidget *widget)
{
    timer.stop();
    hide();
    if (target)
        target->removeEventFilter(this);
    target = widget;
    if (widget)
        widget->installEventFilter(this);
}

bool RibbonToolTip::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == target) {
        switch (event->type()) {
        case QEvent::Enter: timer.start(qMax(0, delay)); break;
        case QEvent::Leave:
        case QEvent::Hide:
        case QEvent::MouseButtonPress:
        case QEvent::EnabledChange: timer.stop(); hide(); break;
        case QEvent::ToolTip: return !text().isEmpty();
        default: break;
        }
    }
    return QLabel::eventFilter(obj, event);
}

void RibbonToolTip::showAt(const QPoint &pos)
{
    if (text().isEmpty())
        return;
    adjustSize();
    QPoint origin = pos;
    if (auto *screen = QGuiApplication::screenAt(pos)) {
        const auto area = screen->availableGeometry();
        origin.setX(qMax(area.left(), qMin(pos.x(), area.right() + 1 - width())));
        origin.setY(qMax(area.top(), qMin(pos.y(), area.bottom() + 1 - height())));
    }
    move(origin);
    show();
}

void RibbonToolTip::paintEvent(QPaintEvent *)
{
    const auto c = widgetPalette(this);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.setBrush(widgetModern(this) ? c.tooltip : c.classicTooltip);
    p.setPen(widgetModern(this) ? c.tooltipBorder : c.classicBorder);
    p.drawRoundedRect(QRectF(rect()).adjusted(.5, .5, -.5, -.5), 3, 3);
    p.setPen(c.ink);
    p.drawText(rect(), Qt::AlignCenter, text());
}

namespace {
class PopupTransition : public QGraphicsDropShadowEffect
{
public:
    qreal progress = 1;
    void draw(QPainter *p) override
    {
        if (progress >= 1) {
            QGraphicsDropShadowEffect::draw(p);
            return;
        }
        const QPointF center = sourceBoundingRect().center();
        const qreal scale = .5 + progress / 2;
        p->save();
        p->setOpacity(progress);
        p->translate(center);
        p->scale(scale, scale);
        p->translate(-center);
        drawSource(p);
        p->restore();
    }
};

class PrimaryButton : public RibbonButton
{
public:
    using RibbonButton::RibbonButton;
    void paintEvent(QPaintEvent *) override
    {
        const auto c = widgetPalette(this);
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(hasFocus() ? c.fieldFocus : c.buttonStroke);
        p.setBrush(c.primary);
        const auto bounds = QRectF(rect()).adjusted(.5, .5, -.5, -.5);
        p.drawRoundedRect(bounds, 5, 5);
        if (underMouse() || isDown()) {
            QColor tint(c.onPrimary == Qt::white ? Qt::black : Qt::white);
            tint.setAlphaF(isDown() ? .5 : .3);
            p.setBrush(tint);
            p.drawRoundedRect(bounds, 5, 5);
        }
        p.setPen(c.onPrimary);
        p.drawText(rect(), Qt::AlignCenter, text());
    }
};
}

RibbonPopup::RibbonPopup(QWidget *parent)
    : QWidget(parent, parent ? Qt::Widget : Qt::Tool | Qt::FramelessWindowHint)
{
    hide();
    setFocusPolicy(Qt::StrongFocus);
    if (parent)
        parent->installEventFilter(this);
    else
        setAttribute(Qt::WA_TranslucentBackground);
    panel = new RibbonBlur(this);
    panel->setRadius(7);
    panel->setBorderWidth(1);
    setBlurEnabled(false);
    auto *effect = new PopupTransition;
    effect->setOffset(0);
    effect->setBlurRadius(20);
    panel->setGraphicsEffect(effect);
    dismiss = iconButton(panel, RibbonUICore::Icon::Dismiss, tr("Close"));
    connect(dismiss, &RibbonButton::clicked, this, &RibbonPopup::closeContent);
    transition.setDuration(100);
    transition.setEasingCurve(QEasingCurve::OutSine);
    connect(&transition, &QVariantAnimation::valueChanged, effect, [effect](const QVariant &v) {
        effect->progress = v.toReal();
        effect->update();
    });
    connect(&transition, &QVariantAnimation::finished, this, [this] {
        if (closing)
            hide();
        else
            emit opened();
    });
    movement.setDuration(300);
    movement.setEasingCurve(QEasingCurve::OutSine);
    connect(&movement, &QVariantAnimation::valueChanged, this, [this](const QVariant &v) {
        panel->move(v.toPoint());
    });
}

void RibbonPopup::setBlurEnabled(bool enabled)
{
    blur = enabled;
    panel->setEnableEffect(enabled);
    panel->setMaskOpacity(enabled ? .9 : 1);
}

void RibbonPopup::setTarget(QWidget *target)
{
    blurTarget = target;
    panel->setTarget(target);
}

void RibbonPopup::setRadius(int radius) { panel->setRadius(radius); }
void RibbonPopup::setShowCloseBtn(bool visible) { dismiss->setVisible(visible); }

void RibbonPopup::setContentWidget(QWidget *widget)
{
    if (widget == content)
        return;
    if (content) {
        content->removeEventFilter(this);
        content->hide();
        content->deleteLater();
    }
    content = widget;
    if (widget) {
        widget->setParent(panel);
        widget->installEventFilter(this);
        widget->show();
        dismiss->raise();
    }
    positionPanel();
}

void RibbonPopup::showContent(QWidget *widget, const QVariantMap &args)
{
    if (!widget)
        return;
    for (auto it = args.constBegin(); it != args.constEnd(); ++it)
        widget->setProperty(it.key().toUtf8().constData(), it.value());
    setContentWidget(widget);
    open();
}

void RibbonPopup::open()
{
    if (isVisible() && !closing)
        return;
    if (parentWidget())
        setGeometry(parentWidget()->rect());
    const auto c = widgetPalette(this);
    panel->setBorderColor(widgetModern(this) ? c.windowBorder : c.classicBorder);
    auto *shadow = static_cast<PopupTransition *>(panel->graphicsEffect());
    shadow->setColor(QColor(0, 0, 0, widgetDark(this) ? 179 : 115));
    if (blur)
        panel->setTarget(blurTarget);
    presented = true;
    focusBeforeOpen = QApplication::focusWidget();
    closing = false;
    positionPanel();
    transition.stop();
    transition.setStartValue(0.);
    transition.setEndValue(1.);
    transition.start();
    show();
    raise();
    setFocus(Qt::PopupFocusReason);
}

void RibbonPopup::closeContent()
{
    if (closing || isHidden())
        return;
    closing = true;
    movement.stop();
    transition.stop();
    transition.setStartValue(1.);
    transition.setEndValue(0.);
    transition.start();
    emit aboutToHide();
}

void RibbonPopup::hideEvent(QHideEvent *)
{
    if (!presented)
        return;
    presented = false;
    transition.stop();
    movement.stop();
    if (!closing)
        emit aboutToHide();
    closing = false;
    panel->setTarget(nullptr);
    if (destroyAfterClose)
        setContentWidget(nullptr);
    if (focusBeforeOpen && focusBeforeOpen->isVisible())
        focusBeforeOpen->setFocus(Qt::PopupFocusReason);
    emit closed();
}

void RibbonPopup::closeEvent(QCloseEvent *event)
{
    if (isVisible()) {
        event->ignore();
        closeContent();
    } else {
        event->accept();
    }
}

bool RibbonPopup::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == parentWidget() && event->type() == QEvent::Resize)
        setGeometry(parentWidget()->rect());
    if (obj == content && event->type() == QEvent::LayoutRequest)
        positionPanel();
    return QWidget::eventFilter(obj, event);
}

bool RibbonPopup::focusNextPrevChild(bool next)
{
    // Keep keyboard navigation inside the overlay until it closes.
    QWidget *start = focusWidget() ? focusWidget() : this;
    QWidget *w = start;
    do {
        w = next ? w->nextInFocusChain() : w->previousInFocusChain();
        if (isAncestorOf(w) && w->isEnabled() && w->isVisible() && (w->focusPolicy() & Qt::TabFocus)) {
            w->setFocus(next ? Qt::TabFocusReason : Qt::BacktabFocusReason);
            return true;
        }
    } while (w != start);
    return true;
}

void RibbonPopup::mousePressEvent(QMouseEvent *event)
{
    if (autoClose && !panel->geometry().contains(event->pos()))
        closeContent();
    event->accept();
}

void RibbonPopup::keyPressEvent(QKeyEvent *event)
{
    if (autoClose && event->key() == Qt::Key_Escape) {
        closeContent();
        return;
    }
    QWidget::keyPressEvent(event);
}

void RibbonPopup::resizeEvent(QResizeEvent *) { positionPanel(); }

QPoint RibbonPopup::panelPosition(const QSize &size) const
{
    return {(width() - size.width()) / 2, (height() - size.height()) / 2};
}

void RibbonPopup::positionPanel(bool animate)
{
    QSize size = content ? content->sizeHint() : QSize(300, 120);
    if (!size.isValid() && content)
        size = content->size();
    if (content)
        size = size.expandedTo(content->minimumSize()).boundedTo(content->maximumSize());
    size = size.boundedTo(this->size());
    if (content && content->hasHeightForWidth())
        size.setHeight(qMin(height(), content->heightForWidth(size.width())));
    panel->resize(size);
    if (content)
        content->setGeometry(panel->rect());
    dismiss->move(size.width() - dismiss->width() - 8, 8);
    const auto pos = panelPosition(size);
    movement.stop();
    if (animate && isVisible()) {
        movement.setStartValue(panel->pos());
        movement.setEndValue(pos);
        movement.start();
    } else {
        panel->move(pos);
    }
}

namespace {
class Caption : public QLabel
{
public:
    Caption(QWidget *parent, int pixels, bool title = false) : QLabel(parent), heading(title)
    {
        setFont(fontFor(this, pixels));
        setWordWrap(true);
        setTextFormat(Qt::PlainText);
        setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    }
    int heightForWidth(int width) const override
    {
        return fontMetrics().boundingRect(0, 0, width, 100000, Qt::TextWrapAnywhere, text()).height();
    }
    void paintEvent(QPaintEvent *) override
    {
        const auto c = widgetPalette(this);
        QPainter p(this);
        p.setPen(heading && widgetModern(this) ? c.primary : c.ink);
        p.drawText(rect(), Qt::TextWrapAnywhere | Qt::AlignVCenter, text());
    }
private:
    bool heading;
};
}

RibbonPopupDialog::RibbonPopupDialog(QWidget *parent) : RibbonPopup(parent)
{
    setShowCloseBtn(false);
    destroyAfterClose = false;
    class DialogBody : public QWidget {
        void paintEvent(QPaintEvent *) override
        {
            QPainter p(this);
            p.fillRect(2, height() - 60, width() - 4, 1, widgetPalette(this).line);
        }
    };
    auto *box = new DialogBody;
    box->setFixedWidth(300);
    auto *column = new QVBoxLayout(box);
    column->setContentsMargins(20, 15, 20, 15);
    column->setSpacing(15);
    heading = new Caption(box, 24, true);
    body = new Caption(box, 13);
    heading->setText(tr("Title"));
    body->setText(tr("Message"));
    column->addWidget(heading);
    column->addWidget(body);
    column->addSpacing(15);
    auto *buttons = new QHBoxLayout;
    buttons->setSpacing(20);
    column->addLayout(buttons);
    negative = new RibbonButton(box);
    neutral = new RibbonButton(box);
    positive = new PrimaryButton(box);
    setNegativeText(tr("Negative"));
    setNeutralText(tr("Neutral"));
    setPositiveText(tr("Positive"));
    for (auto *btn : {negative, neutral, positive}) {
        btn->setFixedHeight(30);
        btn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        btn->setShowTooltip(false);
        buttons->addWidget(btn, qMax(1, btn->fontMetrics().horizontalAdvance(btn->text())));
    }
    connect(negative, &RibbonButton::clicked, this, &RibbonPopupDialog::negativeClicked);
    connect(neutral, &RibbonButton::clicked, this, &RibbonPopupDialog::neutralClicked);
    connect(positive, &RibbonButton::clicked, this, &RibbonPopupDialog::positiveClicked);
    for (auto *btn : {negative, neutral, positive})
        connect(btn, &RibbonButton::clicked, this, &RibbonPopup::closeContent);
    setButtonFlags(NegativeButton | PositiveButton);
    setContentWidget(box);
}

QString RibbonPopupDialog::title() const { return heading->text(); }
QString RibbonPopupDialog::message() const { return body->text(); }
void RibbonPopupDialog::setTitle(const QString &text) { heading->setText(text); }
void RibbonPopupDialog::setMessage(const QString &text) { body->setText(text); }
void RibbonPopupDialog::setNeutralText(const QString &text) { neutral->setText(text); }
void RibbonPopupDialog::setNegativeText(const QString &text) { negative->setText(text); }
void RibbonPopupDialog::setPositiveText(const QString &text) { positive->setText(text); }

void RibbonPopupDialog::setButtonFlags(int buttons)
{
    flags = buttons;
    neutral->setVisible(flags & NeutralButton);
    negative->setVisible(flags & NegativeButton);
    positive->setVisible(flags & PositiveButton);
}

RibbonTourContent::RibbonTourContent(QWidget *parent) : QWidget(parent)
{
    auto *column = new QVBoxLayout(this);
    column->setContentsMargins(20, 15, 20, 15);
    column->setSpacing(15);
    heading = new Caption(this, 22, true);
    body = new Caption(this, 13);
    column->addWidget(heading);
    column->addWidget(body);
    setMinimumWidth(300);
}

void RibbonTourContent::setTitle(const QString &text) { heading->setText(text); }
void RibbonTourContent::setText(const QString &text) { body->setText(text); }

void RibbonTourItem::setTarget(QWidget *target)
{
    if (target == widget)
        return;
    disconnect(destruction);
    widget = target;
    if (widget)
        destruction = connect(widget, &QObject::destroyed, this, [this] {
            widget = nullptr;
            emit propertiesUpdated();
        });
    emit propertiesUpdated();
}

void RibbonTourItem::setTitle(const QString &title)
{
    heading = title;
    emit propertiesUpdated();
}

void RibbonTourItem::setText(const QString &text)
{
    description = text;
    emit propertiesUpdated();
}

RibbonTour::RibbonTour(QWidget *parent) : RibbonPopup(parent)
{
    autoClose = false;
    destroyAfterClose = false;
    auto *box = new QWidget;
    auto *column = new QVBoxLayout(box);
    column->setSpacing(10);
    column->setContentsMargins(0, 0, 0, 10);
    description = new RibbonTourContent(box);
    column->addWidget(description);
    auto *buttons = new QHBoxLayout;
    buttons->setContentsMargins(10, 0, 10, 0);
    buttons->setSpacing(20);
    suppress = new RibbonCheckBox(box);
    suppress->setText(tr("Don't auto pop up"));
    back = new RibbonButton(box);
    back->setText(tr("Previous"));
    forward = new RibbonButton(box);
    forward->setText(tr("Next"));
    buttons->addWidget(suppress);
    buttons->addWidget(back);
    buttons->addWidget(forward);
    column->addLayout(buttons);
    setContentWidget(box);
    connect(back, &RibbonButton::clicked, this, &RibbonTour::previous);
    connect(forward, &RibbonButton::clicked, this, &RibbonTour::next);
    connect(this, &RibbonPopup::aboutToHide, this, [this] {
        active = false;
        refreshTimer.stop();
        highlightMovement.stop();
        highlight = {};
        leaveStep();
    });
    refreshTimer.setSingleShot(true);
    connect(&refreshTimer, &QTimer::timeout, this, &RibbonTour::enterStep);
    highlightMovement.setDuration(300);
    highlightMovement.setEasingCurve(QEasingCurve::OutSine);
    connect(&highlightMovement, &QVariantAnimation::valueChanged, this, [this](const QVariant &v) {
        highlight = v.toRect();
        update();
    });
}

bool RibbonTour::alwaysNotAutoPopup() const { return suppress->isChecked(); }
void RibbonTour::setAlwaysNotAutoPopup(bool value) { suppress->setChecked(value); }

void RibbonTour::addItem(RibbonTourItem *item)
{
    if (!item || steps.contains(item))
        return;
    steps.append(item);
    connect(item, &RibbonTourItem::propertiesUpdated, this, [this, item] {
        if (active && steps.value(index) == item)
            enterStep();
    });
}

RibbonTourItem *RibbonTour::addStep(QWidget *target, const QString &title, const QString &text)
{
    auto *item = new RibbonTourItem(this);
    item->setTitle(title);
    item->setText(text);
    item->setTarget(target);
    addItem(item);
    return item;
}

QWidget *RibbonTour::currentTarget() const
{
    const auto step = steps.value(index);
    return step ? step->target() : nullptr;
}

void RibbonTour::open()
{
    if (active || steps.isEmpty())
        return;
    active = true;
    index = 0;
    RibbonPopup::open();
    refreshTimer.start(0);
}

void RibbonTour::leaveStep()
{
    const auto outgoing = entered;
    entered = nullptr;
    if (outgoing)
        emit outgoing->exited();
}

void RibbonTour::setCurrentIndex(int value)
{
    if (value == index || value < 0 || value >= steps.size())
        return;
    leaveStep();
    index = value;
    if (active)
        enterStep();
}

void RibbonTour::next()
{
    if (index + 1 >= steps.size())
        closeContent();
    else
        setCurrentIndex(index + 1);
}

void RibbonTour::previous() { setCurrentIndex(index - 1); }

void RibbonTour::refresh(int delay)
{
    if (!active)
        return;
    highlightMovement.stop();
    highlight = {};
    update();
    refreshTimer.start(qMax(0, delay));
}

void RibbonTour::enterStep()
{
    if (!active)
        return;
    auto step = steps.value(index);
    if (!step) {
        closeContent();
        return;
    }
    back->setEnabled(index > 0);
    forward->setText(index + 1 == steps.size() ? tr("Finish") : tr("Next"));
    description->setTitle(step->title());
    description->setText(step->text());
    highlightMovement.stop();
    const QRect target = targetRect();
    if (!useHighlightOrRect && !highlight.isEmpty() && !target.isEmpty()) {
        highlightMovement.setStartValue(highlight);
        highlightMovement.setEndValue(target);
        highlightMovement.start();
    } else {
        highlight = target;
    }
    positionPanel(true);
    update();
    if (step->target() && entered != step) {
        entered = step;
        emit step->entered();
    }
}

QRect RibbonTour::targetRect() const
{
    auto *target = currentTarget();
    if (!target)
        return {};
    const QRect rect(mapFromGlobal(target->mapToGlobal(QPoint())), target->size());
    return useHighlightOrRect ? rect : rect.adjusted(-6, -6, 6, 6);
}

QPoint RibbonTour::panelPosition(const QSize &size) const
{
    const auto target = targetRect();
    if (target.isEmpty())
        return RibbonPopup::panelPosition(size);
    const int margin = contentEdgeMargin;
    const int above = target.top() - size.height() - margin;
    const int below = target.bottom() + 1 + margin;
    const int last = height() - size.height() - margin;
    int y = preferShowAbove ? above : below;
    if (y < 30 || y > last)
        y = preferShowAbove ? below : above;
    const int x = target.center().x() - size.width() / 2;
    return {qMax(margin, qMin(x, width() - size.width() - margin)), qMax(0, qMin(last, qMax(30, y)))};
}

void RibbonTour::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    QPainterPath veil;
    veil.addRect(rect());
    if (useHighlightOrRect && !highlight.isEmpty())
        veil.addRect(highlight);
    p.fillPath(veil, widgetDark(this) ? QColor(0, 0, 0, 128) : QColor(255, 255, 255, 128));
    if (!useHighlightOrRect && !highlight.isEmpty()) {
        p.setPen(QPen(widgetPalette(this).tourHighlight, 3));
        p.drawRoundedRect(highlight, 5, 5);
    }
}

RibbonSplashScreenContent::RibbonSplashScreenContent(QWidget *parent) : QWidget(parent)
{
    setPicSource(QStringLiteral(":/RibbonUI/Widgets/icon.png"));
    label = tr("Dylan Liu's Lab");
    title = tr("RibbonUI");
    subtitle = tr("A lightweight UI framework.");
    log = tr("Loading...");
    minimize = iconButton(this, RibbonUICore::Icon::Subtract, tr("Minimize"));
    quit = iconButton(this, RibbonUICore::Icon::Dismiss, tr("Close"));
    connect(minimize, &RibbonButton::clicked, this, [this] { window()->showMinimized(); });
    connect(quit, &RibbonButton::clicked, this, [this] { window()->close(); });
    bar = new RibbonBusyBar(this);
    bar->setRunning(true);
}

void RibbonSplashScreenContent::setPicSource(const QString &value) { logo = QPixmap(value); update(); }
void RibbonSplashScreenContent::setLabelText(const QString &value) { label = value; update(); }
void RibbonSplashScreenContent::setTitleText(const QString &value) { title = value; updateGeometry(); update(); }
void RibbonSplashScreenContent::setSubTitleText(const QString &value) { subtitle = value; updateGeometry(); update(); }
void RibbonSplashScreenContent::setLogText(const QString &value) { log = value; update(); }
QString RibbonSplashScreenContent::logText() const { return log; }

QSize RibbonSplashScreenContent::sizeHint() const
{
    const int w = QFontMetrics(fontFor(this, 50, true)).horizontalAdvance(title);
    const int sub = QFontMetrics(fontFor(this, 15)).horizontalAdvance(subtitle);
    return {qMax(450, qMax(w, sub) + 16), 250};
}

void RibbonSplashScreenContent::resizeEvent(QResizeEvent *)
{
    quit->move(width() - 34, 10);
    minimize->move(width() - 68, 10);
    bar->setBarWidth(width() - 32);
    bar->setGeometry(16, height() / 2 + 42, width() - 32, 12);
}

void RibbonSplashScreenContent::paintEvent(QPaintEvent *)
{
    const auto c = widgetPalette(this);
    const bool modern = widgetModern(this);
    const auto ink = modern ? c.ink : c.onBrand;
    if (bar->color() != ink)
        bar->setColor(ink);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    p.setPen(Qt::NoPen);
    p.setBrush(!modern ? c.brand : widgetDark(this) ? QColor(44, 43, 41) : QColor(Qt::white));
    p.drawRoundedRect(rect(), 10, 10);
    p.setPen(ink);
    if (!logo.isNull())
        p.drawPixmap(QRect(8, 9, 19, 19), logo);
    p.setFont(fontFor(this, 16));
    p.drawText(QRect(logo.isNull() ? 8 : 33, 6, width() - 100, 22), Qt::AlignVCenter, label);
    p.setFont(fontFor(this, 50, true));
    p.drawText(QRect(8, height() / 2 - 46, width() - 16, 62), Qt::AlignCenter, title);
    p.setFont(fontFor(this, 15));
    p.drawText(QRect(8, height() / 2 + 8, width() - 16, 22), Qt::AlignCenter, subtitle);
    p.setFont(fontFor(this, 10));
    p.drawText(QRect(8, height() - 23, width() - 16, 16), Qt::AlignVCenter, log);
}

RibbonSplashScreen::RibbonSplashScreen(QWidget *parent)
    : QWidget(parent, Qt::SplashScreen | Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint)
{
    setAttribute(Qt::WA_TranslucentBackground);
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    setContentWidget(new RibbonSplashScreenContent);
    minimumDelay.setSingleShot(true);
    fallback.setSingleShot(true);
    connect(&minimumDelay, &QTimer::timeout, this, [this] {
        if (!home) {
            finish();
            return;
        }
        waitingForPaint = true;
        home->installEventFilter(this);
        fallback.start(1000);
        home->show();
        home->raise();
        home->activateWindow();
        home->update();
    });
    connect(&fallback, &QTimer::timeout, this, &RibbonSplashScreen::finish);
}

void RibbonSplashScreen::setContentWidget(QWidget *widget)
{
    if (widget == content)
        return;
    if (content) {
        layout()->removeWidget(content);
        content->hide();
        content->deleteLater();
    }
    content = widget;
    if (widget)
        layout()->addWidget(widget);
}

void RibbonSplashScreen::start(QWidget *window)
{
    if (window == this || !window)
        return;
    if (home)
        home->removeEventFilter(this);
    waitingForPaint = false;
    fallback.stop();
    home = window;
    if (!content)
        setContentWidget(new RibbonSplashScreenContent);
    adjustSize();
    if (const auto *screen = home->screen())
        move(screen->availableGeometry().center() - rect().center());
    show();
    raise();
    minimumDelay.start(qMax(0, delayMS));
}

void RibbonSplashScreen::showLoadingLog(const QString &message, const QVariant &details)
{
    if (auto *standard = qobject_cast<RibbonSplashScreenContent *>(content.data()))
        standard->setLogText(message);
    emit loadingLog(message, details);
}

bool RibbonSplashScreen::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == home && waitingForPaint && event->type() == QEvent::Paint) {
        waitingForPaint = false;
        fallback.start(0);
    }
    return QWidget::eventFilter(obj, event);
}

void RibbonSplashScreen::hideEvent(QHideEvent *)
{
    minimumDelay.stop();
    fallback.stop();
    if (home)
        home->removeEventFilter(this);
    waitingForPaint = false;
}

void RibbonSplashScreen::finish()
{
    hide();
    if (releaseContentOnFinish)
        setContentWidget(nullptr);
    emit finished();
}

} // namespace RibbonUIWidget
