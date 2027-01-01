#include "gallerypage.h"
#include <RibbonUIWidget/ribbonwidgets.h>

#include <QSet>
#include <QtDesigner/QDesignerContainerExtension>
#include <QtDesigner/QDesignerFormEditorInterface>
#include <QtDesigner/QExtensionFactory>
#include <QtDesigner/QExtensionManager>
#include <QtUiPlugin/QDesignerCustomWidgetCollectionInterface>
#include <QtUiPlugin/QDesignerCustomWidgetInterface>

namespace {

using namespace RibbonUIWidget;

class ContainerExtension final : public QObject, public QDesignerContainerExtension
{
    Q_OBJECT
    Q_INTERFACES(QDesignerContainerExtension)
public:
    ContainerExtension(QWidget *widget, QObject *parent)
        : QObject(parent), bar(qobject_cast<RibbonTabBar *>(widget)),
          page(qobject_cast<RibbonTabPage *>(widget)), group(qobject_cast<RibbonTabGroup *>(widget))
    {}

    int count() const override
    {
        if (bar)
            return bar->count();
        return page ? page->count() : group->contentLayout()->count();
    }

    QWidget *widget(int index) const override
    {
        if (bar)
            return bar->page(index);
        if (page)
            return page->getItem(index);
        auto *item = group->contentLayout()->itemAt(index);
        return item ? item->widget() : nullptr;
    }

    int currentIndex() const override { return bar ? bar->currentIndex() : -1; }
    void setCurrentIndex(int index) override
    {
        if (bar)
            bar->setPage(index);
    }

    bool canAddWidget() const override { return true; }
    void addWidget(QWidget *child) override { insertWidget(count(), child); }
    void insertWidget(int index, QWidget *child) override
    {
        if (bar)
            bar->insertPage(index, qobject_cast<RibbonTabPage *>(child));
        else if (page)
            page->insertGroup(index, child);
        else
            group->contentLayout()->insertWidget(index, child);
    }

    bool canRemove(int index) const override { return widget(index) != nullptr; }
    void remove(int index) override
    {
        if (bar) {
            bar->takePage(index);
        } else if (page) {
            page->takeGroup(index);
        } else if (auto *child = widget(index)) {
            group->contentLayout()->removeWidget(child);
            child->hide();
            child->setParent(nullptr);
        }
    }

private:
    RibbonTabBar *bar;
    RibbonTabPage *page;
    RibbonTabGroup *group;
};

class ContainerFactory final : public QExtensionFactory
{
public:
    using QExtensionFactory::QExtensionFactory;

protected:
    QObject *createExtension(QObject *object, const QString &id, QObject *parent) const override
    {
        if (id == Q_TYPEID(QDesignerContainerExtension)
            && (qobject_cast<RibbonTabBar *>(object)
                || (qobject_cast<RibbonTabPage *>(object) && !qobject_cast<RibbonGalleryPage *>(object))
                || qobject_cast<RibbonTabGroup *>(object))) {
            return new ContainerExtension(static_cast<QWidget *>(object), parent);
        }
        return nullptr;
    }
};

class WidgetEntry final : public QObject, public QDesignerCustomWidgetInterface
{
    Q_OBJECT
    Q_INTERFACES(QDesignerCustomWidgetInterface)
public:
    using Creator = QWidget *(*)(QWidget *);

    WidgetEntry(const QMetaObject &meta, QString category, Creator creator, QObject *parent,
                QString defaults, QString addMethod)
        : QObject(parent), typeName(QString::fromLatin1(meta.className())), section(std::move(category)),
          create(creator), properties(std::move(defaults)), addPageMethod(std::move(addMethod))
    {}

    QString name() const override { return typeName; }
    QString group() const override { return QStringLiteral("RibbonUIWidget / ") + section; }
    QString includeFile() const override { return QStringLiteral("RibbonUIWidget/ribbonwidgets.h"); }
    QString toolTip() const override { return typeName.section(QStringLiteral("::"), -1); }
    QString whatsThis() const override { return toolTip(); }
    QIcon icon() const override { return {}; }
    bool isContainer() const override { return !addPageMethod.isEmpty(); }
    bool isInitialized() const override { return initialized; }
    void initialize(QDesignerFormEditorInterface *editor) override;
    QWidget *createWidget(QWidget *parent) override { return create(parent); }

    QString domXml() const override
    {
        QString objectName = toolTip();
        objectName[0] = objectName[0].toLower();
        const QString container = isContainer()
            ? QStringLiteral("<customwidgets><customwidget><class>%1</class><addpagemethod>%2"
                             "</addpagemethod></customwidget></customwidgets>").arg(typeName, addPageMethod)
            : QString();
        return QStringLiteral("<ui language=\"c++\"><widget class=\"%1\" name=\"%2\">%3"
                              "</widget>%4</ui>").arg(typeName, objectName, properties, container);
    }

private:
    QString typeName;
    QString section;
    Creator create;
    QString properties;
    QString addPageMethod;
    bool initialized = false;
};

class DesignerPlugin final : public QObject, public QDesignerCustomWidgetCollectionInterface
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID "org.qt-project.Qt.QDesignerCustomWidgetCollectionInterface")
    Q_INTERFACES(QDesignerCustomWidgetCollectionInterface)
public:
    DesignerPlugin()
    {
        add<RibbonTabBar>("Ribbon", {}, "addPageWidget");
        add<RibbonTabPage>("Ribbon", text("title", "Home"), "addGroup");
        add<RibbonGalleryPage>("Ribbon");
        add<RibbonTabGroup>("Ribbon", text("text", "Commands"), "addWidget");
        add<RibbonTabButton>("Ribbon", text("text", "Home"));
        add<RibbonBottomBar>("Ribbon");
        add<RibbonButton>("Basic", text("text", "Ribbon button"));
        add<RibbonCheckBox>("Basic", text("text", "Check box"));
        add<RibbonRadioButton>("Basic", text("text", "Radio button"));
        add<RibbonSwitchButton>("Basic");
        add<RibbonPushButton>("Basic", text("text", "Push button"));
        add<RibbonLineEdit>("Input", text("placeholderText", "Please input"));
        add<RibbonTextEdit>("Input");
        add<RibbonComboBox>("Input");
        add<RibbonSpinBox>("Input");
        add<RibbonSlider>("Input");
        add<RibbonColorPicker>("Input");
        add<RibbonSwatchColorPicker>("Input");
        add<RibbonDatePicker>("Input");
        add<RibbonProgressBar>("Progress", QStringLiteral("<property name=\"value\"><number>40</number></property>"));
        add<RibbonProgressRing>("Progress", QStringLiteral("<property name=\"value\"><number>40</number></property>"));
        add<RibbonBusyBar>("Progress");
        add<RibbonBusyRing>("Progress");
        add<RibbonPageIndicator>("Progress");
        add<RibbonMessageBar>("Views", text("text", "Ribbon notification"));
        add<RibbonMessageBarGroup>("Views");
        add<RibbonMessageListView>("Views");
        add<RibbonTableView>("Views");
        add<RibbonPaperView>("Views");
        add<RibbonThemeCenter>("Views");
        add<RibbonIcon>("Visuals");
        add<RibbonText>("Visuals", text("text", "Ribbon text"));
        add<RibbonSurface>("Visuals");
        add<RibbonRectangle>("Visuals");
    }

    QList<QDesignerCustomWidgetInterface *> customWidgets() const override { return widgets; }

    void registerContainers(QDesignerFormEditorInterface *editor)
    {
        auto *manager = editor ? editor->extensionManager() : nullptr;
        if (manager && !managers.contains(manager)) {
            managers.insert(manager);
            connect(manager, &QObject::destroyed, this, [this, manager] { managers.remove(manager); });
            manager->registerExtensions(new ContainerFactory(manager), Q_TYPEID(QDesignerContainerExtension));
        }
    }

private:
    template<typename Widget>
    void add(const char *section, QString defaults = {}, const char *method = nullptr)
    {
        auto *entry = new WidgetEntry(Widget::staticMetaObject, QString::fromLatin1(section),
            [](QWidget *parent) -> QWidget * { return new Widget(parent); }, this,
            std::move(defaults), QString::fromLatin1(method));
        widgets.append(entry);
    }

    static QString text(const char *name, const char *value)
    {
        return QStringLiteral("<property name=\"%1\"><string>%2</string></property>")
            .arg(QString::fromLatin1(name), QString::fromLatin1(value));
    }

    QList<QDesignerCustomWidgetInterface *> widgets;
    QSet<QExtensionManager *> managers;
};

void WidgetEntry::initialize(QDesignerFormEditorInterface *editor)
{
    if (isContainer())
        static_cast<DesignerPlugin *>(parent())->registerContainers(editor);
    initialized = true;
}

} // namespace

#include "designerplugin.moc"
