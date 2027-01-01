#include "gallery.h"
#include <RibbonUIWidget/ribbonwidgettheme.h>

#include <QButtonGroup>
#include <QDate>
#include <QDoubleValidator>
#include <QLineEdit>
#include <QRandomGenerator>

static void initGalleryArtwork()
{
    static const bool ready = [] {
        Q_INIT_RESOURCE(artwork);
        return true;
    }();
    Q_UNUSED(ready);
}

using namespace RibbonUIWidget;

namespace RibbonWidgetGallery {
RibbonButton *button(const QString &text, RibbonUICore::Icon icon, bool background)
{
    auto *control = new RibbonButton;
    control->setText(text);
    if (icon != RibbonUICore::Icon::NoIcon)
        control->setIconSource(RibbonUICore::codepoint(icon));
    control->setShowBg(background);
    return control;
}

static RibbonTabGroup *group(RibbonTabPage *page, const QString &name, int width = 0)
{
    auto *control = new RibbonTabGroup;
    control->setText(name);
    if (width)
        control->setFixedWidth(width);
    page->addGroup(control);
    return control;
}

static QVBoxLayout *column(RibbonTabGroup *section, int spacing = 5)
{
    auto *layout = new QVBoxLayout;
    layout->setSpacing(spacing);
    layout->setAlignment(Qt::AlignCenter);
    section->contentLayout()->addLayout(layout);
    return layout;
}

RibbonSlider *slider(int value, int width, bool vertical, bool handles)
{
    auto *control = new RibbonSlider;
    control->setOrientation(vertical ? Qt::Vertical : Qt::Horizontal);
    control->setSlideWidth(width);
    control->setRange(0, 100);
    control->setValue(value);
    control->setShowButton(handles);
    control->setFixedSize(control->sizeHint());
    return control;
}

static void addAction(RibbonTabGroup *section, const QString &caption, QObject *owner,
               const std::function<void()> &action)
{
    auto *control = button(caption, RibbonUICore::Icon::Open);
    section->contentLayout()->addWidget(control, 0, Qt::AlignCenter);
    QObject::connect(control, &RibbonButton::clicked, owner, action);
}

void basicPage(RibbonTabPage *page, RibbonButton *custom, RibbonTour *tour)
{
    initGalleryArtwork();
    auto *sliders = group(page, "Slider", 183);
    sliders->setShowOpenExternal(true);
    auto *vertical = slider(20, 54, true);
    auto *plain = slider(40, 88, true, false);
    for (auto *control : {vertical, plain})
        sliders->contentLayout()->addWidget(control, 0, Qt::AlignVCenter);
    auto *horizontal = column(sliders, 0);
    horizontal->setContentsMargins(4, 0, 4, 0);
    horizontal->addWidget(slider(60, 40));
    horizontal->addWidget(slider(80, 88, false, false));
    if (tour)
        tour->addStep(sliders, "Sliders", "Vertical/Horizental sliders with/without buttons.");

    auto *switches = group(page, "Switch Button", 222);
    switches->setShowOpenExternal(true);
    const QColor switchColors[] = {Qt::red, QColor("orange"), Qt::blue, Qt::green,
                                    QColor("indigo"), Qt::yellow};
    for (int col = 0; col < 2; ++col) {
        auto *stack = column(switches);
        for (int row = 0; row < 3; ++row) {
            const int index = 3 * col + row;
            auto *toggle = new RibbonSwitchButton;
            toggle->setText(row == 2 ? QString() : QStringLiteral("Button"));
            toggle->setShowGrabberText(col == 0);
            toggle->setChecked(row == 1 || index == 5);
            auto update = [=](bool enabled) {
                toggle->setCheckedColor(enabled ? switchColors[index] : QColor());
            };
            toggle->setTextOnLeft(row == 1);
            update(!custom || custom->isChecked());
            if (custom)
                QObject::connect(custom, &RibbonButton::toggled, toggle, update);
            stack->addWidget(toggle);
        }
    }
    if (tour)
        tour->addStep(switches, "Switch Buttons", "Switch buttons with/without background color or grabber text.");

    auto *checks = group(page, "CheckBox", 115);
    checks->setShowOpenExternal(true);
    auto *checkColumn = column(checks, 10);
    auto *lastChecks = new QHBoxLayout;
    for (int i = 0; i < 4; ++i) {
        auto *check = new RibbonCheckBox;
        if (i < 2)
            check->setText("CheckBox");
        check->setChecked(i % 2 == 0);
        check->setTextOnLeft(i == 1);
        const QColor fills[] = {Qt::blue, Qt::red, QColor("orange"), QColor("purple")};
        auto update = [check, color = fills[i]](bool enabled) {
            check->setCheckedColors(enabled ? color : QColor(), enabled ? QColor(Qt::white) : QColor());
        };
        update(!custom || custom->isChecked());
        if (custom)
            QObject::connect(custom, &RibbonButton::toggled, check, update);
        if (i < 2)
            checkColumn->addWidget(check);
        else
            lastChecks->addWidget(check);
    }
    checkColumn->addLayout(lastChecks);
    if (tour)
        tour->addStep(checks, "CheckBoxs", "CheckBoxs with colorful background or with/without label text.");

    auto *buttons = group(page, "Button", 203);
    buttons->contentLayout()->setSpacing(1);
    buttons->setShowOpenExternal(true);
    for (int col = 0; col < 3; ++col) {
        auto *stack = column(buttons, 10);
        const RibbonUICore::Icon icons[3] = {RibbonUICore::Icon::Badge, RibbonUICore::Icon::Clock, RibbonUICore::Icon::Board};
        for (int row = 0; row < 3; ++row) {
            auto *control = button(col == 2 ? QString() : QStringLiteral("Button"),
                                   col == 2 ? icons[row] : row ? RibbonUICore::Icon::NoIcon
                                   : col == 0 ? RibbonUICore::Icon::Accessibility : RibbonUICore::Icon::Beaker, col == 0);
            control->setCheckable(row == 0);
            control->setShowTooltip(row != 2);
            control->setToolTip("Button");
            stack->addWidget(control);
        }
    }
    if (tour)
        tour->addStep(buttons, "Buttons", "Buttons with/without background or label text.");

    auto *push = group(page, "Push Button", 298);
    push->contentLayout()->setSpacing(10);
    const RibbonUICore::Icon icons[] = {RibbonUICore::Icon::AttachText, RibbonUICore::Icon::MeetNow, RibbonUICore::Icon::Heart, RibbonUICore::Icon::Search};
    for (int i = 0; i < 4; ++i) {
        auto *item = new RibbonPushButton;
        item->setText(i % 2 ? "Menu" : "No Menu");
        if (i == 2)
            item->setIcon(QIcon(":/RibbonUIAPP/widgets/heart.png"));
        else
            item->setIconSource(RibbonUICore::codepoint(icons[i]));
        if (i % 2) {
            auto *menu = item->ribbonMenu();
            menu->addAction(i == 1 ? "Test Item 1" : "Test Item 3");
            menu->addSeparator();
            menu->addAction(i == 1 ? "Test Item 2" : "Test Item 4")->setEnabled(i == 3);
        }
        push->contentLayout()->addWidget(item, 0, Qt::AlignVCenter);
    }
    if (tour)
        tour->addStep(push, "Push Buttons", "Push buttons with/without sub menu.");

    auto *radio = column(group(page, "Radio Button", 89), 12);
    auto *exclusive = new QButtonGroup(radio->parentWidget());
    for (const char *name : {"Item A", "Item B", "Item C"}) {
        auto *control = new RibbonRadioButton;
        control->setText(QString::fromLatin1(name));
        exclusive->addButton(control);
        radio->addWidget(control);
    }
}

class GallerySpinBox final : public RibbonSpinBox
{
public:
    explicit GallerySpinBox(bool fractional) : decimals(fractional)
    {
        setRange(0, 99);
        setFixedSize(90, 25);
        lineEdit()->setReadOnly(true);
        if (fractional) {
            decimalValidator.setLocale(locale());
            decimalValidator.setNotation(QDoubleValidator::StandardNotation);
            setIconSource(RibbonUICore::codepoint(RibbonUICore::Icon::DataPie));
        }
        lineEdit()->setText(textFromValue(value()));
    }

protected:
    QString textFromValue(int value) const override
    {
        return decimals ? locale().toString(value / 100.0, 'f', 2)
                        : RibbonSpinBox::textFromValue(value);
    }

    int valueFromText(const QString &text) const override
    {
        return decimals ? qRound(locale().toDouble(text) * 100)
                        : RibbonSpinBox::valueFromText(text);
    }

    QValidator::State validate(QString &text, int &position) const override
    {
        return decimals ? decimalValidator.validate(text, position)
                        : RibbonSpinBox::validate(text, position);
    }

private:
    bool decimals;
    QDoubleValidator decimalValidator{0.0, 0.99, 2};
};

static RibbonPopup *popupFor(RibbonTabPage *page);

enum class GalleryPicker { Swatches, Color, Date };

static void showPicker(RibbonTabPage *page, GalleryPicker kind)
{
    auto *panel = new QWidget;
    auto *layout = new QVBoxLayout(panel);
    layout->setContentsMargins(18, 12, 18, 18);
    layout->setSpacing(12);

    auto *heading = new QLabel(panel);
    auto font = heading->font();
    font.setPixelSize(16);
    heading->setFont(font);
    layout->addWidget(heading);

    if (kind == GalleryPicker::Date) {
        heading->setText("Date Picker");
        auto *picker = new RibbonDatePicker(panel);
        picker->setObjectName(QStringLiteral("galleryDatePicker"));
        const auto previous = page->property("galleryDate").toDate();
        if (previous.isValid())
            picker->setCurrentDate(previous);
        QObject::connect(picker, &RibbonDatePicker::activated, page, [page](QDate value) {
            page->setProperty("galleryDate", value);
        });
        layout->addWidget(picker, 0, Qt::AlignLeft);
    } else {
        const auto previous = page->property("galleryColor").value<QColor>();
        const QColor color = previous.isValid() ? previous : QColor("#156082");
        const auto saveColor = [page](QColor value) { page->setProperty("galleryColor", value); };
        if (kind == GalleryPicker::Color) {
            heading->setText("Color Picker");
            auto *picker = new RibbonColorPicker(panel);
            picker->setObjectName(QStringLiteral("galleryColorPicker"));
            picker->setCurrentColor(color);
            QObject::connect(picker, &RibbonColorPicker::activated, page, saveColor);
            layout->addWidget(picker, 0, Qt::AlignLeft);
        } else {
            heading->setText("Theme Swatches");
            auto *picker = new RibbonSwatchColorPicker(panel);
            picker->setObjectName(QStringLiteral("gallerySwatchPicker"));
            picker->setCurrentColor(color);
            QObject::connect(picker, &RibbonSwatchColorPicker::activated, page, saveColor);
            layout->addWidget(picker, 0, Qt::AlignLeft);
        }
        panel->setMinimumWidth(300);
    }
    setWidgetTheme(panel, widgetDark(page), widgetModern(page), widgetAccent(page));
    popupFor(page)->showContent(panel);
}

void inputPage(RibbonTabPage *page)
{
    auto *lines = group(page, "Line Edit", 332);
    lines->contentLayout()->setSpacing(10);
    auto *pickers = column(group(page, "Pickers", 160), 6);
    const auto addPicker = [page, pickers](GalleryPicker kind, const QString &label,
                                          RibbonUICore::Icon icon, const char *name) {
        auto *command = button(label, icon);
        command->setObjectName(QString::fromLatin1(name));
        pickers->addWidget(command);
        QObject::connect(command, &RibbonButton::clicked, page, [page, kind] {
            showPicker(page, kind);
        });
    };
    addPicker(GalleryPicker::Swatches, "Theme Swatches", RibbonUICore::Icon::ColorFill, "galleryOpenSwatches");
    addPicker(GalleryPicker::Color, "Color Picker", RibbonUICore::Icon::Color, "galleryOpenColor");
    addPicker(GalleryPicker::Date, "Date Picker", RibbonUICore::Icon::Calendar, "galleryOpenDate");
    auto *multiline = group(page, "Text Edit", 332);
    multiline->contentLayout()->setSpacing(10);
    auto *boxes = group(page, "Combo Box", 362);
    boxes->contentLayout()->setSpacing(10);
    for (int col = 0; col < 2; ++col) {
        auto *lineColumn = column(lines, 10);
        auto *textColumn = column(multiline, 30);
        auto *boxColumn = column(boxes, 10);
        for (int row = 0; row < 2; ++row) {
            const RibbonUICore::Icon icon = row == 0 ? RibbonUICore::Icon::Search : RibbonUICore::Icon::Keyboard;
            auto *line = new RibbonLineEdit;
            line->setFixedSize(150, 25);
            line->setShowClearBtn(row == 0);
            if (col)
                line->setIconSource(RibbonUICore::codepoint(icon));
            lineColumn->addWidget(line);
            auto *editor = new RibbonTextEdit;
            editor->setFixedSize(150, 25);
            editor->setShowClearBtn(row == 0);
            if (col)
                editor->setIconSource(RibbonUICore::codepoint(icon));
            textColumn->addWidget(editor);
            auto *box = new RibbonComboBox;
            box->setFixedSize(165, 28);
            box->addItems({"Test Item 1", "Test Item 2", "Test Item 3"});
            box->setEditable(row == 1);
            if (row == 1)
                box->setInsertPolicy(QComboBox::InsertAtBottom);
            if (col)
                box->setIconSource(RibbonUICore::codepoint(row ? RibbonUICore::Icon::Calendar : RibbonUICore::Icon::Beaker));
            boxColumn->addWidget(box);
        }
    }
    auto *spinGroup = group(page, "Spin Box", 120);
    spinGroup->setShowBorder(false);
    spinGroup->contentLayout()->setContentsMargins(11, 5, 6, 20);
    auto *spins = column(spinGroup, 10);
    spins->addWidget(new GallerySpinBox(false), 0, Qt::AlignLeft);
    spins->addWidget(new GallerySpinBox(true), 0, Qt::AlignLeft);
}

void progressPage(RibbonTabPage *page)
{
    auto *control = slider(40, 88, true, false);
    group(page, QString(), 56)->contentLayout()->addWidget(control, 0, Qt::AlignCenter);
    auto *bars = group(page, "ProgressBar", 432);
    bars->contentLayout()->setContentsMargins(15, 5, 15, 20);
    auto *rings = group(page, "ProgressRing", 640);
    rings->contentLayout()->setContentsMargins(15, 5, 15, 20);
    bars->contentLayout()->setSpacing(10);
    rings->contentLayout()->setSpacing(10);
    const RibbonProgressBar::LabelPosition positions[] = {
        RibbonProgressBar::Top, RibbonProgressBar::Left, RibbonProgressBar::Right,
        RibbonProgressBar::Bottom
    };
    auto configure = [control](RibbonProgressBar *progress, bool running,
                               RibbonProgressBar::LabelPosition position) {
        progress->setTextLabelPosition(position);
        progress->setIndeterminate(running);
        progress->setValue(control->value() / 100.0);
        if (!running)
            QObject::connect(control, &RibbonSlider::valueChanged, progress,
                             [progress](int value) { progress->setValue(value / 100.0); });
    };
    for (bool running : {false, true}) {
        auto *barColumn = column(bars, 4);
        for (auto position : positions) {
            auto *bar = new RibbonProgressBar;
            bar->setBarWidth(100);
            configure(bar, running, position);
            barColumn->addWidget(bar, 0, Qt::AlignLeft);
        }
        auto *ringRow = new QHBoxLayout;
        ringRow->setSpacing(4);
        rings->contentLayout()->addLayout(ringRow);
        for (auto position : positions) {
            auto *ring = new RibbonProgressRing;
            ring->setBarWidth(30);
            configure(ring, running, position);
            ringRow->addWidget(ring, 0, Qt::AlignCenter);
        }
        auto *centered = new RibbonProgressRing;
        centered->setCenterInTextLabel(true);
        configure(centered, running, RibbonProgressBar::Center);
        ringRow->addWidget(centered, 0, Qt::AlignCenter);
    }
    auto *unlabeledBars = column(bars);
    auto *unlabeledRings = column(rings);
    for (bool running : {true, false}) {
        auto *bar = new RibbonProgressBar;
        bar->setBarWidth(100);
        configure(bar, running, RibbonProgressBar::NoLabel);
        unlabeledBars->addWidget(bar);
        auto *ring = new RibbonProgressRing;
        ring->setBarWidth(30);
        configure(ring, running, RibbonProgressBar::NoLabel);
        unlabeledRings->addWidget(ring);
    }
}

void indicatorPage(RibbonTabPage *page)
{
    auto *rings = group(page, "BusyRing", 119);
    rings->contentLayout()->setContentsMargins(15, 5, 15, 20);
    rings->contentLayout()->setSpacing(10);
    auto *bars = column(group(page, "BusyBar", 134), 45);
    auto *paging = column(group(page, "PageIndicator", 446), 14);
    for (int i = 0; i < 2; ++i) {
        auto *ring = new RibbonBusyRing;
        ring->setClockwise(i == 0);
        rings->contentLayout()->addWidget(ring);
        auto *bar = new RibbonBusyBar;
        bar->setBarWidth(100);
        bar->setReversed(i == 1);
        bars->addWidget(bar);
        auto *pages = new RibbonPageIndicator;
        pages->setCount(i == 0 ? 100 : 10);
        pages->setShowPagination(i == 0);
        paging->addWidget(pages);
    }
}

static QVBoxLayout *examplePanel(QWidget *panel, const QString &title)
{
    panel->setFixedWidth(500);
    auto *layout = new QVBoxLayout(panel);
    layout->setContentsMargins(30, 30, 30, 30);
    auto *heading = new QLabel(title);
    auto font = heading->font();
    font.setPixelSize(20);
    heading->setFont(font);
    layout->addWidget(heading, 0, Qt::AlignHCenter);
    return layout;
}

static void showTable(RibbonPopup *popup, RibbonMessageBarGroup *messages)
{
    auto *panel = new QWidget;
    auto *layout = examplePanel(panel, "Table View Example");
    auto *table = new RibbonTableView;
    table->viewport()->setAutoFillBackground(false);
    table->viewport()->setAttribute(Qt::WA_OpaquePaintEvent, false);
    table->setFixedHeight(400);
    layout->addWidget(table);
    table->setColumnsData({"name", "price", "action"});
    table->setColumnsWidth({150, 150, 100});
    table->setColumnsReadability({true, false, false});
    table->setRowsData({
        QVariantMap{{"name", "Test 0"}, {"price", 5.1}},
        QVariantMap{{"name", "Test 11111231233131231231dsadasdasdadasdsdadsaa"}, {"price", 1.9}},
        QVariantMap{{"name", "Test 2222"}, {"price", 7.2}},
        QVariantMap{{"name", "Test 323"}, {"price", 5.3}}
    });
    table->setCellFactory("action", [messages](QWidget *parent, int row, const QVariantMap &) {
        auto *action = button(QStringLiteral("Button %1").arg(row));
        action->setParent(parent);
        if (messages)
            QObject::connect(action, &RibbonButton::clicked, messages, [messages, action] {
                messages->showMessage(RibbonMessageBar::Info, action->text() + " clicked!");
            });
        return action;
    });
    auto *actions = new QHBoxLayout;
    actions->setAlignment(Qt::AlignHCenter);
    auto *append = button("Add Table Item", RibbonUICore::Icon::AddCircle);
    auto *clear = button("Clear Table", RibbonUICore::Icon::DismissCircle);
    actions->addWidget(append);
    actions->addWidget(clear);
    layout->addLayout(actions);
    QObject::connect(append, &RibbonButton::clicked, table, [table] {
        auto *random = QRandomGenerator::global();
        table->appendRow({{"name", QString::number(random->generateDouble() * 10.5)},
                          {"price", QString::number(random->generateDouble() * 10)}});
    });
    QObject::connect(clear, &RibbonButton::clicked, table, &RibbonTableView::clear);
    popup->showContent(panel);
}

static void showMessages(RibbonPopup *popup)
{
    auto *panel = new QWidget;
    auto *layout = examplePanel(panel, "Message List View Example");
    auto *messages = new RibbonMessageListView;
    messages->autoScrollToBottom = true;
    messages->setFixedHeight(500);
    layout->addWidget(messages);
    auto *actions = new QHBoxLayout;
    actions->setAlignment(Qt::AlignHCenter);
    auto *append = button("Add Message", RibbonUICore::Icon::AddCircle);
    auto *clear = button("Clear Message", RibbonUICore::Icon::DismissCircle);
    actions->addWidget(append);
    actions->addWidget(clear);
    layout->addLayout(actions);
    QObject::connect(append, &RibbonButton::clicked, messages, [messages] {
        auto *message = new RibbonMessage;
        auto *random = QRandomGenerator::global();
        const bool received = random->bounded(2) == 0;
        message->setReceived(received);
        message->setSenderText(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz")
                               + (received ? " Recieved" : " Sent"));
        message->setText(QString::number(random->generateDouble() * 10));
        messages->addMessage(message);
    });
    QObject::connect(clear, &RibbonButton::clicked, messages, &RibbonMessageListView::clearMessages);
    popup->showContent(panel);
}

static void dialog(QWidget *window, bool triple)
{
    auto *prompt = new RibbonPopupDialog(window);
    prompt->setAttribute(Qt::WA_DeleteOnClose);
    prompt->setTitle("RibbonUI");
    prompt->setMessage("Test Popup Dialog");
    prompt->setPositiveText("Yes");
    prompt->setNegativeText("No");
    prompt->setNeutralText("Cancel");
    prompt->setButtonFlags(RibbonPopupDialog::PositiveButton | RibbonPopupDialog::NegativeButton
                           | (triple ? RibbonPopupDialog::NeutralButton : 0));
    QObject::connect(prompt, &RibbonPopupDialog::closed, prompt, &QObject::deleteLater);
    prompt->open();
}

static RibbonPopup *popupFor(RibbonTabPage *page)
{
    auto *host = page->window();
    if (auto *window = qobject_cast<RibbonWindow *>(host))
        return window->popup();
    auto *popup = host->findChild<RibbonPopup *>(QStringLiteral("galleryPopup"), Qt::FindDirectChildrenOnly);
    if (!popup) {
        popup = new RibbonPopup(host);
        popup->setObjectName(QStringLiteral("galleryPopup"));
    }
    return popup;
}

static RibbonMessageBarGroup *messagesFor(RibbonTabPage *page)
{
    auto *host = page->window();
    if (auto *window = qobject_cast<RibbonWindow *>(host))
        return qobject_cast<RibbonMessageBarGroup *>(window->messageBar());
    return host->findChild<RibbonMessageBarGroup *>(QStringLiteral("galleryNotifications"));
}

void viewsPage(RibbonTabPage *page)
{
    addAction(group(page, "MessageListView", 199), "Open Message List View", page,
              [page] { showMessages(popupFor(page)); });
    addAction(group(page, "TableView", 156), "Open Table View", page,
              [page] { showTable(popupFor(page), messagesFor(page)); });
}

void othersPage(RibbonTabPage *others)
{
    auto *sampleText = column(group(others, "Text"));
    for (const bool readOnly : {false, true}) {
        auto *sample = new RibbonText;
        sample->setPlainText(readOnly ? "Test Text (Read Only)" : "Test Text");
        sample->setReadOnly(readOnly);
        sample->setFixedSize(144, 26);
        sampleText->addWidget(sample);
    }
    auto *menuSection = group(others, "Menu", 127);
    auto *menuBtn = button("Open Menu", RibbonUICore::Icon::Open);
    menuSection->contentLayout()->addWidget(menuBtn, 0, Qt::AlignCenter);
    auto *testMenu = new RibbonMenu(menuBtn);
    testMenu->addAction("Test Item 1");
    testMenu->addSeparator();
    testMenu->addAction("Test Item 2");
    QObject::connect(menuBtn, &RibbonButton::clicked, testMenu, [=] {
        testMenu->popup(menuBtn->mapToGlobal(QPoint(0, menuBtn->height())));
    });
    auto *popupGroup = group(others, "Popup", 266);
    popupGroup->contentLayout()->setContentsMargins(15, 5, 15, 23);
    auto *popups = column(popupGroup, 10);
    for (const QString &label : {QStringLiteral("Open Popup"),
                                 QStringLiteral("Open Popup Dialog (Double Choices)"),
                                 QStringLiteral("Open Popup Dialog (Triple Choices)")}) {
        auto *open = button(label, RibbonUICore::Icon::Open);
        popups->addWidget(open, 0, Qt::AlignLeft);
        QObject::connect(open, &RibbonButton::clicked, others, [others, label] {
            if (label == "Open Popup") {
                auto *blank = new QWidget;
                blank->setFixedSize(200, 200);
                popupFor(others)->showContent(blank);
            } else {
                dialog(others->window(), label.contains("Triple"));
            }
        });
    }
    auto *notificationGroup = group(others, "MessageBar", 192);
    notificationGroup->contentLayout()->setContentsMargins(15, 5, 15, 23);
    auto *notifications = column(notificationGroup, 10);
    auto *generate = button("Generate One Message", RibbonUICore::Icon::Add);
    auto *clear = button("Clear All Messages", RibbonUICore::Icon::DismissCircle);
    notifications->addWidget(generate, 0, Qt::AlignLeft);
    notifications->addWidget(clear, 0, Qt::AlignLeft);
    QObject::connect(generate, &RibbonButton::clicked, others, [others] {
        if (auto *bar = messagesFor(others)) {
            auto *random = QRandomGenerator::global();
            const auto type = static_cast<RibbonMessageBar::Type>(random->bounded(6));
            bar->showMessage(type, QStringLiteral("test%1").arg(random->bounded(6)));
        }
    });
    QObject::connect(clear, &RibbonButton::clicked, others, [others] {
        if (auto *bar = messagesFor(others))
            bar->clearMessages();
    });
}

} // namespace RibbonWidgetGallery
