#include "ribbonwidgettheme.h"
#include "ribboninputs.h"
#include <QBoxLayout>
#include <QKeyEvent>
#include <QRegularExpression>
#include <QSignalBlocker>
#include <QLabel>
#include "ribboncontrols.h"
#include <QApplication>
#include <QFontDatabase>
#include <QPainter>
#include <QVariant>

static void initRibbonResources()
{
    Q_INIT_RESOURCE(ribbonwidgetresources);
}

namespace RibbonUIWidget {
namespace {
QVariant inherited(const QWidget *w, const char *key)
{
    for (; w; w = w->parentWidget()) {
        const auto value = w->property(key);
        if (value.isValid())
            return value;
    }
    return {};
}

int filledGlyph(int glyph)
{
    switch (glyph) {
#include "filled.inc"
    default: return glyph;
    }
}
}

bool widgetModern(const QWidget *w) { return inherited(w, "ribbonModern").toBool(); }
bool widgetDark(const QWidget *w)
{
    const auto dark = inherited(w, "ribbonDark");
    return dark.isValid() ? dark.toBool() : RibbonUICore::isDarkPalette(w ? w->palette() : QApplication::palette());
}
QColor widgetAccent(const QWidget *w) { return inherited(w, "ribbonAccent").value<QColor>(); }

RibbonUICore::Palette widgetPalette(const QWidget *w)
{
    return RibbonUICore::Palette::forAccent(widgetDark(w), widgetAccent(w), !inherited(w, "ribbonNeutralBorder").toBool());
}

void setWidgetTheme(QWidget *scope, bool dark, bool modern, QColor accent)
{
    if (!scope)
        return;
    scope->setProperty("ribbonDark", dark);
    scope->setProperty("ribbonModern", modern);
    scope->setProperty("ribbonAccent", accent);
    const auto c = widgetPalette(scope);
    QPalette pal = scope->palette();
    pal.setColor(QPalette::Window, c.canvas);
    pal.setColor(QPalette::Base, c.field);
    pal.setColor(QPalette::Button, c.buttonFace);
    pal.setColor(QPalette::ButtonText, c.ink);
    pal.setColor(QPalette::Text, c.ink);
    pal.setColor(QPalette::WindowText, c.ink);
    pal.setColor(QPalette::Highlight, c.selection);
    pal.setColor(QPalette::HighlightedText, c.ink);
    pal.setColor(QPalette::PlaceholderText, c.muted);
    pal.setColor(QPalette::Disabled, QPalette::Text, c.disabled);
    scope->setPalette(pal);
    const auto refresh = [](QWidget *w) {
        QEvent change(QEvent::StyleChange);
        QApplication::sendEvent(w, &change);
        w->updateGeometry();
        w->update();
    };
    refresh(scope);
    for (auto *w : scope->findChildren<QWidget *>())
        refresh(w);
}

QIcon widgetIcon(int glyph, int size, const QColor &color, bool filled)
{
    if (glyph <= 0 || size <= 0)
        return {};
    static const QString family = [] {
        initRibbonResources();
        const int id = QFontDatabase::addApplicationFont(QStringLiteral(":/RibbonUI/Widgets/Fluent.ttf"));
        return QFontDatabase::applicationFontFamilies(id).value(0);
    }();
    QPixmap pm(size * 2, size * 2);
    pm.setDevicePixelRatio(2);
    pm.fill(Qt::transparent);
    QPainter painter(&pm);
    QFont font(family);
    font.setPixelSize(size);
    painter.setFont(font);
    painter.setPen(color);
    painter.drawText(QRect(0, 0, size, size), Qt::AlignCenter, QString(QChar(ushort(filled ? filledGlyph(glyph) : glyph))));
    painter.end();
    return QIcon(pm);
}

namespace {
class ColorPreset : public QAbstractButton
{
public:
    explicit ColorPreset(QWidget *parent) : QAbstractButton(parent) { setFixedSize(74, 66); }
    QColor shade;
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        const auto c = widgetPalette(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(hasFocus() ? QPen(c.fieldFocus) : QPen(Qt::NoPen));
        p.setBrush(isDown() ? c.pressed : underMouse() ? c.splitHover : QColor(Qt::transparent));
        p.drawRoundedRect(rect().adjusted(1, 1, -1, -1), 5, 5);
        p.setPen(Qt::NoPen);
        p.setBrush(shade);
        p.drawEllipse(QPoint(37, 22), 14, 14);
        if (isChecked()) {
            p.setBrush(Qt::NoBrush);
            p.setPen(QPen(c.accent, 2));
            p.drawEllipse(QPoint(37, 22), 17, 17);
            widgetIcon(RibbonUICore::codepoint(RibbonUICore::Icon::Checkmark), 16, RibbonUICore::Palette::contrastingText(shade)).paint(&p, QRect(29, 14, 16, 16));
        }
        p.setPen(c.ink);
        QFont labelFont = font();
        labelFont.setPixelSize(12);
        labelFont.setBold(isChecked());
        p.setFont(labelFont);
        p.drawText(0, 43, width(), 20, Qt::AlignCenter, text());
    }
};
}

RibbonThemeCenter::RibbonThemeCenter(QWidget *parent) : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(14);
    auto *presets = new QHBoxLayout;
    layout->addLayout(presets);
    presets->setSpacing(6);
    int index = 0;
    const QStringList names{tr("Word"), tr("Teal"), tr("Forest"), tr("Violet"), tr("Berry"), tr("Copper"), tr("Slate")};
    for (QRgb rgb : {0x2C59B7, 0x007E83, 0x217346, 0x7046AD, 0xAC305F, 0xBA4D15, 0x526174}) {
        auto *button = new ColorPreset(this);
        button->setObjectName(QStringLiteral("themePreset%1").arg(index));
        button->setText(names[index]);
        button->setCheckable(true);
        button->shade = QColor::fromRgb(rgb);
        connect(button, &QAbstractButton::clicked, this, [this, button, index] {
            if (index == 0) resetColors();
            else applyAccent(button->shade.name());
        });
        presets->addWidget(button);
        ++index;
    }
    presets->addStretch();
    auto *row = new QHBoxLayout;
    layout->addLayout(row);
    row->addWidget(new QLabel(tr("Custom color"), this));
    auto *field = new RibbonLineEdit(this);
    field->setObjectName(QStringLiteral("themeHex"));
    field->setFixedSize(108, 28);
    field->setClearButtonEnabled(false);
    field->setPlaceholderText(QStringLiteral("#RRGGBB"));
    field->installEventFilter(this);
    row->addWidget(field);
    auto *apply = new RibbonButton(this);
    apply->setObjectName(QStringLiteral("applyThemeColor"));
    apply->setText(tr("Apply"));
    auto *reset = new RibbonButton(this);
    reset->setObjectName(QStringLiteral("restoreWord"));
    reset->setText(tr("Restore Word colors"));
    apply->setFixedHeight(28);
    reset->setFixedHeight(28);
    row->addWidget(apply);
    row->addWidget(reset);
    row->addStretch();
    auto *error = new QLabel(tr("Use six hex digits, for example #007E83."), this);
    error->setObjectName(QStringLiteral("themeError"));
    error->hide();
    layout->addWidget(error);
    auto commit = [this, field, error] {
        if (!applyAccent(field->text())) {
            error->show();
            field->setFocus();
            field->selectAll();
        }
    };
    connect(field, &QLineEdit::returnPressed, this, commit);
    connect(field, &QLineEdit::textEdited, error, &QWidget::hide);
    connect(apply, &QAbstractButton::clicked, this, commit);
    connect(reset, &QAbstractButton::clicked, this, &RibbonThemeCenter::resetColors);
    auto *follow = new RibbonCheckBox(this);
    follow->setObjectName(QStringLiteral("followWindowBorder"));
    follow->setText(tr("Match the window border to the custom color"));
    layout->addWidget(follow);
    connect(follow, &QCheckBox::clicked, this, [this](bool on) {
        window()->setProperty("ribbonNeutralBorder", !on);
        setWidgetTheme(window(), widgetDark(this), widgetModern(this), widgetAccent(this));
        emit configurationChanged();
    });
    auto *samples = new QHBoxLayout;
    layout->addLayout(samples);
    samples->setSpacing(18);
    for (int i = 0; i < 4; ++i) {
        auto *sample = new QWidget(this);
        sample->setObjectName(QStringLiteral("preview%1").arg(i));
        sample->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        auto *preview = new QHBoxLayout(sample);
        preview->setContentsMargins(0, 0, 0, 0);
        preview->setSpacing(8);
        auto *chip = new QWidget(sample);
        chip->setObjectName(QStringLiteral("chip"));
        chip->setFixedSize(22, 22);
        preview->addWidget(chip);
        auto *labels = new QVBoxLayout;
        labels->setSpacing(2);
        preview->addLayout(labels);
        for (const QString &name : {QStringLiteral("label"), QStringLiteral("value")}) {
            auto *label = new QLabel(sample);
            label->setObjectName(name);
            QFont font = label->font();
            font.setPixelSize(name == QStringLiteral("label") ? 12 : 11);
            label->setFont(font);
            labels->addWidget(label);
        }
        samples->addWidget(sample);
    }
    samples->addStretch();
    sync();
}

void RibbonThemeCenter::sync()
{
    auto *field = findChild<RibbonLineEdit *>();
    auto *follow = findChild<RibbonCheckBox *>();
    if (!field || !follow || !findChild<QWidget *>("preview3"))
        return;
    auto accent = widgetAccent(this);
    field->setText((accent.isValid() ? accent : QColor(44, 89, 183)).name().toUpper());
    auto *error = findChild<QLabel *>("themeError");
    error->hide();
    error->setStyleSheet(widgetDark(this) ? "color:#ffa09b" : "color:#a4262c");
    follow->setChecked(!inherited(this, "ribbonNeutralBorder").toBool());
    for (int i = 0; i < 7; ++i) {
        auto *preset = static_cast<ColorPreset *>(findChild<QAbstractButton *>(QStringLiteral("themePreset%1").arg(i)));
        preset->setChecked(i ? preset->shade == accent : !accent.isValid());
    }
    const auto c = widgetPalette(this);
    const QColor colors[] = {c.windowBorder, c.accent, c.fieldFocus, c.selection};
    const QStringList labels{tr("Window border"), tr("Active tab"), tr("Focus"), tr("Selection")};
    for (int i = 0; i < 4; ++i) {
        auto *sample = findChild<QWidget *>(QStringLiteral("preview%1").arg(i));
        const QString hex = colors[i].name().toUpper();
        sample->findChild<QWidget *>("chip")->setStyleSheet(
            QStringLiteral("background-color: %1; border-radius: 4px;").arg(hex));
        sample->findChild<QLabel *>("label")->setText(labels[i]);
        auto *value = sample->findChild<QLabel *>("value");
        value->setText(hex);
        value->setStyleSheet(QStringLiteral("color: %1;").arg(c.muted.name()));
    }
}

bool RibbonThemeCenter::applyAccent(const QString &hex)
{
    static const QRegularExpression pattern(QStringLiteral("^#?[a-fA-F0-9]{6}$"));
    if (!pattern.match(hex).hasMatch())
        return false;
    const auto color = QColor(QStringLiteral("#") + hex.right(6));
    setWidgetTheme(window(), widgetDark(this), widgetModern(this), color);
    sync();
    emit configurationChanged();
    return true;
}

void RibbonThemeCenter::resetColors()
{
    setWidgetTheme(window(), widgetDark(this), widgetModern(this));
    sync();
    emit configurationChanged();
}

bool RibbonThemeCenter::showWindowBorder() const { return !findChild<RibbonCheckBox *>()->isHidden(); }

void RibbonThemeCenter::setShowWindowBorder(bool show)
{
    findChild<RibbonCheckBox *>()->setVisible(show);
    findChild<QWidget *>("preview0")->setVisible(show);
}

void RibbonThemeCenter::changeEvent(QEvent *event)
{
    QWidget::changeEvent(event);
    if (event->type() == QEvent::StyleChange || event->type() == QEvent::PaletteChange)
        sync();
}

void RibbonThemeCenter::showEvent(QShowEvent *) { sync(); }

bool RibbonThemeCenter::eventFilter(QObject *, QEvent *event)
{
    if (event->type() == QEvent::KeyPress && static_cast<QKeyEvent *>(event)->key() == Qt::Key_Escape) {
        sync();
        return true;
    }
    return false;
}
} // namespace RibbonUIWidget
