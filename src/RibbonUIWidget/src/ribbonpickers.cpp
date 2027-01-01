#include "ribbonpickers.h"
#include "ribbonwidgettheme.h"
#include <QAbstractButton>
#include <QCalendarWidget>
#include <QScreen>
#include <QPushButton>
#include <QGridLayout>
#include <QGuiApplication>
#include <QHeaderView>
#include <QTableView>
#include <QLabel>
#include <QLineEdit>
#include <QPainter>
#include <QPainterPath>
#include <QProxyStyle>
#include <QSignalBlocker>
#include <QStyleOptionSpinBox>
#include <QTextCharFormat>

namespace RibbonUIWidget {
namespace {

class RibbonSpinStyle final : public QProxyStyle
{
public:
    RibbonSpinStyle() : QProxyStyle(QStringLiteral("Fusion")) {}

    QRect subControlRect(ComplexControl control, const QStyleOptionComplex *option,
                         SubControl part, const QWidget *widget) const override
    {
        if (control != CC_SpinBox)
            return QProxyStyle::subControlRect(control, option, part, widget);
        const QRect bounds = option->rect;
        const int half = bounds.height() / 2;
        QRect area;
        switch (part) {
        case SC_SpinBoxUp: area = {bounds.width() - 19, 1, 18, half - 1}; break;
        case SC_SpinBoxDown: area = {bounds.width() - 19, half, 18, bounds.height() - half - 1}; break;
        case SC_SpinBoxEditField: area = {1, 1, bounds.width() - 21, bounds.height() - 2}; break;
        default: return QProxyStyle::subControlRect(control, option, part, widget);
        }
        area.translate(bounds.topLeft());
        return visualRect(option->direction, bounds, area);
    }

    SubControl hitTestComplexControl(ComplexControl control, const QStyleOptionComplex *option,
                                     const QPoint &point, const QWidget *widget) const override
    {
        if (control == CC_SpinBox) {
            const auto *spin = qstyleoption_cast<const QStyleOptionSpinBox *>(option);
            if (spin && spin->buttonSymbols != QAbstractSpinBox::NoButtons) {
                for (const auto part : {SC_SpinBoxUp, SC_SpinBoxDown}) {
                    if (subControlRect(control, option, part, widget).contains(point))
                        return part;
                }
            }
            return SC_None;
        }
        return QProxyStyle::hitTestComplexControl(control, option, point, widget);
    }
};

class PickerAction : public QPushButton
{
public:
    explicit PickerAction(QWidget *parent) : QPushButton(parent)
    {
        setAttribute(Qt::WA_Hover);
        setAutoDefault(false);
    }
protected:
    void paintEvent(QPaintEvent *) override
    {
        const auto c = widgetPalette(this);
        const bool calendar = text().isEmpty();
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(hasFocus() ? QPen(c.fieldFocus) : calendar ? QPen(c.fieldStroke) : QPen(Qt::NoPen));
        p.setBrush(isDown() ? c.pressed : underMouse() ? c.hover : calendar ? c.field : QColor(Qt::transparent));
        p.drawRoundedRect(QRectF(rect()).adjusted(.5, .5, -.5, -.5), 4, 4);
        p.setPen(c.ink);
        if (calendar) {
            p.setBrush(Qt::NoBrush);
            p.drawRoundedRect(QRectF(8, 8.5, 14, 13), 2, 2);
            p.drawLine(QLineF(8, 12.5, 22, 12.5));
            p.drawLine(QLineF(11, 6, 11, 10));
            p.drawLine(QLineF(19, 6, 19, 10));
        } else {
            QFont f = font();
            f.setPixelSize(13);
            p.setFont(f);
            p.drawText(rect().adjusted(28, 0, 0, 0), Qt::AlignLeft | Qt::AlignVCenter, text());
            const auto icon = isChecked() ? RibbonUICore::Icon::ChevronUp : RibbonUICore::Icon::ChevronDown;
            widgetIcon(RibbonUICore::codepoint(icon), 12, c.muted)
                .paint(&p, QRect(width() - 12, (height() - 12) / 2, 12, 12));
        }
    }
};

class PickerRule : public QWidget
{
public:
    using QWidget::QWidget;
protected:
    void paintEvent(QPaintEvent *) override { QPainter(this).fillRect(rect(), widgetPalette(this).line); }
};

class PickerCalendar : public QCalendarWidget
{
public:
    using QCalendarWidget::QCalendarWidget;

protected:
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    void paintCell(QPainter *painter, const QRect &rect, const QDate &date) const override
#else
    void paintCell(QPainter *painter, const QRect &rect, QDate date) const override
#endif
    {
        const auto c = widgetPalette(this);
        const bool modern = widgetModern(this);
        const bool selected = date == selectedDate();
        const bool today = date == QDate::currentDate();
        const bool currentMonth = date.month() == monthShown() && date.year() == yearShown();
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing);
        painter->fillRect(rect, c.panel);
        if (selected || today) {
            painter->setPen(selected && modern ? Qt::NoPen : QPen(c.fieldFocus));
            painter->setBrush(selected ? (modern ? c.accent : c.selection) : QColor(Qt::transparent));
            const int radius = modern ? RibbonUICore::Metrics{}.fieldRadius : 2;
            painter->drawRoundedRect(QRectF(rect).adjusted(2, 2, -2, -2), radius, radius);
        }
        painter->setPen(selected && modern ? c.onAccent : (currentMonth || selected ? c.ink : c.muted));
        painter->drawText(rect, Qt::AlignCenter, locale().toString(date.day()));
        painter->restore();
    }
};

class PickerCalendarPopup : public QWidget
{
public:
    explicit PickerCalendarPopup(QWidget *parent)
        : QWidget(parent, Qt::Popup | Qt::FramelessWindowHint)
    {
        setAttribute(Qt::WA_TranslucentBackground);
        setObjectName(QStringLiteral("calendarPopup"));
    }

protected:
    int cornerRadius() const
    {
        const RibbonUICore::Metrics metrics;
        return widgetModern(this) ? metrics.panelRadius : metrics.menuRadius;
    }

    void resizeEvent(QResizeEvent *event) override
    {
        QWidget::resizeEvent(event);
        // X11 desktops without a compositor need a window shape for the corners.
        if (QGuiApplication::platformName() == QStringLiteral("xcb")) {
            QPainterPath outline;
            outline.addRoundedRect(QRectF(rect()), cornerRadius(), cornerRadius());
            setMask(QRegion(outline.toFillPolygon().toPolygon()));
        }
    }

    void paintEvent(QPaintEvent *) override
    {
        const auto c = widgetPalette(this);
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        if (QGuiApplication::platformName() == QStringLiteral("xcb"))
            painter.fillRect(rect(), c.canvas);
        painter.setPen(widgetModern(this) ? c.stroke : c.classicBorder);
        painter.setBrush(c.panel);
        const int radius = cornerRadius();
        painter.drawRoundedRect(QRectF(rect()).adjusted(.5, .5, -.5, -.5), radius, radius);
    }
};

class Chip : public QAbstractButton
{
public:
    Chip(const QColor &color, QWidget *parent) : QAbstractButton(parent), shade(color)
    {
        setAccessibleName(color.name(QColor::HexArgb));
        setFocusPolicy(Qt::StrongFocus);
    }
    QColor shade;
    bool preview = false;
    bool shadeBand = false;

    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        const auto c = widgetPalette(this);
        const bool modern = widgetModern(this);
        if (!isEnabled())
            p.setOpacity(0.4);
        if (!preview) {
            const int stroke = isChecked() ? 2 : (hasFocus() || underMouse()) ? 1 : 0;
            p.setPen(stroke ? QPen(c.accent, stroke) : QPen(Qt::NoPen));
            p.setBrush(isDown() ? c.pressed : underMouse() ? c.hover : QColor(Qt::transparent));
            const qreal d = stroke / 2.0;
            const int radius = modern ? 4 : 2;
            p.drawRoundedRect(QRectF(rect()).adjusted(d, d, -d, -d), radius, radius);
        }
        p.setPen(c.stroke);
        p.setBrush(shade);
        const qreal d = preview ? 0.5 : 2.5;
        const int radius = modern || preview ? 2 : 0;
        const qreal inset = modern && shadeBand && !isChecked() && !hasFocus() && !underMouse() ? .5 : d;
        const QRectF fill = QRectF(rect()).adjusted(d, inset, -d, -inset);
        if (modern && shadeBand)
            p.drawRect(fill);
        else
            p.drawRoundedRect(fill, radius, radius);
    }
};
}

RibbonSpinBox::RibbonSpinBox(QWidget *parent) : QSpinBox(parent)
{
    auto *spinStyle = new RibbonSpinStyle;
    spinStyle->setParent(this);
    setStyle(spinStyle);
    setMinimumHeight(25);
    setMaximumHeight(30);
    setAttribute(Qt::WA_Hover);
    setKeyboardTracking(false);
    QFont f = font();
    f.setPixelSize(13);
    setFont(f);
    lineEdit()->setFrame(false);
    lineEdit()->setStyleSheet(QStringLiteral("QLineEdit { background: transparent; border: 0; }"));
    lineEdit()->setTextMargins(9, 0, 0, 0);
}

void RibbonSpinBox::setIconSource(int value)
{
    glyph = value;
    lineEdit()->setTextMargins(glyph ? 25 : 9, 0, 0, 0);
    update();
}

void RibbonSpinBox::changeEvent(QEvent *event)
{
    QSpinBox::changeEvent(event);
    if (event->type() != QEvent::PaletteChange && event->type() != QEvent::StyleChange)
        return;

    const auto colors = widgetPalette(this);
    QPalette editorPalette = lineEdit()->palette();
    editorPalette.setColor(QPalette::Text, colors.ink);
    editorPalette.setColor(QPalette::Disabled, QPalette::Text, colors.disabled);
    editorPalette.setColor(QPalette::Highlight, colors.selection);
    editorPalette.setColor(QPalette::HighlightedText, colors.ink);
    lineEdit()->setPalette(editorPalette);
}

void RibbonSpinBox::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    const auto c = widgetPalette(this);
    QStyleOptionSpinBox opt;
    initStyleOption(&opt);
    p.setPen(hasFocus() ? c.fieldFocus : underMouse() ? c.mark : c.fieldStroke);
    p.setBrush(c.field);
    const int r = RibbonUICore::Metrics{}.fieldRadius;
    p.drawRoundedRect(QRectF(rect()).adjusted(.5, .5, -.5, -.5), r, r);
    if (glyph) {
        const QRect leading = QStyle::visualRect(layoutDirection(), rect(),
                                                 QRect(6, (height() - 16) / 2, 16, 16));
        widgetIcon(glyph, 16, c.ink).paint(&p, leading);
    }
    if (buttonSymbols() == NoButtons)
        return;
    for (const auto part : {QStyle::SC_SpinBoxUp, QStyle::SC_SpinBoxDown}) {
        const QRect box = style()->subControlRect(QStyle::CC_SpinBox, &opt, part, this);
        const bool up = part == QStyle::SC_SpinBoxUp;
        const bool available = isEnabled() && opt.stepEnabled.testFlag(up ? StepUpEnabled : StepDownEnabled);
        if (available && opt.activeSubControls.testFlag(part)) {
            p.setPen(Qt::NoPen);
            p.setBrush(opt.state.testFlag(QStyle::State_Sunken) ? c.flatPressed : c.flatHover);
            p.drawRoundedRect(box, RibbonUICore::Metrics{}.splitRadius, RibbonUICore::Metrics{}.splitRadius);
        }
        const QRect glyphBox(box.x() + (box.width() - 10) / 2,
                             box.y() + (box.height() - 10) / 2, 10, 10);
        widgetIcon(RibbonUICore::codepoint(up ? RibbonUICore::Icon::ChevronUp : RibbonUICore::Icon::ChevronDown), 10,
                   available ? c.ink : c.disabled).paint(&p, glyphBox);
    }
}

RibbonSwatchColorPicker::RibbonSwatchColorPicker(QWidget *parent) : QWidget(parent)
{
    auto grid = new QGridLayout(this);
    grid->setContentsMargins(0, 0, 0, 0);
    grid->setSpacing(0);
    grid->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    QList<QColor> defaults;
    for (QRgb rgb : {
            0xffffff, 0x000000, 0xe8e8e8, 0x0e2841, 0x156082, 0xe97132, 0x196b24, 0x0f9ed5, 0xa02b93, 0x4ea72e,
            0xf2f2f2, 0x808080, 0xdadada, 0xdce6f1, 0xc1e5f5, 0xfbe3d6, 0xc1f0c8, 0xcaedfb, 0xf2ceef, 0xd9f2d0,
            0xd9d9d9, 0x595959, 0xc0c0c0, 0xa6c9ec, 0x83cceb, 0xf7c7ac, 0x84e291, 0x94dcf8, 0xe59edd, 0xb4e5a2,
            0xbfbfbf, 0x404040, 0x9e9e9e, 0x4e95d9, 0x45b3e1, 0xf4a983, 0x47d45a, 0x5dcaf5, 0xd86dcc, 0x8ed973,
            0xa6a6a6, 0x262626, 0x747474, 0x215c98, 0x104862, 0xc04f15, 0x13511b, 0x0b769f, 0x78206e, 0x3a7d22,
            0x808080, 0x0d0d0d, 0x3a3a3a, 0x153d64, 0x0b3041, 0x80350e, 0x0d3612, 0x084f6a, 0x501649, 0x275317})
        defaults.append(QColor::fromRgb(rgb));
    setColors(defaults);
}

void RibbonSwatchColorPicker::setColors(const QList<QColor> &colors)
{
    if (shades == colors)
        return;
    shades = colors;
    auto grid = static_cast<QGridLayout *>(layout());
    while (auto item = grid->takeAt(0)) {
        item->widget()->hide();
        item->widget()->deleteLater();
        delete item;
    }
    for (int i = 0; i < colors.size(); ++i) {
        const QColor color = colors.at(i);
        auto tile = new Chip(color, this);
        tile->setFixedSize(24, 22);
        tile->shadeBand = colors.size() == 60 && i >= 10;
        tile->setCheckable(true);
        tile->setChecked(selected == color);
        grid->addWidget(tile, i / 10, i % 10);
        connect(tile, &QAbstractButton::clicked, this, [this, color, tile] {
            tile->setChecked(true);
            setCurrentColor(color);
            emit activated(color);
        });
    }
    emit colorsChanged();
}

void RibbonSwatchColorPicker::setCurrentColor(const QColor &color)
{
    if (!color.isValid() || selected == color)
        return;
    selected = color;
    for (int i = 0; i < layout()->count(); ++i)
        static_cast<Chip *>(layout()->itemAt(i)->widget())->setChecked(shades.at(i) == color);
    emit currentColorChanged(color);
}

RibbonColorPicker::RibbonColorPicker(QWidget *parent) : QWidget(parent)
{
    auto column = new QVBoxLayout(this);
    column->setContentsMargins(13, 11, 13, 11);
    column->setSpacing(6);
    column->setSizeConstraint(QLayout::SetFixedSize);
    auto heading = [&](const QString &text) {
        auto label = new QLabel(text, this);
        QFont f = font();
        f.setPixelSize(13);
        f.setWeight(QFont::DemiBold);
        label->setFont(f);
        label->setFixedHeight(20);
        column->addWidget(label);
    };
    heading(tr("Theme Colors"));
    swatches = new RibbonSwatchColorPicker(this);
    column->addWidget(swatches);
    heading(tr("Standard Colors"));
    auto standard = new RibbonSwatchColorPicker(this);
    QList<QColor> colors;
    for (QRgb rgb : {0xc00000, 0xff0000, 0xffc000, 0xffff00, 0x92d050,
                     0x00b050, 0x00b0f0, 0x0070c0, 0x002060, 0x7030a0})
        colors.append(QColor::fromRgb(rgb));
    standard->setColors(colors);
    column->addWidget(standard);
    connect(standard, &RibbonSwatchColorPicker::activated, this, [this](QColor color) {
        setCurrentColor(color);
        emit activated(color);
    });
    auto line = new PickerRule(this);
    line->setFixedHeight(1);
    column->addWidget(line);
    auto more = new PickerAction(this);
    more->setText(tr("More Colors…"));
    more->setObjectName(QStringLiteral("moreColors"));
    more->setFlat(true);
    more->setFixedSize(240, 30);
    more->setCheckable(true);
    auto preview = new Chip(currentColor(), more);
    preview->preview = true;
    preview->setGeometry(0, 6, 20, 18);
    preview->setFocusPolicy(Qt::NoFocus);
    preview->setAttribute(Qt::WA_TransparentForMouseEvents);
    column->addWidget(more);
    editor = new QWidget(this);
    editor->hide();
    column->addWidget(editor);
    connect(more, &QPushButton::clicked, this, &RibbonColorPicker::setExpanded);
    auto grid = new QGridLayout(editor);
    grid->setContentsMargins(0, 0, 0, 0);
    grid->setSpacing(4);
    for (int i = 0; i < 4; ++i) {
        const QString label = QStringLiteral("RGBA").mid(i, 1);
        auto text = new QLabel(label, this);
        text->setFixedWidth(14);
        auto spin = channels[i] = new RibbonSpinBox(this);
        spin->setAccessibleName(label);
        spin->setFixedSize(100, 30);
        spin->setRange(0, 255);
        grid->addWidget(text, i / 2, 2 * (i % 2));
        grid->addWidget(spin, i / 2, 2 * (i % 2) + 1);
        connect(spin, qOverload<int>(&QSpinBox::valueChanged), this, [this] {
            setCurrentColor(QColor(channels[0]->value(), channels[1]->value(),
                                   channels[2]->value(), channels[3]->value()));
            emit activated(currentColor());
        });
    }
    auto sync = [this, preview, standard](QColor color) {
        standard->setCurrentColor(color);
        preview->shade = color;
        preview->update();
        const int values[] = {color.red(), color.green(), color.blue(), color.alpha()};
        for (int i = 0; i < 4; ++i) {
            QSignalBlocker blocker(channels[i]);
            channels[i]->setValue(values[i]);
        }
    };
    sync(currentColor());
    connect(swatches, &RibbonSwatchColorPicker::currentColorChanged, this, sync);
    connect(swatches, &RibbonSwatchColorPicker::currentColorChanged, this, &RibbonColorPicker::currentColorChanged);
    connect(swatches, &RibbonSwatchColorPicker::activated, this, &RibbonColorPicker::activated);
}

bool RibbonColorPicker::isExpanded() const { return !editor->isHidden(); }

void RibbonColorPicker::setExpanded(bool expanded)
{
    editor->setVisible(expanded);
    findChild<QAbstractButton *>("moreColors")->setChecked(expanded);
}

void RibbonColorPicker::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    const auto c = widgetPalette(this);
    p.setBrush(c.panel);
    const bool modern = widgetModern(this);
    p.setPen(modern ? c.stroke : c.classicBorder);
    const RibbonUICore::Metrics metrics;
    const int radius = modern ? metrics.panelRadius : metrics.menuRadius;
    p.drawRoundedRect(QRectF(rect()).adjusted(.5, .5, -.5, -.5), radius, radius);
}

RibbonDatePicker::RibbonDatePicker(QWidget *parent) : QWidget(parent)
{
    auto row = new QHBoxLayout(this);
    row->setContentsMargins(0, 0, 0, 0);
    row->setSpacing(4);
    row->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    auto field = [&](const QString &name, int maximum, int width) {
        auto spin = new RibbonSpinBox(this);
        spin->setFixedWidth(width);
        spin->setAccessibleName(name);
        spin->setRange(1, maximum);
        row->addWidget(spin);
        connect(spin, qOverload<int>(&QSpinBox::valueChanged), this, [this] {
            QDate date(year->value(), month->value(), 1);
            date = date.addDays(qMin(day->value(), date.daysInMonth()) - 1);
            setCurrentDate(date);
            emit activated(date);
        });
        return spin;
    };
    year = field(tr("Year"), 9999, 104);
    month = field(tr("Month"), 12, 80);
    day = field(tr("Day"), 31, 80);
    auto trigger = new PickerAction(this);
    trigger->setObjectName(QStringLiteral("calendarButton"));
    trigger->setFixedSize(30, 30);
    trigger->setAccessibleName(tr("Calendar"));
    row->addWidget(trigger);
    auto popup = new PickerCalendarPopup(this);
    auto layout = new QVBoxLayout(popup);
    layout->setContentsMargins(10, 10, 10, 10);
    layout->setSpacing(0);
    layout->setSizeConstraint(QLayout::SetFixedSize);

    auto nav = new QHBoxLayout;
    nav->setSpacing(0);
    auto monthName = new QLabel(popup);
    auto headingFont = monthName->font();
    headingFont.setPixelSize(14);
    headingFont.setWeight(QFont::DemiBold);
    monthName->setFont(headingFont);
    monthName->setAlignment(Qt::AlignCenter);
    monthName->setFixedSize(180, 36);
    auto previous = new QPushButton(QStringLiteral("‹"), popup);
    auto next = new QPushButton(QStringLiteral("›"), popup);
    previous->setObjectName(QStringLiteral("previousMonth"));
    next->setObjectName(QStringLiteral("nextMonth"));
    previous->setAccessibleName(tr("Previous month"));
    next->setAccessibleName(tr("Next month"));
    for (auto button : {previous, next})
        button->setFixedSize(36, 36);
    nav->addWidget(previous);
    nav->addWidget(monthName);
    nav->addWidget(next);
    layout->addLayout(nav);

    auto calendar = new PickerCalendar(popup);
    calendar->setFixedSize(252, 222);
    auto calendarFont = calendar->font();
    calendarFont.setPixelSize(13);
    calendar->setFont(calendarFont);
    calendar->setDateRange(QDate(1, 1, 1), QDate(9999, 12, 31));
    calendar->setNavigationBarVisible(false);
    calendar->setFirstDayOfWeek(locale().firstDayOfWeek());
    calendar->setVerticalHeaderFormat(QCalendarWidget::NoVerticalHeader);
    calendar->setGridVisible(false);
    if (auto *grid = calendar->findChild<QTableView *>()) {
        grid->setFrameShape(QFrame::NoFrame);
        grid->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        grid->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    }
    layout->addWidget(calendar);
    auto line = new PickerRule(popup);
    line->setFixedHeight(1);
    layout->addWidget(line);
    auto today = new QPushButton(tr("Today"), popup);
    today->setObjectName(QStringLiteral("calendarToday"));
    today->setFixedHeight(30);
    layout->addWidget(today, 0, Qt::AlignRight);

    const auto updateHeading = [calendar, monthName, previous, next] {
        const QDate month(calendar->yearShown(), calendar->monthShown(), 1);
        monthName->setText(calendar->locale().toString(month, QStringLiteral("MMMM yyyy")));
        previous->setEnabled(month > QDate(1, 1, 1));
        next->setEnabled(month < QDate(9999, 12, 1));
    };
    connect(calendar, &QCalendarWidget::currentPageChanged, popup, updateHeading);
    connect(previous, &QPushButton::clicked, calendar, &QCalendarWidget::showPreviousMonth);
    connect(next, &QPushButton::clicked, calendar, &QCalendarWidget::showNextMonth);
    connect(trigger, &QPushButton::clicked, this,
            [this, popup, calendar, trigger, updateHeading, layout, monthName, previous, next, today] {
        const bool modern = widgetModern(this);
        setWidgetTheme(popup, widgetDark(this), modern, widgetAccent(this));
        layout->setContentsMargins(10, modern ? 10 : 8, 10, modern ? 10 : 8);
        monthName->setFixedHeight(modern ? 36 : 34);
        previous->setFixedHeight(monthName->height());
        next->setFixedHeight(monthName->height());
        calendar->setFixedHeight(modern ? 222 : 206);
        today->setFixedHeight(modern ? 30 : 26);
        const auto c = widgetPalette(this);
        QTextCharFormat weekday;
        weekday.setForeground(c.muted);
        for (int day = Qt::Monday; day <= Qt::Sunday; ++day)
            calendar->setWeekdayTextFormat(static_cast<Qt::DayOfWeek>(day), weekday);
        popup->setStyleSheet(QStringLiteral(
            "QLabel { color: %1; }"
            "QPushButton { background: transparent; border: 1px solid transparent; border-radius: 4px;"
            " color: %1; padding: 0 8px; font-size: 13px; }"
            "QPushButton:hover { background: %2; } QPushButton:pressed { background: %3; }"
            "QPushButton:focus { border-color: %4; } QPushButton:disabled { color: %5; }"
            "QPushButton#previousMonth, QPushButton#nextMonth { font-size: 20px; }"
            "QCalendarWidget QTableView { background: %6; alternate-background-color: %6; color: %7; }")
            .arg(c.ink.name(), c.hover.name(), c.pressed.name(), c.fieldFocus.name(),
                 c.disabled.name(), c.panel.name(), c.muted.name()));
        calendar->setSelectedDate(currentDate());
        calendar->showSelectedDate();
        updateHeading();
        popup->adjustSize();
        const auto *screen = trigger->screen();
        const QRect available = screen->availableGeometry();
        QPoint position = trigger->mapToGlobal(QPoint(trigger->width() - popup->width(), 34));
        if (position.y() + popup->height() > available.bottom() + 1)
            position.setY(trigger->mapToGlobal(QPoint(0, -popup->height() - 4)).y());
        position.setX(qBound(available.left(), position.x(),
                             qMax(available.left(), available.right() + 1 - popup->width())));
        position.setY(qBound(available.top(), position.y(),
                             qMax(available.top(), available.bottom() + 1 - popup->height())));
        popup->move(position);
        popup->show();
        calendar->setFocus(Qt::PopupFocusReason);
    });
    const auto choose = [this, popup, trigger](QDate date) {
        if (!popup->isVisible())
            return;
        setCurrentDate(date);
        popup->hide();
        trigger->setFocus(Qt::PopupFocusReason);
        emit activated(date);
    };
    connect(calendar, &QCalendarWidget::clicked, this, choose);
    connect(calendar, &QCalendarWidget::activated, this, choose);
    connect(today, &QPushButton::clicked, this, [choose] { choose(QDate::currentDate()); });
    setCurrentDate(QDate::currentDate());
}

void RibbonDatePicker::setCurrentDate(QDate date)
{
    if (!date.isValid() || date.year() < 1 || date.year() > 9999 || date == selected)
        return;
    selected = date;
    {
        QSignalBlocker y(year), m(month), d(day);
        year->setValue(date.year());
        month->setValue(date.month());
        day->setMaximum(date.daysInMonth());
        day->setValue(date.day());
    }
    emit currentDateChanged(date);
}
} // namespace RibbonUIWidget
