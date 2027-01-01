#include "../packagecheck.h"
#include "gallery.h"

#include <QApplication>
#include <QDesktopServices>
#include <QSettings>
#include <QScreen>
#include <QWindow>
#include <QDate>
#include <QTimer>

using namespace RibbonUIWidget;
using namespace RibbonWidgetGallery;

namespace {
RibbonPaperView *paperView()
{
    auto *paper = new RibbonPaperView;
    paper->setPageHeight(730);
    auto *layout = paper->pageLayout();
    layout->setContentsMargins(0, 80, 0, 50);
    layout->setSpacing(26);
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
    layout->addSpacing(9);
    auto *mark = new QLabel;
    mark->setPixmap(QPixmap(":/RibbonUI/Widgets/icon.png").scaled(300, 300, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    mark->setGraphicsEffect(new RibbonShadow(mark));
    layout->addWidget(mark, 0, Qt::AlignHCenter);
    layout->addSpacing(12);
    text("A Lightweight, minimalist and \nelegant Qt component library.", 30);
    text("Author: mentalfl0w", 25);
    text("Email: mentalflow@ourdocs.cn", 25);
    text("Current Version: V" RIBBONUI_APP_VERSION, 20);
    return paper;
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
                             QStringLiteral("Version: V" RIBBONUI_APP_VERSION)})
        layout->addWidget(new QLabel(line), 0, Qt::AlignCenter);
    popup->setView(content);
    setWidgetTheme(popup, widgetDark(&window), widgetModern(&window), widgetAccent(&window));
    popup->show();
}
}

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    app.setApplicationVersion(QStringLiteral(RIBBONUI_APP_VERSION));
    QCoreApplication::setApplicationName("RibbonUI APP");
    startPackageCheck(app);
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
    window.windowHandle()->setObjectName(QStringLiteral("ribbonMainWindow"));
    auto *tour = new RibbonTour(&window);
    tour->setBlurEnabled(true);
    tour->setAlwaysNotAutoPopup(settings.value("skipTour", false).toBool());
    QObject::connect(tour, &RibbonTour::closed, &window, [&] {
        settings.setValue("skipTour", tour->alwaysNotAutoPopup());
    });
    auto *tabs = new RibbonTabBar;
    window.setTabBar(tabs);
    auto *test = button("Test Button 1", RibbonUICore::Icon::Alert);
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
    viewsPage(addPage("Views"));
    othersPage(addPage("Others"));
    const auto site = QUrl("https://github.com/mentalfl0w/RibbonUI");
    messages->showMessage(RibbonMessageBar::Info, "Info (default) MessageBar.");
    messages->showMessage(RibbonMessageBar::Warning, "Warning defaults to multiline. Lorem ipsum dolor sit amet, consectetur adipiscing elit. Morbi luctus, purus a lobortis tristique, odio augue pharetra metus, ac placerat nunc mi nec dui. Vestibulum aliquam et nunc semper scelerisque. Curabitur vitae orci nec quam condimentum porttitor et sed lacus. Vivamus ac efficitur leo. Cras faucibus mauris libero, ac placerat erat euismod et. Donec pulvinar commodo odio sit amet faucibus. In hac habitasse platea dictumst. Duis eu ante commodo, condimentum nibh pellentesque, laoreet enim. Fusce massa lorem, ultrices eu mi a, fermentum suscipit magna. Integer porta purus pulvinar, hendrerit felis eget, condimentum mauris.Visit our website.", "Yes", "No", site, "Visit our website.");
    messages->showMessage(RibbonMessageBar::Warning, "Warning MessageBar content.", "Action", {}, site, "Visit our website.", true);
    messages->showMessage(RibbonMessageBar::SevereWarning, "SevereWarning MessageBar with action buttons which defaults to multiline.", "Yes", "No", site, "Visit our website.");
    messages->showMessage(RibbonMessageBar::Blocked, "Blocked MessageBar - single line, with dismiss button and truncated text. Truncation is not available if you use action buttons or multiline and should be used sparingly. Lorem ipsum dolor sit amet, consectetur adipiscing elit. Morbi luctus, purus a lobortis tristique, odio augue pharetra metus, ac placerat nunc mi nec dui. Vestibulum aliquam et nunc semper scelerisque. Curabitur vitae orci nec quam condimentum porttitor et sed lacus. Vivamus ac efficitur leo. Cras faucibus mauris libero, ac placerat erat euismod et. Donec pulvinar commodo odio sit amet faucibus. In hac habitasse platea dictumst. Duis eu ante commodo, condimentum nibh pellentesque, laoreet enim. Fusce massa lorem, ultrices eu mi a, fermentum suscipit magna. Integer porta purus pulvinar, hendrerit felis eget, condimentum mauris.");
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
    status->rightContent()->addWidget(button("Test Button 3", RibbonUICore::Icon::Airplane, false));
    status->rightContent()->addWidget(button("Test Button 4", RibbonUICore::Icon::NoIcon, false));
    status->leftContent()->addWidget(button("Test Button 5", RibbonUICore::Icon::AccessTime, false));
    status->leftContent()->addWidget(button("Test Button 6", RibbonUICore::Icon::NoIcon, false));
    status->leftContent()->addWidget(button({}, RibbonUICore::Icon::StoreMicrosoft, false));
    auto updatePage = [&] { paper->setPageWidth(window.width() * zoom->value() / 100); };
    QObject::connect(zoom, &RibbonSlider::valueChanged, paper, updatePage);
    QObject::connect(window.windowHandle(), &QWindow::widthChanged, paper, updatePage);
    updatePage();
    tour->addStep(status, "Bottom Bar", "A bottom bar for window.");

    auto *aboutButton = button({}, RibbonUICore::Icon::Info, false);
    auto *tourButton = button({}, RibbonUICore::Icon::Map, false);
    auto *menuButton = button({}, RibbonUICore::Icon::ChevronDown, false);
    auto *apps = button({}, RibbonUICore::Icon::Apps, false);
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
    auto addBackstage = [backstage](const QString &name, RibbonUICore::Icon icon, RibbonBackStageView::MenuItemLocation location, QWidget *content) {
        auto *item = new RibbonBackStageMenuItem;
        item->setText(name);
        item->setIcon(widgetIcon(RibbonUICore::codepoint(icon), 16, widgetPalette(backstage).ink));
        backstage->addItem(item, content, location);
        return item;
    };
    for (const auto &item : {qMakePair(QStringLiteral("Home"), RibbonUICore::Icon::Home),
                             qMakePair(QStringLiteral("File"), RibbonUICore::Icon::Document),
                             qMakePair(QStringLiteral("Search"), RibbonUICore::Icon::Search)}) {
        auto *content = new RibbonBackStagePage;
        content->setPageName(item.first);
        content->contentLayout()->addWidget(new QLabel(item.first), 0, Qt::AlignCenter);
        addBackstage(item.first, item.second, item.second == RibbonUICore::Icon::Search ? RibbonBackStageView::Body : RibbonBackStageView::Head, content);
    }
    auto *account = addBackstage("Account", RibbonUICore::Icon::PersonAccounts, RibbonBackStageView::Tail, nullptr);
    account->setClickOnly(true);
    auto *aboutItem = addBackstage("About", RibbonUICore::Icon::Info, RibbonBackStageView::Tail, nullptr);
    aboutItem->setClickOnly(true);
    QObject::connect(aboutItem, &RibbonBackStageMenuItem::clicked, &window, [&] { about(window); });
    auto *settingsPage = new RibbonBackStagePage;
    settingsPage->setPageName("Settings");
    auto *center = new RibbonThemeCenter;
    settingsPage->contentLayout()->addWidget(center);
    settingsPage->contentLayout()->addStretch();
    addBackstage("Settings", RibbonUICore::Icon::Settings, RibbonBackStageView::Tail, settingsPage);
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
