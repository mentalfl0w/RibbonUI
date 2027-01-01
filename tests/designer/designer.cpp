#include <QApplication>
#include <QAbstractButton>
#include <QComboBox>
#include <QLineEdit>
#include <QSlider>
#include <QSpinBox>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QPluginLoader>
#include <QWidget>
#include <QXmlStreamReader>
#include <QtDesigner/QDesignerContainerExtension>
#include <QtDesigner/QDesignerFormEditorInterface>
#include <QtDesigner/QExtensionManager>
#include <QtUiPlugin/QDesignerCustomWidgetCollectionInterface>
#include <QtUiTools/QUiLoader>

#include <memory>

namespace {
class Editor final : public QDesignerFormEditorInterface
{
public:
    Editor() { setExtensionManager(new QExtensionManager(this)); }
};
}

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    if (argc != 3)
        return 1;
    QPluginLoader plugin(QString::fromLocal8Bit(argv[1]));
    auto *collection = qobject_cast<QDesignerCustomWidgetCollectionInterface *>(plugin.instance());
    if (!collection) {
        qCritical() << plugin.errorString();
        return 2;
    }

    Editor editor;
    QHash<QString, QDesignerCustomWidgetInterface *> entries;
    for (auto *entry : collection->customWidgets()) {
        entry->initialize(&editor);
        std::unique_ptr<QWidget> widget(entry->createWidget(nullptr));
        QXmlStreamReader schema(entry->domXml());
        while (!schema.atEnd())
            schema.readNext();
        if (!entry->isInitialized() || !widget || schema.hasError()
            || entry->name() != QString::fromLatin1(widget->metaObject()->className())
            || entries.contains(entry->name())) {
            qCritical() << entry->name() << schema.errorString();
            return 3;
        }
        entries.insert(entry->name(), entry);
    }

    auto create = [&](const char *name) -> QWidget * {
        auto *entry = entries.value(QStringLiteral("RibbonUIWidget::") + QString::fromLatin1(name));
        return entry ? entry->createWidget(nullptr) : nullptr;
    };
    std::unique_ptr<QWidget> ribbon(create("RibbonTabBar"));
    auto *tab = create("RibbonTabPage");
    auto *group = create("RibbonTabGroup");
    auto *button = create("RibbonButton");
    auto *extensions = editor.extensionManager();
    auto *tabs = qt_extension<QDesignerContainerExtension *>(extensions, ribbon.get());
    auto *groups = qt_extension<QDesignerContainerExtension *>(extensions, tab);
    auto *commands = qt_extension<QDesignerContainerExtension *>(extensions, group);
    if (!tabs || !groups || !commands || !button)
        return 4;
    tabs->addWidget(tab);
    groups->addWidget(group);
    commands->addWidget(button);
    auto *second = create("RibbonTabPage");
    tabs->insertWidget(0, second);
    if (tabs->count() != 2 || tabs->widget(1) != tab || tabs->currentIndex() != 1
        || groups->widget(0) != group || commands->widget(0) != button)
        return 5;
    tabs->remove(0);
    if (tabs->currentIndex() != 0 || tabs->count() != 1 || tabs->widget(0) != tab || second->parent())
        return 6;
    delete second;

    // Exercise the same dynamic plugin discovery and .ui loader used for previews.
    QUiLoader loader;
    loader.addPluginPath(QFileInfo(QString::fromLocal8Bit(argv[1])).absolutePath());
    if (!loader.availableWidgets().contains(QStringLiteral("RibbonUIWidget::RibbonButton")))
        return 7;
    QFile file(QString::fromLocal8Bit(argv[2]));
    if (!file.open(QIODevice::ReadOnly))
        return 8;
    std::unique_ptr<QWidget> form(loader.load(&file));
    if (!form) {
        qCritical() << loader.errorString();
        return 9;
    }
    auto *galleryTabs = form->findChild<QWidget *>(QStringLiteral("ribbon"));
    if (!galleryTabs)
        return 10;
    form->show();
    const QStringList names = {"basic", "input", "progress", "indicator", "views", "others"};
    for (int index = 0; index < names.size(); ++index) {
        const auto *tab = form->findChild<QWidget *>(names.at(index));
        if (!tab || tab->property("section").toInt() != index + 1
            || !galleryTabs->setProperty("currentIndex", index)
            || galleryTabs->property("currentIndex").toInt() != index) {
            qCritical() << "Cannot open gallery page" << names.at(index);
            return 11;
        }
    }

    auto findWidget = [](QWidget *page, const char *type) -> QWidget * {
        for (auto *widget : page->findChildren<QWidget *>()) {
            if (widget->inherits(type))
                return widget;
        }
        return nullptr;
    };
    auto *basic = form->findChild<QWidget *>("basic");
    auto *toggle = qobject_cast<QAbstractButton *>(findWidget(basic, "RibbonUIWidget::RibbonSwitchButton"));
    if (!toggle)
        return 12;
    const bool checked = toggle->isChecked();
    toggle->click();
    if (toggle->isChecked() == checked)
        return 13;

    auto *input = form->findChild<QWidget *>("input");
    auto *line = qobject_cast<QLineEdit *>(findWidget(input, "RibbonUIWidget::RibbonLineEdit"));
    auto *combo = qobject_cast<QComboBox *>(findWidget(input, "RibbonUIWidget::RibbonComboBox"));
    auto *spin = qobject_cast<QSpinBox *>(findWidget(input, "RibbonUIWidget::RibbonSpinBox"));
    if (!line || !combo || combo->count() < 2 || !spin)
        return 14;
    line->setText("Preview");
    combo->setCurrentIndex(1);
    spin->stepUp();
    if (line->text() != "Preview" || combo->currentIndex() != 1 || spin->value() != 1)
        return 15;

    auto *progress = form->findChild<QWidget *>("progress");
    auto *slider = progress->findChild<QSlider *>();
    auto *bar = findWidget(progress, "RibbonUIWidget::RibbonProgressBar");
    auto *ring = findWidget(progress, "RibbonUIWidget::RibbonProgressRing");
    if (!slider || !bar || !ring)
        return 16;
    slider->setValue(75);
    if (bar->property("value").toDouble() != .75 || ring->property("value").toDouble() != .75)
        return 17;

    auto *indicator = form->findChild<QWidget *>("indicator");
    auto *paging = findWidget(indicator, "RibbonUIWidget::RibbonPageIndicator");
    if (!paging || !paging->setProperty("currentIndex", 2) || paging->property("currentIndex").toInt() != 2
        || !findWidget(indicator, "RibbonUIWidget::RibbonBusyRing")
        || !findWidget(indicator, "RibbonUIWidget::RibbonBusyBar"))
        return 18;

    auto click = [](QWidget *page, const QString &caption) {
        for (auto *button : page->findChildren<QAbstractButton *>()) {
            if (button->text() == caption) {
                button->click();
                return true;
            }
        }
        return false;
    };
    auto *views = form->findChild<QWidget *>("views");
    galleryTabs->setProperty("currentIndex", 4);
    if (!click(views, "Open Table View") || !findWidget(form.get(), "RibbonUIWidget::RibbonTableView")
        || !click(views, "Open Message List View")
        || !findWidget(form.get(), "RibbonUIWidget::RibbonMessageListView"))
        return 19;

    auto *others = form->findChild<QWidget *>("others");
    galleryTabs->setProperty("currentIndex", 5);
    auto *notifications = form->findChild<QWidget *>("galleryNotifications");
    if (!notifications || !click(others, "Generate One Message")
        || !findWidget(notifications, "RibbonUIWidget::RibbonMessageBar")
        || !click(others, "Clear All Messages"))
        return 20;
    QApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    if (findWidget(notifications, "RibbonUIWidget::RibbonMessageBar")
        || !click(others, "Open Popup Dialog (Triple Choices)")
        || !findWidget(form.get(), "RibbonUIWidget::RibbonPopupDialog"))
        return 21;
    return 0;
}
