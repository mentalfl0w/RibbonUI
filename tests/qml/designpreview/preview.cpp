#include <QDir>
#include <QFile>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QTest>
#include <memory>

namespace {
QQuickItem *findVisualItem(QQuickItem *item, const QString &name)
{
    if (item->objectName() == name)
        return item;
    for (auto *child : item->childItems())
        if (auto *match = findVisualItem(child, name))
            return match;
    return nullptr;
}

bool hasVisibleText(QQuickItem *item, const QString &label)
{
    if (!item->isVisible())
        return false;
    if (item->property("text").toString() == label)
        return true;
    for (auto *child : item->childItems())
        if (hasVisibleText(child, label))
            return true;
    return false;
}

int verifyGallery(QQmlApplicationEngine &engine, const QDir &scenes)
{
    engine.load(QUrl::fromLocalFile(scenes.filePath(QStringLiteral("RibbonGalleryPreview.qml"))));
    if (engine.rootObjects().isEmpty())
        return 9;
    auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().constFirst());
    if (!window)
        return 10;
    auto *root = window->contentItem();
    auto *tabs = findVisualItem(root, QStringLiteral("galleryTabs"));
    if (!tabs || !QTest::qWaitFor([tabs] { return tabs->property("count").toInt() == 6; }, 1500))
        return 11;

    const auto item = [root](const char *name) {
        return findVisualItem(root, QString::fromLatin1(name));
    };
    const auto page = [&](int index, const char *name) -> QQuickItem * {
        if (!QMetaObject::invokeMethod(tabs, "setPage", Q_ARG(QVariant, QVariant(index))))
            return nullptr;
        return QTest::qWaitFor([&] { return item(name) != nullptr; }, 1500) ? item(name) : nullptr;
    };
    const auto click = [](QQuickItem *button) {
        return button && QMetaObject::invokeMethod(button, "clicked");
    };

    auto *basic = page(0, "galleryBasicSlider");
    if (!basic || !basic->setProperty("value", 55) || basic->property("value").toInt() != 55)
        return 12;

    auto *input = page(1, "galleryInput");
    if (!input || !input->setProperty("text", QStringLiteral("RibbonUI"))
        || input->property("text").toString() != QStringLiteral("RibbonUI"))
        return 13;

    auto *pickerPopup = window->findChild<QObject *>(QStringLiteral("galleryViewPopup"));
    const auto openPicker = [&](const char *command, const char *picker) {
        return pickerPopup && click(item(command))
            && QTest::qWaitFor([&] { return item(picker) != nullptr; }, 1500);
    };
    const auto closePicker = [&] {
        QMetaObject::invokeMethod(pickerPopup, "close");
        return QTest::qWaitFor([&] { return !pickerPopup->property("visible").toBool(); }, 1500);
    };
    if (!openPicker("galleryOpenSwatches", "gallerySwatchPicker") || !closePicker())
        return 28;
    if (!openPicker("galleryOpenColor", "galleryColorPicker")
        || !click(item("moreColors"))
        || !item("galleryColorPicker")->property("expanded").toBool() || !closePicker())
        return 29;
    if (!openPicker("galleryOpenDate", "galleryDatePicker") || !click(item("calendarButton")))
        return 30;
    auto *calendar = item("galleryDatePicker")->findChild<QObject *>(QStringLiteral("calendarPopup"));
    if (!calendar || !calendar->property("visible").toBool() || !QMetaObject::invokeMethod(calendar, "close")
        || !closePicker())
        return 31;

    auto *slider = page(2, "galleryProgressSlider");
    if (!slider || !QTest::qWaitFor([&] {
        return item("galleryProgressBar") && item("galleryProgressRing");
    }, 1500) || !slider->setProperty("value", 75) || !QTest::qWaitFor([&] {
        return item("galleryProgressBar")->property("value").toDouble() == .75
            && item("galleryProgressRing")->property("value").toDouble() == .75;
    }, 1500))
        return 14;

    auto *pagination = page(3, "galleryPagination");
    if (!pagination || !pagination->setProperty("currentIndex", 2)
        || pagination->property("currentIndex").toInt() != 2)
        return 15;

    auto *openTable = page(4, "galleryOpenTable");
    if (!click(openTable) || !QTest::qWaitFor([&] { return item("galleryTable"); }, 1500)
        || !click(item("galleryAddTableRow")))
        return 16;
    auto *popup = window->findChild<QObject *>(QStringLiteral("galleryViewPopup"));
    if (!popup || !QMetaObject::invokeMethod(popup, "close"))
        return 17;
    QTest::qWait(220);
    if (!click(item("galleryOpenMessages"))
        || !QTest::qWaitFor([&] { return item("galleryMessages"); }, 1500))
        return 18;
    QMetaObject::invokeMethod(popup, "close");
    QTest::qWait(220);

    auto *generate = page(5, "galleryGenerateMessage");
    auto *notices = item("galleryNotices");
    if (!notices)
        return 19;
    const auto messageCount = [notices] {
        auto *model = notices->property("messageModel").value<QObject *>();
        return model ? model->property("count").toInt() : -1;
    };
    if (!click(generate) || messageCount() != 1 || !click(item("galleryClearMessages"))
        || messageCount() != 0)
        return 20;
    if (!click(item("galleryOpenMenu")) || !QTest::qWaitFor([root] {
        return hasVisibleText(root, QStringLiteral("Test Item 2"));
    }, 1500))
        return 21;
    QTest::keyClick(window, Qt::Key_Escape);
    if (!click(item("galleryOpenDialog")) || !QTest::qWaitFor([root] {
        return hasVisibleText(root, QStringLiteral("Neutral"));
    }, 1500))
        return 22;
    return 0;
}

bool fitsBelowRibbon(QQuickItem *tabBar, QQuickItem *notice)
{
    const qreal margin = tabBar->property("modernMargin").toReal();
    return qAbs(notice->y() - (tabBar->y() + tabBar->height() - margin)) < 1
        && qAbs(notice->x() - margin) < 1;
}
}

int main(int argc, char **argv)
{
    QGuiApplication app(argc, argv);
    if (argc != 3)
        return 1;
    QQuickView view;
    view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    const char *importVersions[] = {" 1.0", " 1.1", " 1.3"};
#else
    const char *importVersions[] = {"", " 1.0", " 1.1", " 1.3"};
#endif
    for (const auto *version : importVersions) {
        QQmlComponent component(view.engine());
        component.setData(QByteArray("import QtQuick 2.15\nimport RibbonUI") + version
                              + "\nRibbonButton { text: RibbonUI.version; iconSource: RibbonIcons.Save }",
                          QUrl());
        std::unique_ptr<QObject> instance(component.create());
        if (!instance || instance->property("text").toString().isEmpty()) {
            qCritical().noquote() << "Failed to load import RibbonUI" + QByteArray(version)
                                  << component.errorString();
            return 26;
        }
    }
    if (!QFile::exists(QStringLiteral(":/qt/qml/RibbonUI/resources/imgs/icon.png")))
        return 27;
    const QDir scenes(QString::fromLocal8Bit(argv[2]));
    view.setSource(QUrl::fromLocalFile(scenes.filePath(QStringLiteral("RibbonButtonPreview.ui.qml"))));
    if (view.status() != QQuickView::Ready)
        return 1;
    view.show();
    auto *button = view.rootObject()->findChild<QQuickItem *>(QStringLiteral("previewButton"));
    if (!button || button->width() <= 0 || button->property("text").toString() != QStringLiteral("Save"))
        return 2;
    QTest::mouseClick(&view, Qt::LeftButton, Qt::NoModifier,
                     button->mapToScene({button->width() / 2, button->height() / 2}).toPoint());
    if (!button->property("checked").toBool())
        return 3;

    view.setSource(QUrl::fromLocalFile(scenes.filePath(QStringLiteral("RibbonWithNotificationPreview.ui.qml"))));
    if (view.status() != QQuickView::Ready)
        return 4;
    auto *root = view.rootObject();
    auto *tabBar = root->findChild<QQuickItem *>(QStringLiteral("previewTabBar"));
    auto *notice = root->findChild<QQuickItem *>(QStringLiteral("previewNotice"));
    if (!tabBar || !notice || tabBar->property("count").toInt() != 2
        || !notice->isVisible() || notice->height() <= 0 || !fitsBelowRibbon(tabBar, notice)
        || qAbs(tabBar->property("notificationHeight").toReal() - notice->height()) >= 1)
        return 5;
    if (!QTest::qWaitFor([root] {
        auto *command = findVisualItem(root, QStringLiteral("previewRibbonCommand"));
        return command && command->isVisible() && command->width() > 0;
    }, 1500))
        return 5;
    const QPointF initialNotice = notice->position();
    root->setProperty("ribbonFolded", true);
    QTest::qWait(300);
    if (!fitsBelowRibbon(tabBar, notice) || notice->x() != 0 || notice->y() >= initialNotice.y())
        return 6;
    root->setProperty("notificationVisible", false);
    if (notice->isVisible() || tabBar->property("notificationHeight").toReal() != 0)
        return 7;
    root->setProperty("ribbonFolded", false);
    root->setProperty("notificationVisible", true);
    QTest::qWait(300);
    if (!notice->isVisible() || !fitsBelowRibbon(tabBar, notice))
        return 8;

#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    view.setSource(QUrl::fromLocalFile(scenes.filePath(QStringLiteral("RibbonWindowPreview.ui.qml"))));
    if (view.status() != QQuickView::Ready)
        return 23;
    auto *previewWindow = qobject_cast<QQuickWindow *>(
        view.rootObject()->property("previewWindow").value<QObject *>());
    if (!previewWindow || previewWindow->isVisible()
        || !hasVisibleText(view.rootObject(), QStringLiteral("Inside RibbonWindow")))
        return 24;

    const struct {
        const char *page;
        const char *label;
    } canvasPages[] = {
        {"Basic", "Slider"}, {"Input", "Line Edit"}, {"Progress", "ProgressBar"},
        {"Indicator", "PageIndicator"}, {"Views", "Open Table View"}, {"Others", "Generate One Message"}
    };
    for (const auto &page : canvasPages) {
        const auto file = QStringLiteral("Ribbon%1Preview.ui.qml").arg(QString::fromLatin1(page.page));
        view.setSource(QUrl::fromLocalFile(scenes.filePath(file)));
        if (view.status() != QQuickView::Ready || !QTest::qWaitFor([&] {
            return hasVisibleText(view.rootObject(), QString::fromLatin1(page.label));
        }, 1500)) {
            qCritical("The Qt 5 design form for %s did not show %s", page.page, page.label);
            return 25;
        }
    }
#endif
    view.close();

    QQmlApplicationEngine engine;
    engine.addImportPath(QString::fromLocal8Bit(argv[1]));
    const int result = verifyGallery(engine, scenes);
    if (result)
        qCritical("The six-page QML preview failed at check %d", result);
    return result;
}
