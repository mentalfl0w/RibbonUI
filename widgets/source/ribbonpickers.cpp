#include "ribbonpickers.h"
#include "ribbonstyle.h"
#include <QAbstractButton>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPainter>
#include <QSignalBlocker>
#include <QStyleOptionSpinBox>

namespace Ribbon {
namespace {
Palette theme(const QWidget *widget)
{
    return isDarkPalette(widget->palette()) ? Palette::dark() : Palette::light();
}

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

    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        const auto c = theme(this);
        if (!isEnabled())
            p.setOpacity(0.4);
        if (!preview) {
            const int stroke = isChecked() ? 2 : hasFocus() ? 1 : 0;
            p.setPen(stroke ? QPen(c.accent, stroke) : QPen(Qt::NoPen));
            p.setBrush(isDown() ? c.pressed : underMouse() ? c.hover : QColor(Qt::transparent));
            const qreal d = stroke / 2.0;
            p.drawRoundedRect(QRectF(rect()).adjusted(d, d, -d, -d), 4, 4);
        }
        p.setPen(c.stroke);
        p.setBrush(shade);
        const qreal d = preview ? 0.5 : 4.5;
        const int radius = preview ? Metrics{}.fieldRadius : 2;
        p.drawRoundedRect(QRectF(rect()).adjusted(d, d, -d, -d), radius, radius);
    }
};
}

RibbonSpinBox::RibbonSpinBox(QWidget *parent) : QSpinBox(parent)
{
    setFixedHeight(30);
    setKeyboardTracking(false);
    QFont f = font();
    f.setPixelSize(13);
    setFont(f);
    lineEdit()->setTextMargins(6, 0, 0, 0);
}

void RibbonSpinBox::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    const auto c = theme(this);
    QStyleOptionSpinBox opt;
    initStyleOption(&opt);
    p.setPen(hasFocus() ? c.fieldFocus : underMouse() ? c.mark : c.fieldStroke);
    p.setBrush(c.field);
    const int r = Metrics{}.fieldRadius;
    p.drawRoundedRect(QRectF(rect()).adjusted(.5, .5, -.5, -.5), r, r);
    for (auto part : {QStyle::SC_SpinBoxUp, QStyle::SC_SpinBoxDown}) {
        const QRect box = style()->subControlRect(QStyle::CC_SpinBox, &opt, part, this);
        if (opt.activeSubControls & part)
            p.fillRect(box, opt.state & QStyle::State_Sunken ? c.flatPressed : c.flatHover);
        const QPoint center = box.center();
        const int dy = part == QStyle::SC_SpinBoxUp ? 1 : -1;
        p.setPen(QPen(isEnabled() ? c.ink : c.disabled, 0.7));
        p.drawLine(center + QPoint(-2, dy), center + QPoint(0, -dy));
        p.drawLine(center + QPoint(2, dy), center + QPoint(0, -dy));
    }
}

RibbonSwatchColorPicker::RibbonSwatchColorPicker(QWidget *parent) : QWidget(parent)
{
    auto grid = new QGridLayout(this);
    grid->setContentsMargins(0, 0, 0, 0);
    grid->setSpacing(4);
    grid->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    QList<QColor> defaults;
    for (QRgb rgb : {0x000000, 0xffffff, 0x2c59b7, 0x00a1ae, 0x24844a, 0xffbc00, 0xed732e, 0xc4314b,
                     0x595959, 0xd1d1d0, 0x8aaaeb, 0x80dbe3, 0x92cf99, 0xffe699, 0xffc89e, 0xeda2b2})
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
        tile->setFixedSize(28, 28);
        tile->setCheckable(true);
        tile->setChecked(selected == color);
        grid->addWidget(tile, i / 8, i % 8);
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
    column->setContentsMargins(0, 0, 0, 0);
    column->setSpacing(8);
    column->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    swatches = new RibbonSwatchColorPicker(this);
    auto preview = new Chip(currentColor(), this);
    preview->preview = true;
    preview->setFixedSize(252, 32);
    preview->setFocusPolicy(Qt::NoFocus);
    preview->setAttribute(Qt::WA_TransparentForMouseEvents);
    column->addWidget(preview);
    column->addWidget(swatches);
    auto grid = new QGridLayout;
    grid->setSpacing(4);
    column->addLayout(grid);
    for (int i = 0; i < 4; ++i) {
        const QString label = QStringLiteral("RGBA").mid(i, 1);
        auto text = new QLabel(label, this);
        text->setFixedWidth(20);
        auto spin = channels[i] = new RibbonSpinBox(this);
        spin->setAccessibleName(label);
        spin->setFixedWidth(100);
        spin->setRange(0, 255);
        grid->addWidget(text, i / 2, 2 * (i % 2));
        grid->addWidget(spin, i / 2, 2 * (i % 2) + 1);
        connect(spin, qOverload<int>(&QSpinBox::valueChanged), this, [this] {
            setCurrentColor(QColor(channels[0]->value(), channels[1]->value(),
                                   channels[2]->value(), channels[3]->value()));
            emit activated(currentColor());
        });
    }
    auto sync = [this, preview](QColor color) {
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
} // namespace Ribbon
