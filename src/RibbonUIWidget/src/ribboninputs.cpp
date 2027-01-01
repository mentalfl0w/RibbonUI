#include "ribboninputs.h"
#include "ribbonwidgettheme.h"
#include <QAbstractItemView>
#include <QAction>
#include <QApplication>
#include <QClipboard>
#include <QContextMenuEvent>
#include <QLineEdit>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QProxyStyle>
#include <QStyleOption>
#include <QStyledItemDelegate>
#include <QTextEdit>
#include "ribbonoverlays.h"
#include <QWidgetAction>

namespace RibbonUIWidget {
namespace {
void setup(QWidget *w, int px)
{
    QFont f = w->font();
    f.setPixelSize(px);
    w->setFont(f);
    w->setAttribute(Qt::WA_Hover);
}

void animate(QVariantAnimation &motion, QVariant value, int duration, QVariant origin = {})
{
    if (!origin.isValid())
        origin = motion.currentValue().isValid() ? motion.currentValue() : value;
    motion.stop();
    motion.setEasingCurve(QEasingCurve::OutSine);
    motion.setDuration(duration);
    motion.setStartValue(origin);
    motion.setEndValue(value);
    motion.start();
}

QRect visual(const QWidget *w, QRect area, QRect logical)
{
    return QStyle::visualRect(w->layoutDirection(), area, logical);
}

void glyph(QPainter &p, QRect r, RibbonUICore::Icon code, QColor color, int size, bool filled = false)
{
    widgetIcon(RibbonUICore::codepoint(code), size, color, filled).paint(&p, r);
}

void menuRow(QPainter &p, const QWidget *w, QRect area, const QString &label, const QIcon &icon,
             bool enabled, bool highlight, bool down, bool checkable, bool checked, bool submenu)
{
    const auto c = widgetPalette(w);
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    if (!enabled)
        p.setOpacity(.3);
    const bool active = enabled && (highlight || down);
    if (active) {
        p.setPen(Qt::NoPen);
        p.setBrush(down ? c.menuHighlight.darker(115) : c.menuHighlight);
        p.drawRoundedRect(area.adjusted(0, 1, 0, -1), 4, 4);
    }
    const QColor ink = active ? Qt::white : c.ink;
    p.setPen(ink);
    QRect row = area.adjusted(12, 0, -6, 0);
    const int side = p.fontMetrics().height();
    auto take = [&](bool trailing) {
        QRect box(trailing ? row.right() - side + 1 : row.left(), row.top(), side, row.height());
        if (trailing)
            row.setRight(box.left() - 6);
        else
            row.setLeft(box.right() + 6);
        return visual(w, area, box);
    };
    if (checkable)
        glyph(p, take(false), checked ? RibbonUICore::Icon::CheckmarkCircle : RibbonUICore::Icon::Circle, ink, side, active);
    if (!icon.isNull())
        icon.paint(&p, take(false));
    if (submenu)
        glyph(p, take(true), w->isRightToLeft() ? RibbonUICore::Icon::ChevronCircleLeft : RibbonUICore::Icon::ChevronCircleRight,
              ink, side, active);
    const QString shortcut = label.section('\t', 1);
    if (!shortcut.isEmpty()) {
        p.drawText(visual(w, area, row), Qt::AlignTrailing | Qt::AlignVCenter, shortcut);
        row.adjust(0, 0, -p.fontMetrics().horizontalAdvance(shortcut) - 12, 0);
    }
    p.drawText(visual(w, area, row), Qt::AlignLeading | Qt::AlignVCenter | Qt::TextShowMnemonic,
               p.fontMetrics().elidedText(label.section('\t', 0, 0), Qt::ElideRight, row.width()));
    p.restore();
}

QColor separatorColor(const QWidget *w)
{
    return widgetDark(w) ? QColor(74, 75, 76) : QColor(209, 210, 210);
}

// Keep QMenu's input handling, scrolling, shortcut dispatch and submenu handling.
class MenuStyle final : public QProxyStyle
{
public:
    int pixelMetric(PixelMetric metric, const QStyleOption *o, const QWidget *w) const override
    {
        switch (metric) {
        case PM_MenuPanelWidth: return 0;
        case PM_MenuHMargin:
        case PM_MenuVMargin: return 5;
        default: return QProxyStyle::pixelMetric(metric, o, w);
        }
    }

    QSize sizeFromContents(ContentsType type, const QStyleOption *o, const QSize &size,
                           const QWidget *w) const override
    {
        if (type == CT_MenuItem) {
            auto item = qstyleoption_cast<const QStyleOptionMenuItem *>(o);
            if (item && item->menuItemType == QStyleOptionMenuItem::Separator)
                return {1, 1};
            return {size.width() + 44, o->fontMetrics.height() + 14};
        }
        return QProxyStyle::sizeFromContents(type, o, size, w);
    }

    void drawPrimitive(PrimitiveElement pe, const QStyleOption *o, QPainter *p,
                       const QWidget *w) const override
    {
        if (pe == PE_PanelMenu) {
            const auto c = widgetPalette(w);
            p->save();
            p->setRenderHint(QPainter::Antialiasing);
            p->setPen(c.classicBorder);
            p->setBrush(c.menuPanel);
            p->drawRoundedRect(QRectF(o->rect).adjusted(.5, .5, -.5, -.5), 4, 4);
            p->restore();
        } else if (pe != PE_FrameMenu) {
            QProxyStyle::drawPrimitive(pe, o, p, w);
        }
    }

    void drawControl(ControlElement ce, const QStyleOption *o, QPainter *p,
                     const QWidget *w) const override
    {
        if (ce == CE_MenuEmptyArea)
            return;
        const auto *item = qstyleoption_cast<const QStyleOptionMenuItem *>(o);
        if (ce != CE_MenuItem || !item || !w)
            return QProxyStyle::drawControl(ce, o, p, w);
        if (item->menuItemType == QStyleOptionMenuItem::Separator) {
            p->fillRect(item->rect.adjusted(10, 0, -10, 0), separatorColor(w));
            return;
        }
        p->setFont(item->font);
        menuRow(*p, w, item->rect, item->text, item->icon, item->state & State_Enabled,
                item->state & State_Selected, item->state & State_Sunken,
                item->checkType != QStyleOptionMenuItem::NotCheckable, item->checked,
                item->menuItemType == QStyleOptionMenuItem::SubMenu);
    }
};
} // namespace

RibbonButton::RibbonButton(QWidget *parent) : QToolButton(parent)
{
    setup(this, 12);
    setFocusPolicy(Qt::TabFocus);
    setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    connect(&background, &QVariantAnimation::valueChanged, this, [this] { update(); });
    connect(this, &QAbstractButton::pressed, this, &RibbonButton::transition);
    connect(this, &QAbstractButton::released, this, &RibbonButton::transition);
    connect(this, &QAbstractButton::toggled, this, &RibbonButton::transition);
}

int RibbonButton::iconSource() const
{
    return !regular && defaultAction() ? defaultAction()->property("ribbonIconSource").toInt() : regular;
}

void RibbonButton::setIconSource(int glyph)
{
    regular = glyph;
    updateGeometry();
    update();
}

void RibbonButton::setIconSourceFilled(int glyph)
{
    filled = glyph;
    update();
}

void RibbonButton::setShowTooltip(bool show)
{
    tips = show;
    if (!show && tip)
        tip->hide();
}

void RibbonButton::setShowBg(bool show)
{
    raised = show;
    transition();
    update();
}

void RibbonButton::setShowHoveredBg(bool show)
{
    highlight = show;
    transition();
    update();
}

QIcon RibbonButton::displayIcon(int side, const QColor &ink) const
{
    if (!iconSource())
        return icon();
    if (isDown() || isChecked())
        return filled ? widgetIcon(filled, side, ink) : widgetIcon(iconSource(), side, ink, true);
    return widgetIcon(iconSource(), side, ink);
}

QSize RibbonButton::sizeHint() const
{
    const bool image = iconSource() || !icon().isNull();
    const int side = text().isEmpty() ? qMax(1, iconSize().width()) : fontMetrics().height();
    const int gap = image && !text().isEmpty() ? 5 : 0;
    return {fontMetrics().horizontalAdvance(text()) + (image ? side : 0) + gap + 13, side + 10};
}

void RibbonButton::transition()
{
    const auto c = widgetPalette(this);
    QColor target = Qt::transparent;
    if (highlight) {
        if (isEnabled() && isDown())
            target = raised ? c.pressed : c.flatPressed;
        else if (isEnabled() && underMouse())
            target = raised ? c.hover : c.flatHover;
        else if (isChecked())
            target = raised ? c.checked : c.flatChecked;
    }
    animate(background, target, isVisible() ? 60 : 0);
}

bool RibbonButton::event(QEvent *e)
{
    if (e->type() == QEvent::ToolTip) {
        const auto message = toolTip().isEmpty() ? text() : toolTip();
        if (tips && isEnabled() && !isDown() && !message.isEmpty()) {
            if (!tip) {
                tip = new RibbonToolTip(this);
                // Qt has already delayed this ToolTip event. Keep the timer disarmed.
                tip->attach(nullptr);
            }
            tip->setText(message);
            tip->showAt(mapToGlobal(QPoint(0, height() + 4)));
        }
        return true;
    }
    if (tip && (e->type() == QEvent::Leave || e->type() == QEvent::MouseButtonPress ||
                e->type() == QEvent::EnabledChange || e->type() == QEvent::Hide))
        tip->hide();
    switch (e->type()) {
    case QEvent::Enter:
    case QEvent::Leave:
    case QEvent::Show:
    case QEvent::PaletteChange:
    case QEvent::StyleChange:
    case QEvent::EnabledChange:
        transition();
        break;
    default: break;
    }
    return QToolButton::event(e);
}

void RibbonButton::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    const auto c = widgetPalette(this);
    if (!isEnabled())
        p.setOpacity(.3);
    const QRectF area = QRectF(rect()).adjusted(.5, .5, -.5, -.5);
    if (raised) {
        p.setPen(c.buttonStroke);
        p.setBrush(c.buttonFace);
        p.drawRoundedRect(area, 5, 5);
    }
    const int border = hasFocus() ? 2 : highlight && isChecked() && underMouse() && !isDown() ? 1 : 0;
    p.setPen(border ? QPen(c.accent, border) : QPen(Qt::NoPen));
    p.setBrush(background.currentValue().value<QColor>());
    p.drawRoundedRect(border ? area : QRectF(rect()), 5, 5);
    const int side = text().isEmpty() ? 16 : fontMetrics().height();
    const QIcon image = displayIcon(side, c.ink);
    const int reserve = image.isNull() ? 0 : side + (text().isEmpty() ? 0 : 5);
    const int offset = qMax(0, (width() - reserve - fontMetrics().horizontalAdvance(text())) / 2);
    QRect line = rect().adjusted(offset, 0, -offset, 0);
    if (!image.isNull())
        image.paint(&p, visual(this, rect(), QRect(offset, (height() - side) / 2, side, side)));
    p.setPen(c.ink);
    p.drawText(visual(this, rect(), line.adjusted(reserve, -1, 0, -1)),
               Qt::AlignCenter | Qt::TextShowMnemonic, text());
}

RibbonMenuItem::RibbonMenuItem(QWidget *parent) : RibbonButton(parent)
{
    setup(this, 13);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    connect(this, &QToolButton::clicked, this, &RibbonMenuItem::triggered);
}

QSize RibbonMenuItem::sizeHint() const { return {230, fontMetrics().height() + 14}; }

void RibbonMenuItem::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    auto parentMenu = qobject_cast<QMenu *>(parentWidget());
    bool active = hasFocus() || underMouse();
    if (parentMenu && parentMenu->activeAction())
        active = parentMenu->actionGeometry(parentMenu->activeAction()).contains(geometry().center());
    const auto ink = active ? QColor(Qt::white) : widgetPalette(this).ink;
    menuRow(p, this, rect(), text(), displayIcon(fontMetrics().height(), ink), isEnabled(),
            active, isDown(), isCheckable(), isChecked(), menu());
}

RibbonMenuSeparator::RibbonMenuSeparator(QWidget *parent) : QWidget(parent)
{
    setFixedHeight(1);
}

void RibbonMenuSeparator::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.fillRect(rect().adjusted(10, 0, -10, 0), separatorColor(this));
}

RibbonMenu::RibbonMenu(QWidget *parent) : QMenu(parent)
{
    setup(this, 13);
    auto menuStyle = new MenuStyle;
    menuStyle->setParent(this);
    setStyle(menuStyle);
    setMinimumWidth(250);
    setSeparatorsCollapsible(true);
    setAttribute(Qt::WA_TranslucentBackground);
    connect(&fade, &QVariantAnimation::valueChanged, this, [this](const QVariant &v) {
        setWindowOpacity(v.toReal());
    });
}

void RibbonMenu::showEvent(QShowEvent *event)
{
    QMenu::showEvent(event);
    animate(fade, 1.0, 70, 0.0);
}

QAction *RibbonMenu::addItem(RibbonMenuItem *item)
{
    auto action = new QWidgetAction(this);
    action->setDefaultWidget(item);
    action->setText(item->text());
    action->setEnabled(item->isEnabled());
    addAction(action);
    connect(item, &RibbonMenuItem::triggered, this, &QMenu::hide);
    connect(action, &QAction::triggered, item, &QAbstractButton::click);
    return action;
}

QAction *RibbonMenu::addItem(RibbonMenuSeparator *separator)
{
    auto action = new QWidgetAction(this);
    action->setDefaultWidget(separator);
    action->setSeparator(true);
    addAction(action);
    return action;
}

RibbonPushButton::RibbonPushButton(QWidget *parent) : RibbonButton(parent), choices(new RibbonMenu(this))
{
    setMouseTracking(true);
    choices->setMinimumWidth(100);
    connect(choices, &QMenu::aboutToHide, this, [this] { update(); });
}

QSize RibbonPushButton::sizeHint() const
{
    const int w = fontMetrics().horizontalAdvance(text());
    return {(w > 40 ? w + (choices->isEmpty() ? 5 : -5) : 40) + 12, 50};
}

QRect RibbonPushButton::commandRect() const
{
    return {0, 0, width(), height() - (text().isEmpty() ? 0 : fontMetrics().height())};
}

QRect RibbonPushButton::arrowRect() const
{
    if (choices->isEmpty())
        return {};
    return visual(this, rect(), QRect(width() - 12, 0, 12, commandRect().height()));
}

bool RibbonPushButton::hitButton(const QPoint &pos) const
{
    return commandRect().contains(pos) && !arrowRect().contains(pos);
}

void RibbonPushButton::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    const auto c = widgetPalette(this);
    if (!isEnabled())
        p.setOpacity(.3);
    const auto full = commandRect();
    const auto arrow = arrowRect();
    const bool menuDown = choices->isVisible() || arrowDown;
    const bool hovering = isEnabled() && underMouse() && full.contains(mapFromGlobal(QCursor::pos()));
    const bool onArrow = hovering && arrow.contains(mapFromGlobal(QCursor::pos()));
    const auto main = visual(this, rect(), full.adjusted(0, 0, -arrow.width(), 0));
    if (menuDown || isDown() || hovering) {
        QPainterPath path;
        path.addRoundedRect(full, 3, 3);
        p.save();
        p.setClipPath(path);
        p.fillRect(main, menuDown || onArrow ? c.buddyHover : isDown() ? c.splitPressed : c.splitHover);
        p.fillRect(arrow, menuDown ? c.splitPressed : onArrow ? c.splitHover : c.buddyHover);
        p.restore();
    }
    const auto side = qMin(main.height(), int(height() * .7));
    displayIcon(side, c.ink).paint(&p, main.translated(isRightToLeft() ? -1 : 1, 0));
    if (!arrow.isEmpty())
        glyph(p, arrow, RibbonUICore::Icon::ChevronDown, c.ink, 15, menuDown);
    if (hasFocus() && !choices->isVisible()) {
        p.setPen(QPen(c.accent, 2));
        p.drawRoundedRect(full.adjusted(1, 1, -1, -1), 3, 3);
    }
    p.setPen(c.ink);
    p.drawText(rect().adjusted(0, full.height() - 1, 0, -1), Qt::AlignCenter, text());
}

void RibbonPushButton::openMenu()
{
    if (!isEnabled() || choices->isEmpty())
        return;
    choices->setMinimumWidth(qMax(100, width()));
    choices->popup(mapToGlobal(QPoint(0, height())));
    for (auto action : choices->actions()) {
        if (action->isVisible() && action->isEnabled() && !action->isSeparator()) {
            choices->setActiveAction(action);
            break;
        }
    }
    update();
}

void RibbonPushButton::mousePressEvent(QMouseEvent *e)
{
    if (e->button() == Qt::LeftButton && arrowRect().contains(e->pos())) {
        arrowDown = true;
        update();
        return;
    }
    RibbonButton::mousePressEvent(e);
}

void RibbonPushButton::mouseMoveEvent(QMouseEvent *e)
{
    update();
    if (!arrowDown)
        RibbonButton::mouseMoveEvent(e);
}

void RibbonPushButton::mouseReleaseEvent(QMouseEvent *e)
{
    if (arrowDown && e->button() == Qt::LeftButton) {
        arrowDown = false;
        if (arrowRect().contains(e->pos()))
            openMenu();
        update();
        return;
    }
    RibbonButton::mouseReleaseEvent(e);
}

void RibbonPushButton::keyPressEvent(QKeyEvent *e)
{
    const bool plain = e->modifiers() == Qt::NoModifier || e->modifiers() == Qt::KeypadModifier;
    if (!choices->isEmpty() && ((e->key() == Qt::Key_Down && (plain || e->modifiers() == Qt::AltModifier))
                                 || (plain && e->key() == Qt::Key_F4))) {
        if (!e->isAutoRepeat())
            openMenu();
        return;
    }
    if (plain && (e->key() == Qt::Key_Return || e->key() == Qt::Key_Enter || e->key() == Qt::Key_Space)) {
        if (!e->isAutoRepeat()) {
            pressedKey = e->key();
            setDown(true);
        }
        return;
    }
    RibbonButton::keyPressEvent(e);
}

void RibbonPushButton::keyReleaseEvent(QKeyEvent *e)
{
    if (e->key() == pressedKey) {
        if (!e->isAutoRepeat()) {
            pressedKey = 0;
            setDown(false);
            click();
        }
        return;
    }
    RibbonButton::keyReleaseEvent(e);
}

void RibbonPushButton::focusOutEvent(QFocusEvent *e)
{
    if (pressedKey)
        setDown(false);
    pressedKey = 0;
    RibbonButton::focusOutEvent(e);
}

RibbonTextBoxMenu::RibbonTextBoxMenu(QWidget *parent) : RibbonMenu(parent)
{
    setMinimumWidth(100);
    setObjectName(QStringLiteral("ribbonTextMenu"));
    cutAction = addAction(tr("Cut"));
    copyAction = addAction(tr("Copy"));
    pasteAction = addAction(tr("Paste"));
    selectAction = addAction(tr("Select All"));
    const auto bind = [this](QAction *a, const char *method) {
        connect(a, &QAction::triggered, this, [this, method] {
            if (editor)
                QMetaObject::invokeMethod(editor, method);
        });
    };
    bind(cutAction, "cut");
    bind(copyAction, "copy");
    bind(pasteAction, "paste");
    bind(selectAction, "selectAll");
    connect(this, &QMenu::aboutToShow, this, &RibbonTextBoxMenu::refresh);
    setInputItem(parent);
}

void RibbonTextBoxMenu::setInputItem(QWidget *input)
{
    disconnect(textConnection);
    editor = input;
    if (auto edit = qobject_cast<QLineEdit *>(input))
        textConnection = connect(edit, &QLineEdit::textChanged, this, &QWidget::hide);
    else if (auto edit = qobject_cast<QPlainTextEdit *>(input))
        textConnection = connect(edit, &QPlainTextEdit::textChanged, this, &QWidget::hide);
    else if (auto edit = qobject_cast<QTextEdit *>(input))
        textConnection = connect(edit, &QTextEdit::textChanged, this, &QWidget::hide);
    else
        editor.clear();
}

void RibbonTextBoxMenu::refresh()
{
    bool readOnly = true, selected = false, hasText = false, canPaste = false;
    if (auto edit = qobject_cast<QLineEdit *>(editor.data())) {
        readOnly = edit->isReadOnly();
        selected = edit->hasSelectedText() && edit->echoMode() == QLineEdit::Normal;
        hasText = !edit->text().isEmpty();
        canPaste = !QApplication::clipboard()->text().isEmpty();
    }
    const auto documentState = [&](auto *edit) {
        readOnly = edit->isReadOnly();
        selected = edit->textCursor().hasSelection();
        hasText = !edit->document()->isEmpty();
        canPaste = edit->canPaste();
    };
    if (auto edit = qobject_cast<QPlainTextEdit *>(editor.data()))
        documentState(edit);
    else if (auto edit = qobject_cast<QTextEdit *>(editor.data()))
        documentState(edit);
    cutAction->setVisible(selected && !readOnly);
    copyAction->setVisible(selected);
    pasteAction->setVisible(canPaste && !readOnly);
    selectAction->setVisible(hasText);
}

namespace {
class ComboItem final : public QStyledItemDelegate
{
public:
    explicit ComboItem(QComboBox *combo) : QStyledItemDelegate(combo), box(combo) {}
    QSize sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const override
    {
        return {QStyledItemDelegate::sizeHint(option, index).width() + 12, box->fontMetrics().height() + 14};
    }
    void paint(QPainter *p, const QStyleOptionViewItem &option, const QModelIndex &index) const override
    {
        p->save();
        const bool active = option.state & QStyle::State_Selected;
        const auto c = widgetPalette(box);
        const auto row = option.rect;
        if (active) {
            p->setRenderHint(QPainter::Antialiasing);
            p->setPen(Qt::NoPen);
            p->setBrush(c.menuHighlight);
            p->drawRoundedRect(row, 4, 4);
        }
        QFont font = box->font();
        if (box->currentIndex() == index.row())
            font.setWeight(QFont::DemiBold);
        p->setFont(font);
        p->setPen(active ? QColor(Qt::white) : c.ink);
        p->drawText(row.adjusted(6, 0, -6, 0), Qt::AlignLeading | Qt::AlignVCenter,
                    p->fontMetrics().elidedText(index.data().toString(), Qt::ElideRight, row.width() - 12));
        p->restore();
    }
private:
    QComboBox *box;
};

QPalette inputPalette(QWidget *w)
{
    auto pal = w->palette();
    const auto c = widgetPalette(w);
    pal.setColor(QPalette::Base, c.field);
    pal.setColor(QPalette::Text, c.ink);
    pal.setColor(QPalette::Highlight, c.selection);
    pal.setColor(QPalette::HighlightedText, c.ink);
    pal.setColor(QPalette::PlaceholderText, c.muted);
    return pal;
}
}

RibbonComboBox::RibbonComboBox(QWidget *parent) : QComboBox(parent)
{
    setup(this, 13);
    setItemDelegate(new ComboItem(this));
    connect(&rotation, &QVariantAnimation::valueChanged, this, [this] { update(); });
    syncPalette();
}

void RibbonComboBox::syncPalette()
{
    const auto pal = inputPalette(this);
    if (pal != palette())
        setPalette(pal);
    if (auto edit = lineEdit()) {
        edit->setFrame(false);
        edit->setPlaceholderText(placeholderText().isEmpty() ? tr("Please Choose:") : placeholderText());
        edit->setClearButtonEnabled(hasFocus() && !opened);
        edit->setTextMargins(8 + (glyph ? 21 : 0), 0, 6, 0);
    }
}

void RibbonComboBox::setIconSource(int code)
{
    glyph = code;
    syncPalette();
    update();
}

QSize RibbonComboBox::sizeHint() const
{
    return {qMax(150, QComboBox::sizeHint().width()), qMax(25, fontMetrics().height() + 12)};
}

void RibbonComboBox::rotateArrow(bool open)
{
    if (opened == open)
        return;
    opened = open;
    syncPalette();
    animate(rotation, open ? 180.0 : 0.0, 100,
            rotation.currentValue().isValid() ? rotation.currentValue() : QVariant(0.0));
    update();
}

void RibbonComboBox::showPopup()
{
    if (!count())
        return;
    const auto c = widgetPalette(this);
    auto popup = view()->window();
    if (popup != window()) {
        const QColor panel = widgetModern(this) ? c.blurTint : c.classicBlurTint;
        popup->setStyleSheet(QStringLiteral("QFrame {background:%1; border:1px solid %2;"
                                           "border-radius:5px;} QAbstractItemView {border:0; padding:6px 4px;}")
                             .arg(panel.name(), c.classicBorder.name()));
        view()->setMouseTracking(true);
    }
    QComboBox::showPopup();
    rotateArrow(view()->isVisible());
}

void RibbonComboBox::hidePopup()
{
    rotateArrow(false);
    QComboBox::hidePopup();
}

bool RibbonComboBox::event(QEvent *event)
{
    const bool result = QComboBox::event(event);
    if (event->type() == QEvent::Show || event->type() == QEvent::StyleChange ||
        event->type() == QEvent::PaletteChange || event->type() == QEvent::ChildPolished ||
        event->type() == QEvent::FocusIn || event->type() == QEvent::FocusOut)
        syncPalette();
    return result;
}

void RibbonComboBox::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    if (!isEnabled())
        p.setOpacity(.3);
    const bool dark = widgetDark(this);
    const auto c = widgetPalette(this);
    const QRect arrow = visual(this, rect(), QRect(width() - 25, 0, 25, height()));
    QPainterPath field;
    field.addRoundedRect(QRectF(rect()).adjusted(.5, .5, -.5, -.5), 4, 4);
    p.fillPath(field, c.field);
    if (opened || underMouse()) {
        p.save();
        p.setClipPath(field);
        p.fillRect(arrow, opened ? (dark ? QColor(133, 133, 133) : QColor(201, 202, 202))
                                 : (dark ? QColor(90, 91, 90) : QColor(228, 228, 228)));
        p.restore();
    }
    p.setPen(hasFocus() || opened ? c.fieldFocus : underMouse() ? c.mark : c.fieldStroke);
    p.drawPath(field);
    p.save();
    p.translate(arrow.center());
    p.rotate(rotation.currentValue().toReal());
    RibbonUIWidget::glyph(p, {-7, -7, 15, 15}, RibbonUICore::Icon::ChevronDown, c.ink, 15);
    p.restore();
    if (glyph)
        widgetIcon(glyph, 16, c.ink).paint(&p, visual(this, rect(), QRect(8, 0, 16, height())));
    if (!isEditable()) {
        const auto area = visual(this, rect(), rect().adjusted(glyph ? 30 : 12, 0, -25, 0));
        const auto placeholder = placeholderText().isEmpty() ? tr("Please Choose:") : placeholderText();
        const auto label = currentText().isEmpty() ? placeholder : currentText();
        p.setPen(currentText().isEmpty() ? c.muted : c.ink);
        p.drawText(area.translated(0, -1), Qt::AlignLeading | Qt::AlignVCenter,
                   fontMetrics().elidedText(label, Qt::ElideRight, area.width()));
    }
}

RibbonTextEdit::RibbonTextEdit(QWidget *parent) : QPlainTextEdit(parent),
    clearButton(new RibbonButton(this)), leading(new QLabel(this))
{
    setup(this, 12);
    setPlaceholderText(tr("Please input:"));
    setWordWrapMode(QTextOption::WrapAnywhere);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBar(new RibbonScrollBar(this));
    setMaximumHeight(80);
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Maximum);
    document()->setDocumentMargin(0);
    clearButton->setShowBg(false);
    clearButton->setIconSource(RibbonUICore::codepoint(RibbonUICore::Icon::Dismiss));
    clearButton->setToolTip(tr("Clear"));
    clearButton->setObjectName(QStringLiteral("clearButton"));
    clearButton->setFocusPolicy(Qt::NoFocus);
    leading->setAttribute(Qt::WA_TransparentForMouseEvents);
    connect(clearButton, &QToolButton::clicked, this, &QPlainTextEdit::clear);
    connect(this, &QPlainTextEdit::textChanged, this, [this] {
        layoutButtons();
        updateGeometry();
    });
    syncFrame();
    layoutButtons();
}

QSize RibbonTextEdit::sizeHint() const
{
    const int lines = qMax(1, document()->lineCount());
    return {150, qMin(maximumHeight(), qMax(26, lines * fontMetrics().lineSpacing() + 10))};
}

void RibbonTextEdit::setShowClearBtn(bool show)
{
    clearable = show;
    layoutButtons();
}

void RibbonTextEdit::setIconSource(int code)
{
    glyph = code;
    layoutButtons();
}

void RibbonTextEdit::layoutButtons()
{
    const bool show = clearable && hasFocus() && !isReadOnly() && !document()->isEmpty();
    const int side = 16;
    const int scroll = verticalScrollBar()->isVisible() ? verticalScrollBar()->width() : 0;
    const QMargins margins(glyph ? 25 : 4, 4, show ? 25 : 4, 4);
    if (margins != viewportMargins())
        setViewportMargins(margins);
    clearButton->setGeometry(width() - scroll - side - 5, (height() - side) / 2, side, side);
    clearButton->setVisible(show);
    leading->setVisible(glyph);
    if (glyph) {
        leading->setPixmap(widgetIcon(glyph, side, widgetPalette(this).ink).pixmap(side, side));
        leading->setGeometry(5, (height() - side) / 2, side, side);
    }
}

void RibbonTextEdit::syncFrame()
{
    const auto c = widgetPalette(this);
    const auto stroke = hasFocus() ? c.fieldFocus : underMouse() ? c.mark : c.fieldStroke;
    const auto css = QStringLiteral("QPlainTextEdit {border:1px solid %1; border-radius:4px;"
                                    "background:%2; color:%3; selection-background-color:%4;"
                                    "selection-color:%3;}").arg(stroke.name(), c.field.name(),
                                                                c.ink.name(), c.selection.name());
    if (styleSheet() != css)
        setStyleSheet(css);
}

bool RibbonTextEdit::event(QEvent *event)
{
    const bool result = QPlainTextEdit::event(event);
    switch (event->type()) {
    case QEvent::Enter:
    case QEvent::Leave:
    case QEvent::FocusIn:
    case QEvent::FocusOut:
    case QEvent::ReadOnlyChange:
    case QEvent::StyleChange:
    case QEvent::PaletteChange:
    case QEvent::Show:
        syncFrame();
        layoutButtons();
        break;
    default: break;
    }
    return result;
}

void RibbonTextEdit::resizeEvent(QResizeEvent *e)
{
    QPlainTextEdit::resizeEvent(e);
    layoutButtons();
}

void RibbonTextEdit::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) {
        emit commit();
        return;
    }
    QPlainTextEdit::keyPressEvent(event);
}

void RibbonTextEdit::contextMenuEvent(QContextMenuEvent *event)
{
    if (!textMenu)
        textMenu = new RibbonTextBoxMenu(this);
    textMenu->popup(event->globalPos());
    event->accept();
}

RibbonSlider::RibbonSlider(QWidget *parent) : QSlider(Qt::Horizontal, parent),
    decrease(new RibbonButton(this)), increase(new RibbonButton(this))
{
    setRange(0, 100);
    hideTip.setSingleShot(true);
    connect(&hideTip, &QTimer::timeout, this, [this] { if (tip) tip->hide(); });
    setAttribute(Qt::WA_Hover);
    for (auto button : {decrease, increase}) {
        const bool add = button == increase;
        button->setObjectName(add ? QStringLiteral("increase") : QStringLiteral("decrease"));
        button->setAccessibleName(add ? tr("Increase") : tr("Decrease"));
        button->setIconSource(RibbonUICore::codepoint(add ? RibbonUICore::Icon::Add : RibbonUICore::Icon::Subtract));
        button->setShowBg(false);
        button->setShowHoveredBg(false);
        button->setShowTooltip(false);
        button->setFocusPolicy(Qt::NoFocus);
        connect(button, &QToolButton::clicked, this, [this, add] {
            triggerAction(add ? SliderSingleStepAdd : SliderSingleStepSub);
            showValue();
        });
    }
    connect(this, &QSlider::rangeChanged, this, &RibbonSlider::layoutButtons);
    connect(this, &QSlider::valueChanged, this, &RibbonSlider::layoutButtons);
    connect(&scale, &QVariantAnimation::valueChanged, this, [this] { update(); });
    layoutButtons();
}

QSize RibbonSlider::sizeHint() const
{
    QSize size(length + (buttons ? 58 : 0), qMax(26, thickness));
    return orientation() == Qt::Horizontal ? size : size.transposed();
}

void RibbonSlider::setShowButton(bool show)
{
    buttons = show;
    layoutButtons();
    updateGeometry();
    update();
}

void RibbonSlider::setSlideWidth(int width)
{
    length = qMax(12, width);
    updateGeometry();
}

void RibbonSlider::setSlideHeight(int size)
{
    thickness = qMax(1, size);
    updateGeometry();
    update();
}

void RibbonSlider::layoutButtons()
{
    const bool h = orientation() == Qt::Horizontal;
    for (auto button : {decrease, increase}) {
        const bool add = button == increase;
        button->setVisible(buttons);
        button->setEnabled(add ? value() < maximum() : value() > minimum());
        QRect box = h ? QRect(add ? width() - 34 : 5, 0, 29, height())
                      : QRect(0, add ? 5 : height() - 34, width(), 29);
        button->setGeometry(visual(this, rect(), box));
    }
}

QRect RibbonSlider::track() const
{
    const int padding = buttons ? 30 : 6;
    if (orientation() == Qt::Horizontal)
        return {padding, (height() - thickness) / 2 - 1, qMax(1, width() - 2 * padding), thickness};
    return {(width() - thickness) / 2 - 1, padding, thickness, qMax(1, height() - 2 * padding)};
}

QPoint RibbonSlider::handle() const
{
    const bool h = orientation() == Qt::Horizontal;
    const auto bar = track();
    const int span = qMax(0, (h ? bar.width() : bar.height()) - 12);
    const bool reverse = invertedAppearance() != (h ? isRightToLeft() : true);
    const int d = QStyle::sliderPositionFromValue(minimum(), maximum(), sliderPosition(), span, reverse);
    return h ? QPoint(bar.left() + d + 6, bar.y() + thickness / 2)
             : QPoint(bar.x() + thickness / 2, bar.top() + d + 6);
}

void RibbonSlider::seek(const QPoint &pos)
{
    const bool h = orientation() == Qt::Horizontal;
    const auto bar = track();
    const int span = qMax(1, (h ? bar.width() : bar.height()) - 12);
    const int d = (h ? pos.x() - bar.left() : pos.y() - bar.top()) - 6;
    const bool reverse = invertedAppearance() != (h ? isRightToLeft() : true);
    setSliderPosition(QStyle::sliderValueFromPosition(minimum(), maximum(), d, span, reverse));
    showValue();
}

void RibbonSlider::setShowTooltip(bool show)
{
    tips = show;
    if (!show && tip)
        tip->hide();
}

void RibbonSlider::showValue()
{
    if (!tips)
        return;
    if (!tip) {
        tip = new RibbonToolTip(this);
        tip->attach(nullptr);
    }
    tip->setText(QString::number(sliderPosition()));
    tip->showAt(mapToGlobal(handle() - QPoint(0, tip->sizeHint().height() + 8)));
    if (isSliderDown())
        hideTip.stop();
    else
        hideTip.start(1000);
}

void RibbonSlider::sliderChange(SliderChange change)
{
    QSlider::sliderChange(change);
    if (change == SliderOrientationChange)
        layoutButtons();
}

bool RibbonSlider::event(QEvent *e)
{
    const bool result = QSlider::event(e);
    if (tip && (e->type() == QEvent::Hide || e->type() == QEvent::EnabledChange))
        tip->hide();
    if (e->type() == QEvent::Resize || e->type() == QEvent::Show ||
        e->type() == QEvent::LayoutDirectionChange || e->type() == QEvent::StyleChange)
        layoutButtons();
    if (e->type() == QEvent::Enter || e->type() == QEvent::Leave ||
        e->type() == QEvent::MouseButtonPress || e->type() == QEvent::MouseButtonRelease) {
        const auto start = scale.currentValue().isValid() ? scale.currentValue() : QVariant(1.0);
        animate(scale, isSliderDown() ? 1.1 : underMouse() ? 1.2 : 1.0, 150, start);
    }
    return result;
}

void RibbonSlider::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton)
        return event->ignore();
    setSliderDown(true);
    seek(event->pos());
}

void RibbonSlider::mouseMoveEvent(QMouseEvent *event)
{
    if (isSliderDown())
        seek(event->pos());
}

void RibbonSlider::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && isSliderDown()) {
        seek(event->pos());
        setSliderDown(false);
        if (tip)
            tip->hide();
    }
}

void RibbonSlider::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(Qt::NoPen);
    const auto c = widgetPalette(this);
    const auto bar = track();
    const qreal radius = thickness / 2.;
    p.setBrush(isEnabled() ? c.sliderTrack : c.stroke);
    p.drawRoundedRect(bar, radius, radius);
    if (fill && maximum() > minimum()) {
        const bool h = orientation() == Qt::Horizontal;
        const bool reverse = invertedAppearance() != (h ? isRightToLeft() : true);
        const int span = h ? bar.width() : bar.height();
        const int extent = QStyle::sliderPositionFromValue(minimum(), maximum(), sliderPosition(), span);
        QRect portion = bar;
        if (h)
            portion.setWidth(extent);
        else
            portion.setHeight(extent);
        if (reverse)
            portion.moveBottomRight(bar.bottomRight());
        p.setBrush(isEnabled() ? c.sliderFill : c.disabled);
        p.drawRoundedRect(portion, radius, radius);
    }
    p.translate(handle());
    if (scale.currentValue().isValid() && isEnabled())
        p.scale(scale.currentValue().toReal(), scale.currentValue().toReal());
    if (isEnabled()) {
        const bool dark = widgetDark(this);
        const auto shadow = [&](int r, int alpha) {
            p.setBrush(QColor(0, 0, 0, alpha));
            p.drawEllipse(QPoint(0, 1), r, r);
        };
        shadow(12, dark ? 10 : 5);
        shadow(9, dark ? 18 : 10);
        shadow(7, dark ? 31 : 18);
    }
    p.setBrush(isEnabled() ? c.sliderThumb : c.stroke);
    p.drawEllipse(QPoint(0, 0), 6, 6);
    if (hasFocus()) {
        p.setPen(c.accent);
        p.setBrush(Qt::NoBrush);
        p.drawEllipse(QPoint(0, 0), 9, 9);
    }
}

namespace {
QSize scrollSize(Qt::Orientation axis, bool hover)
{
    const QSize size(hover ? 18 : 8, 100);
    return axis == Qt::Vertical ? size : size.transposed();
}

void drawScroll(QPainter &p, const QWidget *w, QRect handle, qreal opacity, qreal track, QColor color)
{
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(Qt::NoPen);
    p.setBrush(widgetPalette(w).scrollTrack);
    p.setOpacity(track);
    p.drawRoundedRect(w->rect(), 9, 9);
    p.setBrush(color);
    p.setOpacity(opacity);
    const qreal r = qMin(handle.width(), handle.height()) / 2.;
    p.drawRoundedRect(handle, r, r);
}
}

RibbonScrollBar::RibbonScrollBar(QWidget *parent) : QScrollBar(Qt::Vertical, parent)
{
    setAttribute(Qt::WA_Hover);
    setMouseTracking(true);
    idle.setSingleShot(true);
    idle.setInterval(450);
    connect(&idle, &QTimer::timeout, this, [this] {
        if (!persistent && !underMouse() && !isSliderDown())
            animate(fade, 0.0, 200, .75);
    });
    connect(this, &QScrollBar::valueChanged, this, &RibbonScrollBar::activate);
    for (auto animation : {&fade, &trackFade})
        connect(animation, &QVariantAnimation::valueChanged, this, [this] { update(); });
}

QSize RibbonScrollBar::sizeHint() const { return scrollSize(orientation(), underMouse() || isSliderDown()); }

void RibbonScrollBar::activate()
{
    animate(fade, .75, 0);
    idle.start();
    update();
}

void RibbonScrollBar::expand(bool on)
{
    animate(trackFade, on ? .75 : 0., 200,
            trackFade.currentValue().isValid() ? trackFade.currentValue() : QVariant(0.0));
    activate();
    updateGeometry();
}

void RibbonScrollBar::setAlwaysOn(bool show)
{
    persistent = show;
    activate();
}

bool RibbonScrollBar::event(QEvent *e)
{
    const bool result = QScrollBar::event(e);
    if (e->type() == QEvent::Enter || e->type() == QEvent::Leave)
        expand(underMouse() || isSliderDown());
    return result;
}

QRect RibbonScrollBar::groove() const
{
    const bool h = orientation() == Qt::Horizontal;
    const bool expanded = underMouse() || isSliderDown();
    const int edge = expanded ? 18 : 2;
    const int side = qMax(4, (h ? height() : width()) - (expanded ? 10 : 4));
    return h ? QRect(edge, (height() - side) / 2, qMax(1, width() - edge * 2), side)
             : QRect((width() - side) / 2, edge, side, qMax(1, height() - edge * 2));
}

QRect RibbonScrollBar::thumb() const
{
    const bool h = orientation() == Qt::Horizontal;
    const auto bar = groove();
    const int span = h ? bar.width() : bar.height();
    const qreal range = qreal(maximum()) - minimum() + pageStep();
    const int size = qMin(span, qMax(18, qRound(span * qreal(pageStep()) / qMax(1., range))));
    const bool reverse = invertedAppearance() != (h && isRightToLeft());
    const int offset = QStyle::sliderPositionFromValue(minimum(), maximum(), sliderPosition(), span - size, reverse);
    return h ? QRect(bar.x() + offset, bar.y(), size, bar.height())
             : QRect(bar.x(), bar.y() + offset, bar.width(), size);
}

int RibbonScrollBar::coordinate(QPoint p) const { return orientation() == Qt::Horizontal ? p.x() : p.y(); }

int RibbonScrollBar::arrow(const QPoint &point) const
{
    if (!rect().contains(point))
        return 0;
    const int pos = coordinate(point);
    const int edge = orientation() == Qt::Horizontal ? width() : height();
    return pos < 18 ? -1 : pos >= edge - 18 ? 1 : 0;
}

void RibbonScrollBar::mousePressEvent(QMouseEvent *e)
{
    if (e->button() != Qt::LeftButton)
        return e->ignore();
    pressedArrow = arrow(e->pos());
    if (!pressedArrow) {
        const auto box = thumb();
        dragOffset = box.contains(e->pos()) ? coordinate(e->pos()) - coordinate(box.topLeft())
                                            : (orientation() == Qt::Horizontal ? box.width() : box.height()) / 2;
        setSliderDown(true);
        mouseMoveEvent(e);
    }
    update();
}

void RibbonScrollBar::mouseMoveEvent(QMouseEvent *e)
{
    if (isSliderDown()) {
        const bool h = orientation() == Qt::Horizontal;
        const QRect box = thumb(), bar = groove();
        const int span = h ? bar.width() - box.width() : bar.height() - box.height();
        const int d = coordinate(e->pos()) - coordinate(bar.topLeft()) - dragOffset;
        const bool reverse = invertedAppearance() != (h && isRightToLeft());
        if (span > 0)
            setSliderPosition(QStyle::sliderValueFromPosition(minimum(), maximum(), d, span, reverse));
    }
    update();
}

void RibbonScrollBar::mouseReleaseEvent(QMouseEvent *e)
{
    if (e->button() != Qt::LeftButton)
        return e->ignore();
    if (pressedArrow && arrow(e->pos()) == pressedArrow) {
        const bool reverse = invertedAppearance() != (orientation() == Qt::Horizontal && isRightToLeft());
        triggerAction((pressedArrow < 0) != reverse ? SliderSingleStepSub : SliderSingleStepAdd);
    }
    pressedArrow = 0;
    setSliderDown(false);
    expand(underMouse());
}

void RibbonScrollBar::paintEvent(QPaintEvent *)
{
    if (maximum() <= minimum())
        return;
    QPainter p(this);
    const auto c = widgetPalette(this);
    const auto box = thumb();
    const auto mouse = mapFromGlobal(QCursor::pos());
    const auto color = isSliderDown() ? c.scrollPressed : underMouse() && box.contains(mouse)
                       ? c.scrollHover : c.scrollThumb;
    const qreal track = trackFade.currentValue().toReal();
    drawScroll(p, this, box, persistent ? .75 : fade.currentValue().toReal(), track, color);
    const bool h = orientation() == Qt::Horizontal;
    p.setOpacity(track);
    for (int direction : {-1, 1}) {
        const bool add = direction > 0;
        const QRect square = h ? QRect(add ? width() - 18 : 0, (height() - 18) / 2, 18, 18)
                               : QRect((width() - 18) / 2, add ? height() - 18 : 0, 18, 18);
        const auto icon = h ? (add ? RibbonUICore::Icon::CaretRight : RibbonUICore::Icon::CaretLeft) : (add ? RibbonUICore::Icon::CaretDown : RibbonUICore::Icon::CaretUp);
        glyph(p, square, icon, pressedArrow == direction ? c.scrollPressed :
              arrow(mouse) == direction ? c.scrollHover : c.scrollThumb, 15, true);
    }
}

RibbonScrollIndicator::RibbonScrollIndicator(QWidget *parent) : QWidget(parent)
{
    setAttribute(Qt::WA_Hover);
    for (auto animation : {&fade, &trackFade})
        connect(animation, &QVariantAnimation::valueChanged, this, [this] { update(); });
}

QSize RibbonScrollIndicator::sizeHint() const { return scrollSize(axis, underMouse()); }

void RibbonScrollIndicator::setOrientation(Qt::Orientation value)
{
    axis = value;
    updateGeometry();
    update();
}

void RibbonScrollIndicator::setPosition(qreal value)
{
    offset = qBound(qreal(0), value, 1 - fraction);
    update();
}

void RibbonScrollIndicator::setPageSize(qreal value)
{
    fraction = qBound(qreal(0), value, qreal(1));
    setPosition(offset);
}

void RibbonScrollIndicator::setActive(bool on)
{
    active = on;
    animate(fade, on ? .75 : 0., on ? 0 : 200);
    animate(trackFade, on && underMouse() ? .75 : 0., 200);
    update();
}

bool RibbonScrollIndicator::event(QEvent *e)
{
    if (e->type() == QEvent::Enter || e->type() == QEvent::Leave) {
        updateGeometry();
        animate(trackFade, active && underMouse() ? .75 : 0., 200,
                trackFade.currentValue().isValid() ? trackFade.currentValue() : QVariant(0.0));
    }
    return QWidget::event(e);
}

void RibbonScrollIndicator::paintEvent(QPaintEvent *)
{
    if (fraction >= 1.)
        return;
    QPainter p(this);
    const bool h = axis == Qt::Horizontal;
    const int padding = underMouse() ? 5 : 2;
    const int span = qMax(0, (h ? width() : height()) - 2 * padding);
    const int start = padding + qRound(span * offset);
    const int length = qRound(span * fraction);
    const int side = qMax(4, (h ? height() : width()) - 2 * padding);
    const QRect handle = h ? QRect(start, (height() - side) / 2, length, side)
                           : QRect((width() - side) / 2, start, side, length);
    drawScroll(p, this, handle, fade.currentValue().toReal(), trackFade.currentValue().toReal(),
               widgetPalette(this).scrollThumb);
}
} // namespace RibbonUIWidget
