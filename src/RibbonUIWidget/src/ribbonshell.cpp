#include "ribbonshell.h"
#include "ribbonwidgettheme.h"
#include "ribbonoverlays.h"
#include "ribbonvisuals.h"

#include <QApplication>
#include <QDesktopServices>
#include <QGraphicsOpacityEffect>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QOperatingSystemVersion>
#include <QPainter>
#include <QPushButton>
#include <QScrollBar>
#include <QUrl>
#include <QWindow>
#include <cmath>

namespace RibbonUIWidget {
namespace {
QFont shellFont(const QWidget *w, int pixels, bool bold = false)
{
    QFont f = w->font();
#ifdef Q_OS_WIN
    f.setFamily(QStringLiteral("Microsoft YaHei UI"));
#elif defined(Q_OS_MACOS)
    f.setFamily(QStringLiteral("PingFang SC"));
#endif
    f.setPixelSize(pixels);
    f.setBold(bold);
    return f;
}

QColor alpha(QColor color, qreal opacity)
{
    color.setAlphaF(opacity);
    return color;
}

void run(QVariantAnimation &motion, int ms, QVariant from, QVariant to,
         QEasingCurve::Type easing = QEasingCurve::OutSine)
{
    motion.stop();
    motion.setDuration(ms);
    motion.setEasingCurve(easing);
    motion.setStartValue(from);
    motion.setEndValue(to);
    motion.start();
}

void focusFrame(const QWidget *w, QPainter &p)
{
    if (w->hasFocus() && w->testAttribute(Qt::WA_KeyboardFocusChange)) {
        p.setPen(widgetPalette(w).accent);
        p.setBrush(Qt::NoBrush);
        p.drawRoundedRect(QRectF(w->rect()).adjusted(.5,.5,-.5,-.5), 4, 4);
    }
}

void transparentScroll(QScrollArea *area)
{
    area->setFrameShape(QFrame::NoFrame);
    area->setWidgetResizable(true);
    area->setAutoFillBackground(false);
    area->viewport()->setAutoFillBackground(false);
    area->widget()->setAutoFillBackground(false);
    area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
}

bool horizontalWheel(QScrollArea *area, QWheelEvent *event)
{
    auto *scroll = area->horizontalScrollBar();
    if (scroll->maximum() <= 0)
        return false;
    QPoint delta = event->pixelDelta();
    if (delta.isNull())
        delta = event->angleDelta() / 2;
    scroll->setValue(scroll->value() - (delta.x() ? delta.x() : delta.y()));
    event->accept();
    return true;
}

void maximize(QWidget *w)
{
    if (w->isMaximized())
        w->showNormal();
    else
        w->showMaximized();
}

int windowRadius(const QWidget *w)
{
    if (w->window()->isMaximized() || w->window()->isFullScreen())
        return 0;
#ifdef Q_OS_WIN
    return QOperatingSystemVersion::current().microVersion() >= 22000 ? 7 : 0;
#else
    return 10;
#endif
}

// Draw caption actions using the same regular/filled glyphs as Quick.
class ShellAction : public QAbstractButton
{
public:
    ShellAction(QWidget *parent, RibbonUICore::Icon icon, const QString &tip)
        : QAbstractButton(parent), glyph(icon)
    {
        setToolTip(tip);
        setAccessibleName(tip);
        setFixedSize(29, 26);
        setAttribute(Qt::WA_Hover);
    }
    RibbonUICore::Icon glyph;
    bool caption = false;
    bool backstage = false;
    QColor hover, pressed;
    int pixels = 16;
    QSize sizeHint() const override { return size(); }
protected:
    void paintEvent(QPaintEvent *) override
    {
        const auto c = widgetPalette(this);
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        const bool lightText = caption && !widgetModern(this);
        QColor ink = lightText ? c.onBrand : c.ink;
        const bool active = (glyph == RibbonUICore::Icon::PinOff && window()->windowFlags().testFlag(Qt::WindowStaysOnTopHint))
                || (glyph == RibbonUICore::Icon::DarkTheme && widgetDark(this));
        if (!backstage && (underMouse() || isDown() || active)) {
            const QColor bg = isDown() || active ? pressed : hover;
            p.setPen(Qt::NoPen);
            p.setBrush(bg.isValid() ? bg : alpha(c.ink, isDown() || active ? .25 : .13));
            p.drawRoundedRect(rect(), 4, 4);
        }
        RibbonUICore::Icon icon = glyph;
        if (icon == RibbonUICore::Icon::ArrowMaximize && window()->isMaximized())
            icon = RibbonUICore::Icon::ArrowMinimize;
        if (icon == RibbonUICore::Icon::PinOff && active)
            icon = RibbonUICore::Icon::Pin;
        const int x = backstage ? 3 : (width() - pixels) / 2;
        p.save();
        if (glyph == RibbonUICore::Icon::Open) {
            p.translate(width(), 0);
            p.rotate(90);
        }
        widgetIcon(RibbonUICore::codepoint(icon), pixels, ink, underMouse() || isDown()).paint(
                    &p, x, (height() - pixels) / 2, pixels, pixels);
        p.restore();
        if (backstage) {
            p.setPen(ink);
            p.setFont(shellFont(this, 13));
            p.drawText(rect().adjusted(pixels + 8, 0, 0, 0), Qt::AlignVCenter | Qt::AlignLeft, text());
        }
        focusFrame(this, p);
    }
};

void captionActions(QWidget *owner, QHBoxLayout *row, bool caption)
{
#ifndef Q_OS_MACOS
    auto action = [&](RibbonUICore::Icon glyph, const QString &tip, const char *name, QRgb hover, QRgb pressed) {
        auto b = new ShellAction(owner, glyph, tip);
        b->caption = caption;
        b->setObjectName(QString::fromLatin1(name));
        b->hover = QColor::fromRgb(hover);
        b->pressed = QColor::fromRgb(pressed);
        row->addWidget(b);
        return b;
    };
    auto expand = action(RibbonUICore::Icon::ArrowMaximize, RibbonTitleBar::tr("Maximize"), "maximizeBtn", 0x61C554, 0x48953F);
    auto minimize = action(RibbonUICore::Icon::Subtract, RibbonTitleBar::tr("Minimize"), "minimizeBtn", 0xF4BE4F, 0xB78F3B);
    auto close = action(RibbonUICore::Icon::Dismiss, RibbonTitleBar::tr("Close"), "closeBtn", 0xED6B5E, 0xB55149);
    QObject::connect(expand, &QAbstractButton::clicked, owner, [owner] { maximize(owner->window()); });
    QObject::connect(minimize, &QAbstractButton::clicked, owner, [owner] { owner->window()->showMinimized(); });
    QObject::connect(close, &QAbstractButton::clicked, owner, [owner] { owner->window()->close(); });
#else
    Q_UNUSED(owner)
    Q_UNUSED(row)
    Q_UNUSED(caption)
#endif
}

class StyleSwitch : public QAbstractButton
{
public:
    explicit StyleSwitch(QWidget *parent) : QAbstractButton(parent)
    {
        setText(tr("Style"));
        setFixedHeight(26);
        connect(&motion, &QVariantAnimation::valueChanged, this, [this] { update(); });
        connect(this, &QAbstractButton::clicked, this, [this] {
            const bool modern = !widgetModern(this);
            setWidgetTheme(window(), widgetDark(this), modern, widgetAccent(this));
            run(motion, 150, modern ? 0. : 1., modern ? 1. : 0.);
        });
    }
    QSize sizeHint() const override
    {
        return {trackWidth() + 9 + QFontMetrics(shellFont(this, 12)).horizontalAdvance(text()), 26};
    }
    void paintEvent(QPaintEvent *) override
    {
        const auto c = widgetPalette(this);
        const bool modern = widgetModern(this);
        const qreal t = motion.state() == QAbstractAnimation::Running
                ? motion.currentValue().toReal() : (modern ? 1. : 0.);
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(widgetDark(this) ? QColor(Qt::white) : QColor("#616161"));
        const int w = trackWidth();
        p.setBrush(modern ? QColor("#BEC1C9") : c.styleSwitch);
        p.drawRoundedRect(QRectF(2.5, 3.5, w - 1, 19), 10, 10);
        p.setPen(Qt::NoPen);
        p.setBrush(QColor("#F9F9F9"));
        p.drawEllipse(QPointF(12 + (w - 20) * t, 13), 6, 6);
        p.setFont(shellFont(this, 9, true));
        p.setPen(modern ? Qt::black : Qt::white);
        p.drawText(QRect(modern ? 6 : 21, 3, w - 23, 20), Qt::AlignCenter, modern ? tr("Modern") : tr("Classic"));
        p.setFont(shellFont(this, 12));
        p.setPen(modern ? c.ink : c.onBrand);
        p.drawText(rect().adjusted(w + 6, -1, 0, -1), Qt::AlignVCenter | Qt::AlignLeft, text());
        focusFrame(this, p);
    }
private:
    int trackWidth() const
    {
        const QFontMetrics fm(shellFont(this, 9, true));
        return qMax(fm.horizontalAdvance(tr("Modern")), fm.horizontalAdvance(tr("Classic"))) + 28;
    }
    QVariantAnimation motion;
};
} // namespace

RibbonTabButton::RibbonTabButton(QWidget *parent) : QAbstractButton(parent)
{
    setCheckable(true);
    setAttribute(Qt::WA_Hover);
    setFocusPolicy(Qt::StrongFocus);
    connect(this, &QAbstractButton::toggled, this, [this] { animateUnderline(); });
    connect(this, &QAbstractButton::clicked, this, [this] { emit foldRequested(isChecked() && !folded); });
    connect(&underline, &QVariantAnimation::valueChanged, this, [this] { update(); });
}

void RibbonTabButton::nextCheckState()
{
    if (isCheckable())
        setChecked(true);
}

void RibbonTabButton::setFolded(bool on)
{
    folded = on;
    animateUnderline();
    update();
}

void RibbonTabButton::setHighlighted(bool on)
{
    highlighted = on;
    update();
}

QSize RibbonTabButton::sizeHint() const
{
    const QFontMetrics fm(shellFont(this, 13, true));
    return {fm.horizontalAdvance(text()) + (isCheckable() ? 27 : 6), fm.height() + 13};
}

void RibbonTabButton::animateUnderline()
{
    const int width = underMouse() && !folded && isChecked() ? 15 : 0;
    if (underline.endValue().toInt() != width)
        run(underline, 150, underline.currentValue().toInt(), width);
}

bool RibbonTabButton::event(QEvent *event)
{
    if (event->type() == QEvent::HoverEnter || event->type() == QEvent::HoverLeave)
        animateUnderline();
    return QAbstractButton::event(event);
}

void RibbonTabButton::paintEvent(QPaintEvent *)
{
    const auto c = widgetPalette(this);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.setFont(shellFont(this, 13, isChecked()));
    p.setPen(!isEnabled() ? c.disabled : highlighted ? c.tabHighlight : c.ink);
    p.drawText(rect().translated(0, -1), Qt::AlignCenter, text());
    const bool selected = isChecked() && !folded;
    if (isEnabled() && (underMouse() || selected)) {
        const int length = qMin(width(), p.fontMetrics().horizontalAdvance(text()) + underline.currentValue().toInt());
        p.setPen(Qt::NoPen);
        p.setBrush(selected ? c.accent : widgetDark(this) ? QColor("#666666")
                            : widgetModern(this) ? QColor("#A2A2A2") : QColor("#D1D1D1"));
        p.drawRoundedRect((width() - length) / 2, height() - 5, length, 2, 1, 1);
    }
    focusFrame(this, p);
}

RibbonTabGroup::RibbonTabGroup(QWidget *parent) : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Expanding);
    content = new QHBoxLayout(this);
    content->setContentsMargins(5, 5, 6, 5);
    content->setSpacing(0);
    auto button = new ShellAction(this, RibbonUICore::Icon::Open, tr("Open"));
    button->setFixedSize(24, 24);
    button->pixels = 14;
    external = button;
    button->hide();
    connect(external, &QAbstractButton::clicked, this, &RibbonTabGroup::openExternal);
}

void RibbonTabGroup::setText(const QString &text)
{
    caption = text;
    content->setContentsMargins(5, 5, 6, text.isEmpty() ? 5 : 10 + QFontMetrics(shellFont(this, 12, true)).height());
    external->setToolTip(tr("Open %1").arg(text));
    updateGeometry();
    update();
}

void RibbonTabGroup::setShowBorder(bool value)
{
    divider = value;
    update();
}

void RibbonTabGroup::setShowOpenExternal(bool value)
{
    external->setVisible(value);
    updateGeometry();
    update();
}

QSize RibbonTabGroup::sizeHint() const
{
    const int label = QFontMetrics(shellFont(this, 12, true)).horizontalAdvance(caption);
    return content->sizeHint().expandedTo({label + (showOpenExternal() ? 50 : 12), 30});
}

void RibbonTabGroup::paintEvent(QPaintEvent *)
{
    const auto c = widgetPalette(this);
    QPainter p(this);
    if (divider)
        p.fillRect(width() - 1, 7, 1, height() - 15, c.line);
    p.setPen(c.ink);
    p.setFont(shellFont(this, 12, true));
    p.drawText(rect().adjusted(0, 0, 0, -6), Qt::AlignHCenter | Qt::AlignBottom, caption);
}

void RibbonTabGroup::resizeEvent(QResizeEvent *)
{
    external->move(width() - external->width(), height() - external->height());
    external->raise();
}

RibbonTabPage::RibbonTabPage(QWidget *parent) : QScrollArea(parent)
{
    auto container = new QWidget;
    row = new QHBoxLayout(container);
    row->setContentsMargins(0, 0, 0, 0);
    row->setSpacing(0);
    row->setAlignment(Qt::AlignLeft);
    setWidget(container);
    transparentScroll(this);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    horizontalScrollBar()->setStyleSheet(QStringLiteral(
        "QScrollBar:horizontal{height:3px;background:transparent;}"
        "QScrollBar::handle:horizontal{background:palette(mid);border-radius:1px;min-width:16px;}"
        "QScrollBar::add-line:horizontal,QScrollBar::sub-line:horizontal{width:0;}"));
    timer.setSingleShot(true);
    connect(&timer, &QTimer::timeout, this, &RibbonTabPage::load);
}

void RibbonTabPage::setTitle(const QString &title)
{
    if (caption != title) {
        caption = title;
        emit titleChanged(caption);
    }
}

void RibbonTabPage::addGroup(QWidget *group)
{
    insertGroup(count(), group);
}

void RibbonTabPage::insertGroup(int index, QWidget *group)
{
    if (!group)
        return;
    index = qBound(0, index, count());
    int layoutIndex = 0;
    for (int i = 0; i < index; ++i)
        if (groups.at(i).widget)
            ++layoutIndex;
    groups.insert(index, Group{group, {}});
    row->insertWidget(layoutIndex, group);
    ready();
}

QWidget *RibbonTabPage::takeGroup(int index)
{
    if (index < 0 || index >= count())
        return nullptr;
    auto *group = groups.takeAt(index).widget.data();
    if (group) {
        row->removeWidget(group);
        group->hide();
        group->setParent(nullptr);
    }
    ready();
    return group;
}

void RibbonTabPage::addGroupFactory(Factory factory)
{
    if (!factory)
        return;
    groups.append(Group{nullptr, std::move(factory)});
    if (active && !timer.isActive())
        load();
}

QWidget *RibbonTabPage::getItem(int index) const { return groups.value(index).widget; }

bool RibbonTabPage::animationsActive() const
{
    return selected && isVisible() && !window()->isMinimized();
}

void RibbonTabPage::activate(int distance)
{
    selected = distance == 0;
    active = distance <= 1;
    if (!active) {
        timer.stop();
        for (auto &group : groups) {
            if (group.factory && group.widget) {
                row->removeWidget(group.widget);
                group.widget->hide();
                group.widget->deleteLater();
                group.widget = nullptr;
            }
        }
    } else if (selected || !preloadDelay()) {
        timer.stop();
        load();
    } else if (!timer.isActive()) {
        timer.start();
    }
}

void RibbonTabPage::load()
{
    bool added = false;
    for (int i = 0; i < count(); ++i) {
        auto &group = groups[i];
        if (!group.widget && group.factory) {
            group.widget = group.factory(widget());
            if (group.widget) {
                row->insertWidget(i, group.widget);
                added = true;
            }
        }
    }
    if (added)
        ready();
}

void RibbonTabPage::ready()
{
    if (pending)
        return;
    pending = true;
    QTimer::singleShot(0, this, [this] {
        pending = false;
        if (row->count() == count())
            emit containerItemUpdated();
    });
}

void RibbonTabPage::showEvent(QShowEvent *event)
{
    QScrollArea::showEvent(event);
    if (!active)
        activate(0);
}

void RibbonTabPage::wheelEvent(QWheelEvent *event)
{
    if (!horizontalWheel(this, event))
        QScrollArea::wheelEvent(event);
}

RibbonTabBar::RibbonTabBar(QWidget *parent) : QWidget(parent)
{
    auto column = new QVBoxLayout(this);
    column->setContentsMargins(0, widgetModern(this) ? 5 : 1, 0, 0);
    column->setSpacing(0);
    auto header = new QHBoxLayout;
    header->setContentsMargins(0, 0, 10, 0);
    header->setSpacing(0);
    column->addLayout(header);
    column->addStretch();
    strip = new QScrollArea(this);
    auto row = new QWidget;
    tabs = new QHBoxLayout(row);
    tabs->setContentsMargins(5, 0, 0, 0);
    tabs->setSpacing(0);
    tabs->setAlignment(Qt::AlignLeft);
    settings = new RibbonTabButton(row);
    settings->setCheckable(false);
    settings->setText(tr("Settings"));
    tabs->addWidget(settings);
    tabs->addSpacing(12);
    strip->setWidget(row);
    transparentScroll(strip);
    strip->setFixedHeight(settings->sizeHint().height());
    header->addWidget(strip, 1);
    tools = new QHBoxLayout;
    tools->setDirection(QBoxLayout::RightToLeft);
    tools->setSpacing(10);
    header->addLayout(tools);
    connect(settings, &QAbstractButton::clicked, this, &RibbonTabBar::settingsBtnClicked);
    viewport = new QWidget(this);
    collapse = new ShellAction(this, RibbonUICore::Icon::ChevronUp, tr("Hide"));
    collapse->setObjectName(QStringLiteral("foldButton"));
    collapse->setFixedSize(24, 22);
    connect(collapse, &QAbstractButton::clicked, this, [this] { setFolded(true); });
    connect(&folding, &QVariantAnimation::valueChanged, this, [this](const QVariant &v) { setFixedHeight(v.toInt()); });
    connect(&sliding, &QVariantAnimation::valueChanged, this, [this] { arrange(); });
    connect(&sliding, &QVariantAnimation::finished, this, &RibbonTabBar::finishSlide);
    reopen.setSingleShot(true);
    connect(&reopen, &QTimer::timeout, this, [this] { setFolded(false); });
    setFixedHeight(targetHeight());
    strip->viewport()->installEventFilter(this);
}

bool RibbonTabBar::eventFilter(QObject *object, QEvent *event)
{
    if (object == strip->viewport() && event->type() == QEvent::Wheel)
        return horizontalWheel(strip, static_cast<QWheelEvent *>(event));
    return QWidget::eventFilter(object, event);
}

int RibbonTabBar::targetHeight() const
{
    return folded ? strip->height() + (widgetModern(this) ? 6 : 2) : widgetModern(this) ? 200 : 180;
}

void RibbonTabBar::setShowSettingsBtn(bool value)
{
    settings->setVisible(value);
}

int RibbonTabBar::addPage(RibbonTabPage *page, bool highlight)
{
    return insertPage(count(), page, highlight);
}

int RibbonTabBar::insertPage(int index, RibbonTabPage *page, bool highlight)
{
    if (!page || pages.contains(page))
        return pages.indexOf(page);
    index = qBound(0, index, count());
    if (index < count() && previous >= 0)
        finishSlide();
    page->setParent(viewport);
    page->hide();
    pages.insert(index, page);
    auto button = new RibbonTabButton(strip->widget());
    button->setText(page->title());
    button->setHighlighted(highlight);
    button->setFolded(folded);
    buttons.insert(index, button);
    tabs->insertWidget(index, button);
    connect(page, &RibbonTabPage::titleChanged, button, &QAbstractButton::setText);
    connect(button, &RibbonTabButton::foldRequested, this, [this, button](bool requested) {
        const int i = buttons.indexOf(button);
        if (i == current)
            setFolded(requested);
        else
            setPage(i);
    });
    if (current < 0)
        setPage(0);
    else if (index == count() - 1)
        page->activate(index - current);
    else {
        if (index <= current) {
            ++current;
            emit currentChanged(current);
        }
        preload();
        arrange();
    }
    return index;
}

void RibbonTabBar::deletePage(int index)
{
    if (auto *page = takePage(index))
        page->deleteLater();
}

RibbonTabPage *RibbonTabBar::takePage(int index)
{
    if (index < 0 || index >= count())
        return nullptr;
    finishSlide();
    auto button = buttons.takeAt(index);
    tabs->removeWidget(button);
    button->hide();
    button->deleteLater();
    auto page = pages.takeAt(index);
    page->hide();
    page->activate(count() + 2);
    page->setParent(nullptr);
    const int next = qMin(current - (index < current ? 1 : 0), count() - 1);
    if (current != next || index == current) {
        current = next;
        if (current >= 0)
            buttons.at(current)->setChecked(true);
        emit currentChanged(current);
    }
    preload();
    arrange();
    return page;
}

void RibbonTabBar::preload()
{
    for (int i = 0; i < count(); ++i)
        if (i != previous)
            pages[i]->activate(qAbs(i - current));
}

void RibbonTabBar::finishSlide()
{
    sliding.stop();
    previous = -1;
    preload();
    arrange();
}

void RibbonTabBar::setPage(int index)
{
    if (index < 0 || index >= count())
        return;
    if (folded)
        setFolded(false);
    if (current == index)
        return;
    if (previous >= 0)
        finishSlide();
    if (current >= 0) {
        buttons[current]->setChecked(false);
        pages[current]->selected = false;
        if (isVisible())
            previous = current;
    }
    current = index;
    buttons[index]->setChecked(true);
    strip->ensureWidgetVisible(buttons[index], 5, 0);
    preload();
    if (previous >= 0)
        run(sliding, 250, 0., 1., QEasingCurve::InOutQuad);
    arrange();
    emit currentChanged(index);
}

void RibbonTabBar::setFolded(bool value)
{
    reopen.stop();
    if (value == folded)
        return;
    folded = value;
    for (auto button : buttons)
        button->setFolded(folded);
    collapse->setVisible(!folded);
    if (isVisible())
        run(folding, 167, height(), targetHeight());
    else
        setFixedHeight(targetHeight());
    emit foldedChanged(folded);
}

void RibbonTabBar::refresh()
{
    if (!folded) {
        setFolded(true);
        reopen.start(500);
    }
}

void RibbonTabBar::arrange()
{
    const int inset = widgetModern(this) ? 10 : 0;
    const int top = strip->height() + (inset ? 9 : 1);
    viewport->setGeometry(inset, top + inset, qMax(0, width() - 28 - 2 * inset),
                          qMax(0, height() - top - 1 - 2 * inset));
    collapse->move(width() - inset - 26, height() - inset - 27);
    const int slideWidth = viewport->width() * (current > previous ? 1 : -1);
    const int offset = previous < 0 ? 0 : qRound(slideWidth * (1. - sliding.currentValue().toReal()));
    for (int i = 0; i < count(); ++i) {
        const bool active = viewport->height() > 0 && (i == current || i == previous);
        if (active)
            pages[i]->setGeometry(viewport->rect().translated(i == current ? offset : offset - slideWidth, 0));
        pages[i]->setVisible(active);
    }
}

void RibbonTabBar::changeEvent(QEvent *event)
{
    QWidget::changeEvent(event);
    if (event->type() == QEvent::StyleChange) {
        layout()->setContentsMargins(0, widgetModern(this) ? 5 : 1, 0, 0);
        folding.stop();
        setFixedHeight(targetHeight());
        arrange();
    }
}

void RibbonTabBar::showEvent(QShowEvent *)
{
    setFixedHeight(targetHeight());
    arrange();
}

void RibbonTabBar::resizeEvent(QResizeEvent *) { arrange(); }

void RibbonTabBar::paintEvent(QPaintEvent *)
{
    const auto c = widgetPalette(this);
    QPainter p(this);
    if (!widgetModern(this)) {
        p.fillRect(rect(), c.ribbon);
        p.fillRect(0, height() - 1, width(), 1, widgetDark(this) ? Qt::black : QColor("#CCCCCC"));
        return;
    }
    if (!panelPaintedByWindow)
        paintModernPanel(p, {}, 0);
}

void RibbonTabBar::paintModernPanel(QPainter &p, QPoint origin, int notificationHeight) const
{
    if (folded && folding.state() != QAbstractAnimation::Running)
        return;
    QRect box = rect().translated(origin).adjusted(10, strip->height() + 19, -10,
                                                   -11 + notificationHeight);
    const auto c = widgetPalette(this);
    if (box.isEmpty())
        return;
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(Qt::NoPen);
    // Approximate the Gaussian falloff of RectangularGlow without blurring children.
    for (int i = 12; i > 0; --i) {
        p.setBrush(alpha(c.ink, .015 * std::exp(-i * i / 50.)));
        p.drawRoundedRect(box.adjusted(-i, -i, i, i), 10 + i, 10 + i);
    }
    p.setBrush(c.ribbon);
    p.drawRoundedRect(box, RibbonUICore::Metrics{}.panelRadius, RibbonUICore::Metrics{}.panelRadius);
}

RibbonView::RibbonView(QWidget *parent) : QWidget(parent)
{
    content = new QVBoxLayout(this);
    setSpacing(5);
    setBorderFix(0, 0);
}

void RibbonView::setBorderFix(int top, int bottom)
{
    content->setContentsMargins(0, qMax(0, top), 0, qMax(0, bottom));
}

void RibbonView::setBackgroundColor(QColor color)
{
    fill = color;
    update();
}

QColor RibbonView::backgroundColor() const
{
    return fill.isValid() ? fill : widgetDark(this) ? QColor("#282828") : QColor("#ECECEC");
}

void RibbonView::setBackgroundVisible(bool show)
{
    visibleOverride = show;
    update();
}

bool RibbonView::backgroundVisible() const
{
    return visibleOverride < 0 ? !widgetModern(this) : bool(visibleOverride);
}

void RibbonView::paintEvent(QPaintEvent *)
{
    if (backgroundVisible())
        QPainter(this).fillRect(rect(), backgroundColor());
}

RibbonTitleBar::RibbonTitleBar(QWidget *parent) : QWidget(parent)
{
    setFixedHeight(30);
    auto row = new QHBoxLayout(this);
    row->setContentsMargins(10, 0, 10, 0);
    row->setSpacing(0);
    left = new QHBoxLayout;
    left->setSpacing(1);
    row->addLayout(left);
    row->addStretch();
    right = new QHBoxLayout;
    right->setDirection(QBoxLayout::RightToLeft);
    right->setSpacing(1);
    row->addLayout(right);
    auto pinButton = new ShellAction(this, RibbonUICore::Icon::PinOff, tr("Stay on Top"));
    pinButton->caption = true;
    pin = pinButton;
    row->addWidget(pin);
    row->addSpacing(1);
    auto dark = new ShellAction(this, RibbonUICore::Icon::DarkTheme, tr("Dark Mode"));
    dark->caption = true;
    dark->hover = alpha(Qt::black, .3);
    dark->pressed = alpha(Qt::black, .4);
    pinButton->hover = dark->hover;
    pinButton->pressed = dark->pressed;
    darkButton = dark;
    row->addWidget(dark);
    row->addSpacing(3);
    styleSwitch = new StyleSwitch(this);
    row->addWidget(styleSwitch);
    row->addSpacing(1);
    captionActions(this, row, true);
    connect(pin, &QAbstractButton::clicked, this, [this] {
        auto *host = window();
        const auto state = host->windowState();
        host->setWindowFlag(Qt::WindowStaysOnTopHint, !host->windowFlags().testFlag(Qt::WindowStaysOnTopHint));
        host->setWindowState(state);
        host->show();
    });
    connect(dark, &QAbstractButton::clicked, this, [this] {
        setWidgetTheme(window(), !widgetDark(this), widgetModern(this), widgetAccent(this));
    });
}

void RibbonTitleBar::setShowPinBtn(bool value) { pin->setVisible(value); }
void RibbonTitleBar::setShowDarkmodeBtn(bool value) { darkButton->setVisible(value); }
void RibbonTitleBar::setShowStyleSwitch(bool value) { styleSwitch->setVisible(value); }

QSize RibbonTitleBar::minimumSizeHint() const
{
    const int title = fontMetrics().horizontalAdvance(window()->windowTitle()) + (window()->windowIcon().isNull() ? 0 : 21);
    const int actions = layout()->sizeHint().width() - 20 - left->sizeHint().width();
    return {title + 20 + 2 * qMax(left->sizeHint().width(), actions), 30};
}

void RibbonTitleBar::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    const auto c = widgetPalette(this);
    if (!widgetModern(this))
        p.fillRect(rect(), c.brand);
    const QIcon icon = window()->windowIcon();
    const int offset = icon.isNull() ? 0 : 21;
    const int length = fontMetrics().horizontalAdvance(window()->windowTitle());
    const int start = (width() - length - offset) / 2;
    if (offset)
        icon.paint(&p, start, 7, 16, 16);
    p.setPen(widgetModern(this) ? c.ink : c.onBrand);
    p.drawText(rect().adjusted(offset, 0, 0, 0).translated(-1, -1), Qt::AlignCenter, window()->windowTitle());
}

void RibbonTitleBar::mouseDoubleClickEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
        maximize(window());
}

void RibbonTitleBar::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton)
        return;
    dragOffset = mapTo(window(), event->pos());
    if (auto *handle = window()->windowHandle())
        handle->startSystemMove();
}

void RibbonTitleBar::mouseMoveEvent(QMouseEvent *event)
{
    if (event->buttons().testFlag(Qt::LeftButton) && !window()->isMaximized())
        window()->move(mapToGlobal(event->pos()) - dragOffset);
}

RibbonBottomBar::RibbonBottomBar(QWidget *parent) : QWidget(parent)
{
    setFixedHeight(25);
    auto row = new QHBoxLayout(this);
    row->setContentsMargins(20, 0, 22, 1);
    left = new QHBoxLayout;
    right = new QHBoxLayout;
    left->setSpacing(1);
    right->setSpacing(1);
    right->setDirection(QBoxLayout::RightToLeft);
    row->addLayout(left);
    row->addStretch();
    row->addLayout(right);
    auto button = new QPushButton(tr("Designed with RibbonUI V%1").arg(QStringLiteral(RIBBONUI_WIDGET_VERSION)), this);
    button->setFlat(true);
    button->setFont(shellFont(this, 12));
    row->addWidget(button);
    version = button;
    connect(button, &QPushButton::clicked, this, [] {
        QDesktopServices::openUrl(QUrl(QStringLiteral("https://github.com/mentalfl0w/RibbonUI")));
    });
}

void RibbonBottomBar::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    const bool dark = widgetDark(this);
    if (widgetModern(this)) {
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(Qt::NoPen);
        p.setBrush(dark ? QColor("#141414") : QColor("#F5F5F5"));
        const int r = qMax(0, windowRadius(this) - 1);
        p.drawRoundedRect(rect().adjusted(0, -r, 0, 0), r, r);
        p.fillRect(0, 0, width(), 1, dark ? QColor("#3B3A39") : QColor(Qt::white));
    } else {
        QLinearGradient g(0, 0, 0, height());
        g.setColorAt(0, dark ? QColor("#474949") : QColor("#E4E3E4"));
        g.setColorAt(.5, dark ? QColor("#434444") : QColor("#DFDEDE"));
        g.setColorAt(1, dark ? QColor("#3D3D3D") : QColor("#D9D9D9"));
        p.fillRect(rect(), g);
        p.fillRect(0, 0, width(), 1, dark ? QColor("#282828") : QColor("#A1A2A2"));
    }
}

namespace {
// Keep the frame hit targets independent of the children underneath. This
// also permits resizing a classic window with no visible outline.
class ResizeFrame : public QWidget
{
public:
    explicit ResizeFrame(QWidget *parent) : QWidget(parent) { setMouseTracking(true); }
    void sync()
    {
        setGeometry(parentWidget()->rect());
        setMask(QRegion(rect()).subtracted(QRegion(rect().adjusted(4, 4, -4, -4))));
        setVisible(!window()->isMaximized() && !window()->isFullScreen());
        raise();
    }
protected:
    void mouseMoveEvent(QMouseEvent *event) override
    {
        const auto e = edges(event->pos());
        if (e == (Qt::LeftEdge | Qt::TopEdge) || e == (Qt::RightEdge | Qt::BottomEdge))
            setCursor(Qt::SizeFDiagCursor);
        else if (e == (Qt::RightEdge | Qt::TopEdge) || e == (Qt::LeftEdge | Qt::BottomEdge))
            setCursor(Qt::SizeBDiagCursor);
        else
            setCursor(e.testFlag(Qt::LeftEdge) || e.testFlag(Qt::RightEdge) ? Qt::SizeHorCursor : Qt::SizeVerCursor);
    }
    void mousePressEvent(QMouseEvent *event) override
    {
        const auto e = edges(event->pos());
        if (event->button() == Qt::LeftButton && e && window()->windowHandle())
            window()->windowHandle()->startSystemResize(e);
    }
private:
    Qt::Edges edges(const QPoint &pos) const
    {
        Qt::Edges result;
        if (pos.x() < 7) result |= Qt::LeftEdge;
        if (pos.y() < 7) result |= Qt::TopEdge;
        if (pos.x() >= width() - 7) result |= Qt::RightEdge;
        if (pos.y() >= height() - 7) result |= Qt::BottomEdge;
        return result;
    }
};
} // namespace

RibbonWindow::RibbonWindow(QWidget *parent)
    : QWidget(parent, Qt::Window | Qt::FramelessWindowHint)
{
    setAttribute(Qt::WA_TranslucentBackground);
    frame = new QVBoxLayout(this);
    frame->setSpacing(0);
    title = new RibbonTitleBar(this);
    frame->addWidget(title);
    content = new QVBoxLayout;
    content->setContentsMargins(0, 0, 0, 0);
    content->setSpacing(0);
    frame->addLayout(content, 1);
    resizeFrame = new ResizeFrame(this);
    shade = new RibbonSurface(this);
    shade->setAttribute(Qt::WA_TransparentForMouseEvents);
    connect(this, &QWidget::windowTitleChanged, title, [this] {
        title->updateGeometry();
        title->update();
    });
    connect(this, &QWidget::windowIconChanged, title, [this] {
        title->updateGeometry();
        title->update();
    });
    resize(960, 640);
    updateFrame();
}

void RibbonWindow::setMessageBar(QWidget *widget)
{
    if (messages == widget)
        return;
    if (bar) {
        bar->panelPaintedByWindow = false;
        bar->update();
    }
    if (messages) {
        messages->removeEventFilter(this);
        disconnect(messages, nullptr, this, nullptr);
        content->removeWidget(messages);
        messages->hide();
    }
    if (messageSpace) {
        delete messageSpace;
        messageSpace = nullptr;
    }
    messages = widget;
    if (auto *group = qobject_cast<RibbonMessageBarGroup *>(widget)) {
        messageSpace = new QWidget(this);
        messageSpace->setFixedHeight(0);
        content->insertWidget(0, messageSpace);
        group->setParent(this);
        group->installEventFilter(this);
        connect(group, &RibbonMessageBarGroup::foldedChanged, this, &RibbonWindow::queueMessageLayout);
        connect(group, &RibbonMessageBarGroup::countChanged, this, &RibbonWindow::queueMessageLayout);
        group->show();
        if (bar) {
            bar->panelPaintedByWindow = true;
            bar->update();
        }
        queueMessageLayout();
    } else if (messages) {
        content->insertWidget(0, messages);
        messages->show();
    }
}

bool RibbonWindow::event(QEvent *event)
{
    const bool handled = QWidget::event(event);
    if (event->type() == QEvent::LayoutRequest)
        queueMessageLayout();
    return handled;
}

bool RibbonWindow::eventFilter(QObject *object, QEvent *event)
{
    if ((object == messages || object == bar) && event->type() == QEvent::Resize)
        queueMessageLayout();
    return QWidget::eventFilter(object, event);
}

void RibbonWindow::queueMessageLayout()
{
    if (!messageSpace || messageLayoutPending)
        return;
    messageLayoutPending = true;
    QTimer::singleShot(0, this, [this] {
        messageLayoutPending = false;
        layoutMessages();
    });
}

void RibbonWindow::layoutMessages()
{
    if (!messageSpace)
        return;
    auto *group = qobject_cast<RibbonMessageBarGroup *>(messages.data());
    if (!group)
        return;
    const bool folded = group->folded();
    const bool foldedTab = !bar || bar->isFolded();
    const bool modern = widgetModern(this);
    const int inset = modern && folded && !foldedTab ? 10 : 0;
    const int overlap = inset;
    const int top = content->geometry().top() - overlap;
    const int end = bottom ? bottom->y() : height() - borderWidth();
    group->setPanelGeometry(inset, foldedTab, qMax(0, end - top));
    group->setGeometry(borderWidth(), top, width() - 2 * borderWidth(), group->height());
    messageSpace->setFixedHeight(folded ? qMax(0, group->currentMessageHeight() - overlap) : 0);
    group->stackUnder(shade);
    update();
}

RibbonPopup *RibbonWindow::popup()
{
    if (!panel) {
        panel = new RibbonPopup(this);
        panel->setBlurEnabled(true);
        panel->setTarget(this);
    }
    return panel;
}

void RibbonWindow::setTabBar(RibbonTabBar *tabs)
{
    if (bar == tabs)
        return;
    if (bar) {
        bar->removeEventFilter(this);
        bar->panelPaintedByWindow = false;
        frame->removeWidget(bar);
        bar->hide();
    }
    bar = tabs;
    if (bar) {
        frame->insertWidget(1, bar);
        bar->panelPaintedByWindow = messageSpace != nullptr;
        bar->installEventFilter(this);
        bar->show();
    }
}

void RibbonWindow::setView(QWidget *widget)
{
    if (view == widget)
        return;
    if (view) {
        content->removeWidget(view);
        view->hide();
    }
    view = widget;
    if (view) {
        content->addWidget(view, 1);
        view->show();
    }
}

void RibbonWindow::setBottomBar(RibbonBottomBar *status)
{
    if (bottom == status)
        return;
    if (bottom) {
        frame->removeWidget(bottom);
        bottom->hide();
    }
    bottom = status;
    if (bottom) {
        frame->addWidget(bottom);
        bottom->show();
    }
}

int RibbonWindow::borderWidth() const
{
    return widgetModern(this) && !isMaximized() && !isFullScreen() ? 1 : 0;
}

int RibbonWindow::borderRadius() const { return windowRadius(this); }

void RibbonWindow::updateFrame()
{
    // QWindowKit's one-pixel Windows top adjustment belongs to its Quick
    // border item. The Widgets frame paints the full outline once itself.
    const int w = borderWidth();
    frame->setContentsMargins(w, w, w, w);
    auto *veil = static_cast<RibbonSurface *>(shade);
    veil->setColor(alpha(widgetDark(this) ? Qt::black : Qt::white, .3));
    veil->setRadius(w ? qMax(0, borderRadius() - w) : 0);
    shade->setGeometry(rect().adjusted(w, w, -w, -w));
    shade->setVisible(!isActiveWindow());
    shade->raise();
    static_cast<ResizeFrame *>(resizeFrame)->sync();
    queueMessageLayout();
    if (auto button = title->findChild<QAbstractButton *>(QStringLiteral("maximizeBtn")))
        button->setToolTip(isMaximized() ? tr("Restore") : tr("Maximize"));
    update();
}

void RibbonWindow::showEvent(QShowEvent *) { updateFrame(); }
void RibbonWindow::resizeEvent(QResizeEvent *) { updateFrame(); }

void RibbonWindow::changeEvent(QEvent *event)
{
    QWidget::changeEvent(event);
    if (event->type() == QEvent::WindowStateChange || event->type() == QEvent::ActivationChange ||
        event->type() == QEvent::StyleChange || event->type() == QEvent::PaletteChange)
        updateFrame();
}

void RibbonWindow::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    const auto c = widgetPalette(this);
    const int w = borderWidth();
    p.setPen(w ? QPen(c.windowBorder, w) : QPen(Qt::NoPen));
    p.setBrush(c.canvas);
    const int r = w ? borderRadius() : 0;
    p.drawRoundedRect(QRectF(rect()).adjusted(w * .5, w * .5, -w * .5, -w * .5), r, r);
    if (bar && bar->panelPaintedByWindow && widgetModern(this)) {
        const auto *group = qobject_cast<RibbonMessageBarGroup *>(messages.data());
        const int extension = group && group->folded() && !bar->isFolded()
                ? group->currentMessageHeight() : 0;
        bar->paintModernPanel(p, bar->pos(), extension);
    }
}

void RibbonWindow::closeEvent(QCloseEvent *event)
{
    if (!confirm) {
        event->accept();
        return;
    }
    event->ignore();
    if (!question) {
        question = new RibbonPopupDialog(this);
        question->setBlurEnabled(true);
        question->setTarget(this);
        question->setTitle(tr("Please note"));
        question->setMessage(tr("Do you want to close this window?"));
        question->setNeutralText(tr("Minimize"));
        question->setNegativeText(tr("Cancel"));
        question->setPositiveText(tr("Quit"));
        question->setButtonFlags(RibbonPopupDialog::PositiveButton | RibbonPopupDialog::NegativeButton
                                 | RibbonPopupDialog::NeutralButton);
        connect(question, &RibbonPopupDialog::positiveClicked, this, [this] {
            confirm = false;
            close();
        });
        connect(question, &RibbonPopupDialog::neutralClicked, this, &QWidget::showMinimized);
    }
    question->open();
}

RibbonWindow *RibbonWindow::showWindow(const QString &key, std::function<RibbonWindow *()> factory,
                                        Status status, const QVariantMap &args)
{
    auto *child = windows.value(key).data();
    if (child && status == SingleTask && !child->close())
        return child;
    if (!child || status != SingleInstance) {
        child = factory ? factory() : nullptr;
        if (!child || child == this)
            return nullptr;
        child->setAttribute(Qt::WA_DeleteOnClose);
        windows.insert(key, child);
    }
    for (auto it = args.cbegin(); it != args.cend(); ++it)
        child->setProperty(it.key().toUtf8().constData(), it.value());
    if (child->isMinimized())
        child->showNormal();
    else
        child->show();
    child->raise();
    child->activateWindow();
    return child;
}

RibbonBackStageGroup::RibbonBackStageGroup(QWidget *parent) : QWidget(parent)
{
    content = new QVBoxLayout(this);
    caption = tr("Title");
    updateMargins();
}

void RibbonBackStageGroup::setGroupName(const QString &text)
{
    caption = text;
    update();
}

void RibbonBackStageGroup::setTitleFontSize(int size)
{
    titleSize = qMax(1, size);
    updateMargins();
}

void RibbonBackStageGroup::setBackground(QColor color, int radius)
{
    fill = color;
    corner = qMax(0, radius);
    update();
}

void RibbonBackStageGroup::updateMargins()
{
    const int title = QFontMetrics(shellFont(this, titleSize, divider)).height();
    content->setContentsMargins(inset, inset + title + (divider ? 21 : inset), inset, inset);
    update();
}

void RibbonBackStageGroup::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(widgetPalette(this).ink);
    p.setFont(shellFont(this, titleSize, divider));
    p.drawText(rect().adjusted(inset, inset, -inset, 0), Qt::AlignLeft | Qt::AlignTop, caption);
    if (divider)
        p.fillRect(0, content->contentsMargins().top() - 11, width(), 1,
                   widgetDark(this) ? QColor("#666666") : QColor("#D1D1D1"));
    p.setPen(Qt::NoPen);
    p.setBrush(fill);
    p.drawRoundedRect(rect().marginsRemoved(content->contentsMargins()), corner, corner);
}

RibbonBackStagePage::RibbonBackStagePage(QWidget *parent) : RibbonBackStageGroup(parent)
{
    caption = tr("Name");
    divider = false;
    titleSize = 25;
    setMargins(10);
}

void RibbonBackStagePage::setMargins(int size)
{
    inset = qMax(0, size);
    updateMargins();
}

RibbonBackStageMenuItem::RibbonBackStageMenuItem(QWidget *parent) : QAbstractButton(parent)
{
    setCheckable(true);
    setFocusPolicy(Qt::StrongFocus);
    setAttribute(Qt::WA_Hover);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    setFont(shellFont(this, 13));
}

QSize RibbonBackStageMenuItem::sizeHint() const { return {150, fontMetrics().height() + 20}; }

void RibbonBackStageMenuItem::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    const auto c = widgetPalette(this);
    const bool modern = widgetModern(this);
    if (!modern) {
        if (isChecked())
            p.fillRect(rect(), alpha(c.onBrand, isDown() ? .4 : underMouse() ? .3 : .2));
        else if (underMouse())
            p.fillRect(rect(), alpha(Qt::black, isDown() ? .3 : .2));
    } else if (underMouse()) {
        p.fillRect(3, 2, 2, height() - 4, widgetDark(this) ? QColor("#666666") : QColor("#D1D1D1"));
    }
    const int size = fontMetrics().height();
    if (!icon().isNull())
        icon().paint(&p, 20, (height() - size) / 2, size, size, Qt::AlignCenter,
                     isEnabled() ? QIcon::Normal : QIcon::Disabled, isChecked() ? QIcon::On : QIcon::Off);
    p.setPen(!isEnabled() ? c.disabled : !modern ? c.onBrand
             : isChecked() && !underMouse() ? c.backstageSelected : c.ink);
    const QRect label = rect().adjusted(25 + size, 0, -20, 0);
    p.drawText(label, Qt::AlignLeft | Qt::AlignVCenter, fontMetrics().elidedText(text(), Qt::ElideRight, label.width()));
    focusFrame(this, p);
}

namespace {
class StagePanel : public QWidget
{
public:
    StagePanel(RibbonBackStageView *parent, bool menu) : QWidget(parent), menu(menu) {}
protected:
    void paintEvent(QPaintEvent *) override
    {
        if (!static_cast<RibbonBackStageView *>(parentWidget())->blurEnabled())
            return;
        const bool modern = widgetModern(this);
        const bool dark = widgetDark(this);
        const auto c = widgetPalette(this);
        const QColor base = modern ? (dark ? QColor("#0A0A0A") : QColor("#F0F0F0")) : c.panel;
        const QColor side = modern && !dark ? c.panel : c.backstageBrand;
        QPainter(this).fillRect(rect(), alpha(menu ? side : base, modern ? (menu ? .8 : .92) : .9));
    }
private:
    bool menu;
};

class MenuAccent : public QWidget
{
public:
    explicit MenuAccent(QWidget *parent, bool rule = false) : QWidget(parent), rule(rule)
    {
        setAttribute(Qt::WA_TransparentForMouseEvents);
        if (rule)
            setFixedHeight(1);
    }
protected:
    void paintEvent(QPaintEvent *) override
    {
        const auto c = widgetPalette(this);
        QPainter p(this);
        if (rule) {
            const QColor line = widgetModern(this)
                    ? (widgetDark(this) ? QColor("#666666") : QColor("#D1D1D1"))
                    : (widgetDark(this) ? QColor("#B1B1B1") : alpha(Qt::white, .2));
            p.fillRect(rect().adjusted(20, 0, -20, 0), line);
        } else if (widgetModern(this)) {
            p.fillRect(rect(), c.backstageIndicator);
        }
    }
private:
    bool rule;
};
}

RibbonBackStageView::RibbonBackStageView(QWidget *parent) : QWidget(parent)
{
    if (parent) {
        hide();
        parent->installEventFilter(this);
    }
    setFocusPolicy(Qt::StrongFocus);
    navigation = new StagePanel(this, true);
    auto menu = new QVBoxLayout(navigation);
    menu->setContentsMargins(0, 30, 0, 30);
    menu->setSpacing(5);
    auto goBack = new ShellAction(navigation, RibbonUICore::Icon::ArrowCircleLeft, tr("Back"));
    goBack->setText(tr("Back"));
    goBack->setFixedSize(134, 36);
    goBack->pixels = 30;
    goBack->caption = true;
    goBack->backstage = true;
    menu->addWidget(goBack, 0, Qt::AlignHCenter);
    back = goBack;
    connect(back, &QAbstractButton::clicked, this, &RibbonBackStageView::backBtnClicked);
    connect(this, &RibbonBackStageView::backBtnClicked, this, &RibbonBackStageView::dismiss);

    for (int i = 0; i < 3; ++i) {
        if (i > 0) {
            rules[i - 1] = new MenuAccent(navigation, true);
            rules[i - 1]->hide();
            menu->addWidget(rules[i - 1]);
        }
        auto list = new QWidget(navigation);
        sections[i] = new QVBoxLayout(list);
        sections[i]->setSpacing(0);
        sections[i]->setContentsMargins(0, 0, 0, 0);
        sections[i]->setAlignment(Qt::AlignTop);
        if (i == Body) {
            body = new QScrollArea(navigation);
            body->setWidget(list);
            transparentScroll(body);
            menu->addWidget(body, 1);
            connect(body->verticalScrollBar(), &QScrollBar::valueChanged, this, [this] { moveIndicator(false); });
        } else {
            menu->addWidget(list);
        }
    }
    indicator = new MenuAccent(navigation);
    indicator->hide();
    viewport = new StagePanel(this, false);
    actions = new QWidget(this);
    auto row = new QHBoxLayout(actions);
    row->setContentsMargins(0, 0, 0, 0);
    row->setSpacing(0);
    captionActions(actions, row, false);
    auto opacity = new QGraphicsOpacityEffect(this);
    opacity->setOpacity(1);
    setGraphicsEffect(opacity);
    connect(&transition, &QVariantAnimation::valueChanged, this, [this, opacity](const QVariant &v) {
        opacity->setOpacity(v.toReal());
        arrange();
    });
    connect(&transition, &QVariantAnimation::finished, this, [this, opacity] {
        if (transition.endValue().toReal() == 0.)
            hide();
        opacity->setOpacity(1);
    });
    connect(&selection, &QVariantAnimation::valueChanged, this, [this](const QVariant &y) {
        indicator->move(3, y.toInt());
    });
    connect(&slide, &QVariantAnimation::valueChanged, this, [this] { arrange(); });
    connect(&slide, &QVariantAnimation::finished, this, [this] {
        previous = -1;
        preload();
        arrange();
    });
}

int RibbonBackStageView::addItem(RibbonBackStageMenuItem *item, QWidget *page, MenuItemLocation section)
{
    if (!item)
        return -1;
    return append({item, page, {}}, section);
}

int RibbonBackStageView::addPage(const QString &text, QWidget *page, MenuItemLocation section)
{
    auto item = new RibbonBackStageMenuItem;
    item->setText(text);
    return addItem(item, page, section);
}

int RibbonBackStageView::addPageFactory(const QString &text, RibbonTabPage::Factory factory, MenuItemLocation section)
{
    if (!factory)
        return -1;
    auto item = new RibbonBackStageMenuItem;
    item->setText(text);
    return append({item, nullptr, std::move(factory)}, section);
}

int RibbonBackStageView::append(Entry entry, MenuItemLocation section)
{
    const int index = entries.size();
    if (entry.page) {
        entry.page->setParent(viewport);
        entry.page->hide();
    } else if (!entry.factory) {
        entry.button->setClickOnly(true);
    }
    entries.append(entry);
    sections[section]->addWidget(entry.button);
    rules[0]->setVisible(sections[Head]->count() && (sections[Body]->count() || sections[Tail]->count()));
    rules[1]->setVisible(sections[Tail]->count() && (sections[Head]->count() || sections[Body]->count()));
    connect(entry.button, &QAbstractButton::clicked, this, [this, index] { setPage(index); });
    if (current < 0 && !entry.button->clickOnly())
        setPage(index);
    else if (isVisible())
        preload();
    return index;
}

QWidget *RibbonBackStageView::page(int index) const
{
    return index < 0 || index >= entries.size() ? nullptr : entries[index].page;
}

RibbonBackStageMenuItem *RibbonBackStageView::item(int index) const
{
    return index < 0 || index >= entries.size() ? nullptr : entries[index].button;
}

void RibbonBackStageView::preload()
{
    for (int i = 0; i < entries.size(); ++i) {
        auto &entry = entries[i];
        if (!entry.factory || i == previous)
            continue;
        if (qAbs(i - current) > 1) {
            if (entry.page) {
                entry.page->hide();
                entry.page->deleteLater();
                entry.page = nullptr;
            }
        } else if (!entry.page) {
            entry.page = entry.factory(viewport);
            if (entry.page)
                entry.page->setParent(viewport);
        }
    }
}

void RibbonBackStageView::setPage(int index)
{
    if (!item(index) || item(index)->clickOnly() || !item(index)->isEnabled() || index == current)
        return;
    slide.stop();
    previous = isVisible() ? current : -1;
    if (item(current))
        item(current)->setChecked(false);
    current = index;
    item(index)->setChecked(true);
    if (isVisible()) {
        preload();
        if (body->isAncestorOf(item(index)))
            body->ensureWidgetVisible(item(index), 0, 0);
        moveIndicator(true);
        if (previous >= 0)
            run(slide, 250, 0., 1., QEasingCurve::InOutQuad);
        arrange();
    }
    emit currentChanged(index);
}

void RibbonBackStageView::moveIndicator(bool animate)
{
    auto button = item(current);
    if (!button)
        return;
    const int y = button->mapTo(navigation, QPoint(0, 2)).y();
    const bool clipped = body->isAncestorOf(button)
            && (y < body->y() || y + button->height() - 4 > body->geometry().bottom() + 1);
    indicator->setVisible(!clipped);
    indicator->resize(2, button->height() - 4);
    selection.stop();
    if (animate)
        run(selection, 300, indicator->y(), y, QEasingCurve::OutQuart);
    else
        indicator->move(3, y);
}

void RibbonBackStageView::arrange()
{
    const qreal t = transition.state() == QAbstractAnimation::Running ? transition.currentValue().toReal() : 1.;
    const int split = qRound(t * 150.);
    navigation->setGeometry(split - 150, 0, 150, height());
    if (backdrop)
        backdrop->setGeometry(rect());
    viewport->setGeometry(split, 0, qMax(0, width() - split), height());
    actions->adjustSize();
    actions->move(width() - actions->width() - 5, 5);
    const int distance = height() * (current > previous ? 1 : -1);
    const int offset = previous < 0 ? 0 : qRound(distance * (1 - slide.currentValue().toReal()));
    for (int i = 0; i < entries.size(); ++i) {
        if (auto child = page(i)) {
            bool visible = i == current || i == previous;
            if (visible)
                child->setGeometry(viewport->rect().translated(0, i == current ? offset : offset - distance));
            child->setVisible(visible);
        }
    }
    update();
}

void RibbonBackStageView::setBlurEnabled(bool visible)
{
    if (visible == blurEnabled())
        return;
    if (visible) {
        backdrop = new RibbonBlur(this);
        backdrop->setTarget(parentWidget());
        backdrop->setMaskOpacity(0);
        backdrop->setUseSolidBg(false);
        backdrop->setGeometry(rect());
        backdrop->lower();
        backdrop->show();
    } else {
        delete backdrop;
        backdrop = nullptr;
    }
    update();
}

void RibbonBackStageView::open()
{
    if (parentWidget())
        setGeometry(parentWidget()->rect());
    transition.stop();
    show();
    raise();
    setFocus();
    run(transition, 300, 0., 1.);
}

void RibbonBackStageView::dismiss()
{
    if (isVisible())
        run(transition, 300, transition.state() == QAbstractAnimation::Running
            ? transition.currentValue().toReal() : 1., 0.);
}

void RibbonBackStageView::showEvent(QShowEvent *)
{
    preload();
    arrange();
    QTimer::singleShot(0, this, [this] { moveIndicator(false); });
}

void RibbonBackStageView::resizeEvent(QResizeEvent *)
{
    arrange();
    QTimer::singleShot(0, this, [this] { moveIndicator(false); });
}

void RibbonBackStageView::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    const auto c = widgetPalette(this);
    const bool dark = widgetDark(this);
    const bool modern = widgetModern(this);
    const QColor panel = modern ? (dark ? QColor("#0A0A0A") : QColor("#F0F0F0")) : c.panel;
    const QColor side = modern && !dark ? c.panel : c.backstageBrand;
    if (!backdrop) {
        p.fillRect(rect(), panel);
        p.fillRect(navigation->geometry(), side);
    }
}

void RibbonBackStageView::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape && showBackBtn())
        emit backBtnClicked();
    else
        QWidget::keyPressEvent(event);
}

bool RibbonBackStageView::eventFilter(QObject *object, QEvent *event)
{
    if (object == parentWidget() && event->type() == QEvent::Resize && isVisible())
        setGeometry(parentWidget()->rect());
    return QWidget::eventFilter(object, event);
}

} // namespace RibbonUIWidget
