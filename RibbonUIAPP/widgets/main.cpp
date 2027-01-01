#include <ribbonwidgets.h>

#include <QApplication>
#include <QButtonGroup>
#include <QDesktopServices>
#include <QSettings>
#include <QScreen>
#include <QRandomGenerator>
#include <QWindow>
#include <QDate>
#include <QTimer>

using namespace Ribbon;

namespace {
RibbonButton *button(const QString &text, Icon icon = Icon::NoIcon, bool background = true)
{
    auto *control = new RibbonButton;
    control->setText(text);
    if (icon != Icon::NoIcon)
        control->setIconSource(codepoint(icon));
    control->setShowBg(background);
    return control;
}

RibbonTabGroup *group(RibbonTabPage *page, const QString &name, int width = 0)
{
    auto *control = new RibbonTabGroup;
    control->setText(name);
    if (width)
        control->setFixedWidth(width);
    page->addGroup(control);
    return control;
}

QVBoxLayout *column(RibbonTabGroup *section, int spacing = 5)
{
    auto *layout = new QVBoxLayout;
    layout->setSpacing(spacing);
    layout->setAlignment(Qt::AlignCenter);
    section->contentLayout()->addLayout(layout);
    return layout;
}

RibbonSlider *slider(int value, int width, bool vertical = false, bool handles = true)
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

void addAction(RibbonTabGroup *section, const QString &caption, QObject *owner,
               const std::function<void()> &action)
{
    auto *control = button(caption);
    section->contentLayout()->addWidget(control);
    QObject::connect(control, &RibbonButton::clicked, owner, action);
}

void basicPage(RibbonTabPage *page, RibbonButton *custom, RibbonTour *tour)
{
    auto *sliders = group(page, "Slider", 183);
    sliders->setShowOpenExternal(true);
    auto *vertical = slider(20, 40, true);
    auto *plain = slider(40, 40, true, false);
    for (auto *control : {vertical, plain})
        sliders->contentLayout()->addWidget(control, 0, Qt::AlignVCenter);
    auto *horizontal = column(sliders, 0);
    horizontal->setContentsMargins(4, 0, 4, 0);
    horizontal->addWidget(slider(60, 40));
    horizontal->addWidget(slider(80, 40, false, false));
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
            update(custom->isChecked());
            QObject::connect(custom, &RibbonButton::toggled, toggle, update);
            stack->addWidget(toggle);
        }
    }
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
        update(custom->isChecked());
        QObject::connect(custom, &RibbonButton::toggled, check, update);
        if (i < 2)
            checkColumn->addWidget(check);
        else
            lastChecks->addWidget(check);
    }
    checkColumn->addLayout(lastChecks);
    tour->addStep(checks, "CheckBoxs", "CheckBoxs with colorful background or with/without label text.");

    auto *buttons = group(page, "Button", 203);
    buttons->contentLayout()->setSpacing(1);
    buttons->setShowOpenExternal(true);
    for (int col = 0; col < 3; ++col) {
        auto *stack = column(buttons, 10);
        const Icon icons[3] = {Icon::Badge, Icon::Clock, Icon::Board};
        for (int row = 0; row < 3; ++row) {
            auto *control = button(col == 2 ? QString() : QStringLiteral("Button"),
                                   col == 2 ? icons[row] : row ? Icon::NoIcon
                                   : col == 0 ? Icon::Accessibility : Icon::Beaker, col == 0);
            control->setCheckable(row == 0);
            control->setShowTooltip(row != 2);
            control->setToolTip("Button");
            stack->addWidget(control);
        }
    }
    tour->addStep(buttons, "Buttons", "Buttons with/without background or label text.");

    auto *push = group(page, "Push Button", 298);
    push->contentLayout()->setSpacing(10);
    const Icon icons[] = {Icon::AttachText, Icon::MeetNow, Icon::Heart, Icon::Search};
    for (int i = 0; i < 4; ++i) {
        auto *item = new RibbonPushButton;
        item->setText(i % 2 ? "Menu" : "No Menu");
        if (i == 2)
            item->setIcon(QIcon(":/RibbonUIAPP/widgets/heart.png"));
        else
            item->setIconSource(codepoint(icons[i]));
        if (i % 2) {
            auto *menu = item->ribbonMenu();
            menu->addAction(i == 1 ? "Test Item 1" : "Test Item 3");
            menu->addSeparator();
            menu->addAction(i == 1 ? "Test Item 2" : "Test Item 4")->setEnabled(i == 3);
        }
        push->contentLayout()->addWidget(item, 0, Qt::AlignVCenter);
    }
    tour->addStep(push, "Push Buttons", "Push buttons with/without sub menu.");

    auto *radio = column(group(page, "Radio Button", 89));
    auto *exclusive = new QButtonGroup(page);
    for (const char *name : {"Item A", "Item B", "Item C"}) {
        auto *control = new RibbonRadioButton;
        control->setText(QString::fromLatin1(name));
        exclusive->addButton(control);
        radio->addWidget(control);
    }
}

void inputPage(RibbonTabPage *page)
{
    auto *lines = group(page, "Line Edit", 332);
    lines->contentLayout()->setSpacing(10);
    auto *multiline = group(page, "Text Edit", 332);
    multiline->contentLayout()->setSpacing(10);
    auto *boxes = group(page, "Combo Box", 362);
    boxes->contentLayout()->setSpacing(10);
    for (int col = 0; col < 2; ++col) {
        auto *lineColumn = column(lines, 10);
        auto *textColumn = column(multiline, 30);
        auto *boxColumn = column(boxes, 10);
        for (int row = 0; row < 2; ++row) {
            const Icon icon = row == 0 ? Icon::Search : Icon::Keyboard;
            auto *line = new RibbonLineEdit;
            line->setFixedSize(150, 25);
            line->setShowClearBtn(row == 0);
            if (col)
                line->setIconSource(codepoint(icon));
            lineColumn->addWidget(line);
            auto *editor = new RibbonTextEdit;
            editor->setFixedSize(150, 25);
            editor->setShowClearBtn(row == 0);
            if (col)
                editor->setIconSource(codepoint(icon));
            textColumn->addWidget(editor);
            auto *box = new RibbonComboBox;
            box->setFixedWidth(150);
            box->addItems({"Test Item 1", "Test Item 2", "Test Item 3"});
            box->setEditable(row == 1);
            if (col)
                box->setIconSource(codepoint(row ? Icon::Calendar : Icon::Beaker));
            boxColumn->addWidget(box);
        }
    }
    auto *spinGroup = group(page, "Spin Box", 120);
    spinGroup->setShowBorder(false);
    auto *spins = column(spinGroup, 10);
    auto *whole = new RibbonSpinBox;
    whole->setFixedSize(90, 25);
    spins->addWidget(whole);
    auto *pie = new RibbonSpinBox;
    pie->setIconSource(codepoint(Icon::DataPie));
    pie->setFixedSize(90, 25);
    spins->addWidget(pie);
}

void progressPage(RibbonTabPage *page)
{
    auto *control = slider(40, 40, true, false);
    group(page, QString())->contentLayout()->addWidget(control, 0, Qt::AlignVCenter);
    auto *bars = group(page, "ProgressBar");
    auto *rings = group(page, "ProgressRing");
    const RibbonProgressBar::LabelPosition positions[] = {
        RibbonProgressBar::Top, RibbonProgressBar::Left, RibbonProgressBar::Right, RibbonProgressBar::Bottom
    };
    for (int col = 0; col < 4; ++col) {
        auto *barColumn = column(bars);
        auto *ringColumn = column(rings);
        for (int row = 0; row < 4; ++row) {
            auto *bar = new RibbonProgressBar;
            auto *ring = new RibbonProgressRing;
            bar->setBarWidth(100);
            ring->setBarWidth(30);
            for (auto *progress : {bar, static_cast<RibbonProgressBar *>(ring)}) {
                progress->setTextLabelPosition(positions[row]);
                progress->setIndeterminate(col % 2);
                progress->setShowText(col < 2 || row < 2);
                progress->setValue(.4);
                QObject::connect(control, &RibbonSlider::valueChanged, progress,
                                 [progress](int value) { progress->setValue(value / 100.0); });
            }
            if (col < 2 || row == 0)
                barColumn->addWidget(bar);
            else
                delete bar;
            if (col < 2 || row < 2)
                ringColumn->addWidget(ring);
            else
                delete ring;
        }
    }
}

void indicatorPage(RibbonTabPage *page)
{
    auto *rings = group(page, "BusyRing");
    auto *bars = column(group(page, "BusyBar"));
    auto *paging = column(group(page, "PageIndicator"));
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

RibbonPaperView *paperView()
{
    auto *paper = new RibbonPaperView;
    paper->setPageHeight(730);
    auto *layout = paper->pageLayout();
    layout->setContentsMargins(0, 80, 0, 50);
    layout->setSpacing(20);
    auto text = [layout](const QString &value, int pixels) {
        auto *label = new RibbonText;
        QFont font = label->font();
        font.setPixelSize(pixels);
        font.setBold(true);
        font.setItalic(true);
        label->setFont(font);
        label->setPlainText(value);
        label->selectAll();
        label->setAlignment(Qt::AlignHCenter);
        auto cursor = label->textCursor();
        cursor.clearSelection();
        label->setTextCursor(cursor);
        label->setFixedHeight(label->sizeHint().height());
        layout->addWidget(label);
    };
    text("RibbonUI", 50);
    auto *mark = new QLabel;
    mark->setPixmap(QPixmap(":/RibbonUI/Widgets/icon.png").scaled(300, 300, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    mark->setGraphicsEffect(new RibbonShadow(mark));
    layout->addWidget(mark, 0, Qt::AlignHCenter);
    text("A Lightweight, minimalist and \nelegant Qt component library.", 30);
    text("Author: mentalfl0w", 25);
    text("Email: mentalflow@ourdocs.cn", 25);
    text("Current Version: V1.2.0", 20);
    return paper;
}

QVBoxLayout *examplePanel(QWidget *panel, const QString &title)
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

void showTable(RibbonWindow &window, RibbonMessageBarGroup *messages)
{
    auto *panel = new QWidget;
    auto *layout = examplePanel(panel, "Table View Example");
    auto *table = new RibbonTableView;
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
        QObject::connect(action, &RibbonButton::clicked, messages, [messages, action] {
            messages->showMessage(RibbonMessageBar::Info, action->text() + " clicked!");
        });
        return action;
    });
    auto *actions = new QHBoxLayout;
    actions->setAlignment(Qt::AlignHCenter);
    auto *append = button("Add Table Item", Icon::AddCircle);
    auto *clear = button("Clear Table", Icon::DismissCircle);
    actions->addWidget(append);
    actions->addWidget(clear);
    layout->addLayout(actions);
    QObject::connect(append, &RibbonButton::clicked, table, [table] {
        auto *random = QRandomGenerator::global();
        table->appendRow({{"name", QString::number(random->generateDouble() * 10.5)},
                          {"price", QString::number(random->generateDouble() * 10)}});
    });
    QObject::connect(clear, &RibbonButton::clicked, table, &RibbonTableView::clear);
    window.popup()->showContent(panel);
}

void showMessages(RibbonWindow &window)
{
    auto *panel = new QWidget;
    auto *layout = examplePanel(panel, "Message List View Example");
    auto *messages = new RibbonMessageListView;
    messages->autoScrollToBottom = true;
    messages->setFixedHeight(500);
    layout->addWidget(messages);
    auto *actions = new QHBoxLayout;
    actions->setAlignment(Qt::AlignHCenter);
    auto *append = button("Add Message", Icon::AddCircle);
    auto *clear = button("Clear Message", Icon::DismissCircle);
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
    window.popup()->showContent(panel);
}

void dialog(RibbonWindow &window, bool triple)
{
    auto *prompt = new RibbonPopupDialog(&window);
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

void about(RibbonWindow &window)
{
    auto *popup = new RibbonWindow(&window);
    popup->setAttribute(Qt::WA_DeleteOnClose);
    popup->setWindowTitle("About");
    popup->resize(450, 320);
    auto *content = new QWidget;
    auto *layout = new QVBoxLayout(content);
    auto *logo = new QLabel;
    logo->setPixmap(QPixmap(":/RibbonUI/Widgets/icon.png").scaled(115, 115, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    layout->addWidget(logo, 0, Qt::AlignCenter);
    for (const auto &line : {QStringLiteral("RibbonUI"), QStringLiteral("© 2023 - %1 mentalfl0w").arg(QDate::currentDate().year()),
                             QStringLiteral("Version: V1.2.0")})
        layout->addWidget(new QLabel(line), 0, Qt::AlignCenter);
    popup->setView(content);
    setWidgetTheme(popup, widgetDark(&window), widgetModern(&window), widgetAccent(&window));
    popup->show();
}
}

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    QCoreApplication::setApplicationName("RibbonUI APP");
    const auto args = app.arguments();
    QSettings settings("RibbonUI", "Widgets");

    RibbonWindow window;
    window.setWindowTitle("RibbonUI APP");
    window.resize(1200, 800);
    if (auto *screen = window.screen())
        window.move(screen->availableGeometry().center() - window.rect().center());
    window.setConfirmedQuit(true);
    const QIcon icon(":/RibbonUI/Widgets/icon.png");
    window.setWindowIcon(icon);
    window.winId();
    auto *tour = new RibbonTour(&window);
    tour->setBlurEnabled(true);
    tour->setAlwaysNotAutoPopup(settings.value("skipTour", false).toBool());
    QObject::connect(tour, &RibbonTour::closed, &window, [&] {
        settings.setValue("skipTour", tour->alwaysNotAutoPopup());
    });
    auto *tabs = new RibbonTabBar;
    window.setTabBar(tabs);
    auto *test = button("Test Button 1", Icon::Alert);
    test->setCheckable(true);
    auto *custom = button("Custom colors");
    custom->setCheckable(true);
    custom->setChecked(true);
    tabs->rightToolBar()->addWidget(custom);
    tabs->rightToolBar()->addWidget(test);
    tour->addStep(tabs, "Tab Bar", "A tab bar for window, let user choose the controllers.");
    tour->addStep(test, "Tab Bar Buttons", "Tool buttons at the top of tab bar.");

    const auto addPage = [tabs](const QString &title) {
        auto *page = new RibbonTabPage;
        page->setTitle(title);
        tabs->addPage(page);
        return page;
    };
    basicPage(addPage("Basic"), custom, tour);
    inputPage(addPage("Input"));
    progressPage(addPage("Progress"));
    indicatorPage(addPage("Indicator"));
    auto *messages = new RibbonMessageBarGroup;
    window.setMessageBar(messages);
    auto *views = addPage("Views");
    addAction(group(views, "MessageListView"), "Open Message List View", &window, [&] { showMessages(window); });
    addAction(group(views, "TableView"), "Open Table View", &window, [&] { showTable(window, messages); });

    auto *others = addPage("Others");
    auto *sampleText = column(group(others, "Text"));
    for (const bool readOnly : {false, true}) {
        auto *sample = new RibbonText;
        sample->setPlainText(readOnly ? "Test Text (Read Only)" : "Test Text");
        sample->setReadOnly(readOnly);
        sample->setFixedSize(144, 26);
        sampleText->addWidget(sample);
    }
    auto *menuSection = group(others, "Menu");
    auto *menuBtn = button("Open Menu");
    menuSection->contentLayout()->addWidget(menuBtn);
    auto *testMenu = new RibbonMenu(menuBtn);
    testMenu->addAction("Test Item 1");
    testMenu->addSeparator();
    testMenu->addAction("Test Item 2");
    QObject::connect(menuBtn, &RibbonButton::clicked, testMenu, [=] {
        testMenu->popup(menuBtn->mapToGlobal(QPoint(0, menuBtn->height())));
    });
    auto *popups = column(group(others, "Popup"), 10);
    for (const QString &label : {QStringLiteral("Open Popup"),
                                 QStringLiteral("Open Popup Dialog (Double Choices)"),
                                 QStringLiteral("Open Popup Dialog (Triple Choices)")}) {
        auto *open = button(label, Icon::Open);
        popups->addWidget(open, 0, Qt::AlignLeft);
        QObject::connect(open, &RibbonButton::clicked, &window, [&window, label] {
            if (label == "Open Popup") {
                auto *blank = new QWidget;
                blank->setFixedSize(200, 200);
                window.popup()->showContent(blank);
            } else {
                dialog(window, label.contains("Triple"));
            }
        });
    }
    auto *notifications = column(group(others, "MessageBar"), 10);
    auto *generate = button("Generate One Message", Icon::Add);
    auto *clear = button("Clear All Messages", Icon::DismissCircle);
    notifications->addWidget(generate, 0, Qt::AlignLeft);
    notifications->addWidget(clear, 0, Qt::AlignLeft);
    QObject::connect(generate, &RibbonButton::clicked, messages, [messages] {
        auto *random = QRandomGenerator::global();
        const auto type = static_cast<RibbonMessageBar::Type>(random->bounded(6));
        messages->showMessage(type, QStringLiteral("test%1").arg(random->bounded(6)));
    });
    QObject::connect(clear, &RibbonButton::clicked, messages, &RibbonMessageBarGroup::clearMessages);
    const auto site = QUrl("https://github.com/mentalfl0w/RibbonUI");
    messages->showMessage(RibbonMessageBar::Info, "Info (default) MessageBar.");
    messages->showMessage(RibbonMessageBar::Warning, "Warning defaults to multiline.", "Yes", "No", site, "Visit our website.");
    messages->showMessage(RibbonMessageBar::Warning, "Warning MessageBar content.", "Action", {}, site, "Visit our website.", true);
    messages->showMessage(RibbonMessageBar::SevereWarning, "SevereWarning MessageBar with action buttons which defaults to multiline.", "Yes", "No", site, "Visit our website.");
    messages->showMessage(RibbonMessageBar::Blocked, "Blocked MessageBar - single line, with dismiss button and truncated text.");
    messages->showMessage(RibbonMessageBar::Success, "Success MessageBar with single line and action buttons.", "Yes", "No", site, "Visit our website.");
    messages->showMessage(RibbonMessageBar::Error, "Error MessageBar with single line, with dismiss button.",
                          {}, {}, QUrl("https://github.com/mentalfl0w/RibbonUI"), "Visit our website.");

    auto *paper = paperView();
    window.setView(paper);
    auto *status = new RibbonBottomBar;
    window.setBottomBar(status);
    auto *zoom = slider(70, 80);
    zoom->setShowFilledColor(false);
    status->rightContent()->addWidget(zoom);
    status->rightContent()->addWidget(button("Test Button 3", Icon::Airplane, false));
    status->rightContent()->addWidget(button("Test Button 4", Icon::NoIcon, false));
    status->leftContent()->addWidget(button("Test Button 5", Icon::AccessTime, false));
    status->leftContent()->addWidget(button("Test Button 6", Icon::NoIcon, false));
    status->leftContent()->addWidget(button({}, Icon::StoreMicrosoft, false));
    auto updatePage = [&] { paper->setPageWidth(window.width() * zoom->value() / 100); };
    QObject::connect(zoom, &RibbonSlider::valueChanged, paper, updatePage);
    QObject::connect(window.windowHandle(), &QWindow::widthChanged, paper, updatePage);
    updatePage();
    tour->addStep(status, "Bottom Bar", "A bottom bar for window.");

    auto *aboutButton = button({}, Icon::Info, false);
    auto *tourButton = button({}, Icon::Map, false);
    auto *menuButton = button({}, Icon::ChevronDown, false);
    auto *apps = button({}, Icon::Apps, false);
    apps->setEnabled(false);
    for (auto *control : {aboutButton, tourButton, menuButton, apps})
        control->setFixedSize(28, 26);
    window.titleBar()->rightContent()->addWidget(aboutButton);
    window.titleBar()->rightContent()->addWidget(tourButton);
    window.titleBar()->leftContent()->addWidget(menuButton);
    window.titleBar()->leftContent()->addWidget(apps);
    auto *titleMenu = new RibbonMenu(menuButton);
    titleMenu->addAction("Test Long Text Test Long Text Test Long Text")->setCheckable(true);
    titleMenu->addSeparator();
    titleMenu->addAction("Test Item 1")->setEnabled(false);
    auto *subMenu = new RibbonMenu(titleMenu);
    subMenu->setTitle("Sub Menu");
    subMenu->addAction("Test Item 2");
    subMenu->addAction("Test Item 3");
    titleMenu->addMenu(subMenu);
    QObject::connect(menuButton, &RibbonButton::clicked, titleMenu, [=] {
        titleMenu->popup(menuButton->mapToGlobal(QPoint(0, menuButton->height())));
    });
    QObject::connect(aboutButton, &RibbonButton::clicked, &window, [&] { about(window); });
    QObject::connect(tourButton, &RibbonButton::clicked, tour, &RibbonTour::open);

    auto *backstage = new RibbonBackStageView(&window);
    backstage->setBlurEnabled(true);
    auto addBackstage = [backstage](const QString &name, Icon icon, RibbonBackStageView::MenuItemLocation location, QWidget *content) {
        auto *item = new RibbonBackStageMenuItem;
        item->setText(name);
        item->setIcon(widgetIcon(codepoint(icon), 16, widgetPalette(backstage).ink));
        backstage->addItem(item, content, location);
        return item;
    };
    for (const auto &item : {qMakePair(QStringLiteral("Home"), Icon::Home),
                             qMakePair(QStringLiteral("File"), Icon::Document),
                             qMakePair(QStringLiteral("Search"), Icon::Search)}) {
        auto *content = new RibbonBackStagePage;
        content->setPageName(item.first);
        content->contentLayout()->addWidget(new QLabel(item.first), 0, Qt::AlignCenter);
        addBackstage(item.first, item.second, item.second == Icon::Search ? RibbonBackStageView::Body : RibbonBackStageView::Head, content);
    }
    auto *account = addBackstage("Account", Icon::PersonAccounts, RibbonBackStageView::Tail, nullptr);
    account->setClickOnly(true);
    auto *aboutItem = addBackstage("About", Icon::Info, RibbonBackStageView::Tail, nullptr);
    aboutItem->setClickOnly(true);
    QObject::connect(aboutItem, &RibbonBackStageMenuItem::clicked, &window, [&] { about(window); });
    auto *settingsPage = new RibbonBackStagePage;
    settingsPage->setPageName("Settings");
    auto *center = new RibbonThemeCenter;
    settingsPage->contentLayout()->addWidget(center);
    settingsPage->contentLayout()->addStretch();
    addBackstage("Settings", Icon::Settings, RibbonBackStageView::Tail, settingsPage);
    QObject::connect(tabs, &RibbonTabBar::settingsBtnClicked, backstage, &RibbonBackStageView::open);
    window.setProperty("ribbonNeutralBorder", !settings.value("matchBorder", true).toBool());
    setWidgetTheme(&window, false, args.contains("--modern"), QColor(settings.value("accent").toString()));
    QObject::connect(center, &RibbonThemeCenter::configurationChanged, &window, [&] {
        const auto accent = widgetAccent(&window);
        settings.setValue("accent", accent.isValid() ? accent.name() : QString());
        settings.setValue("matchBorder", !window.property("ribbonNeutralBorder").toBool());
    });

    RibbonSplashScreen splash;
    auto *splashContent = new RibbonSplashScreenContent;
    splashContent->setTitleText("Example App");
    splashContent->setSubTitleText("A example for users to use RibbonUI.");
    splash.setContentWidget(splashContent);
    splash.releaseContentOnFinish = true;
    QObject::connect(&splash, &RibbonSplashScreen::finished, &window, [&] {
        window.activateWindow();
        if (!args.contains("--no-tour") && !settings.value("skipTour", false).toBool())
            QTimer::singleShot(0, tour, &RibbonTour::open);
    });
    splash.start(&window);
    return app.exec();
}
