#include <RibbonUICore/ribboncommand.h>
#include <RibbonUICore/ribbonstyle.h>
#include <QAction>
#include <QApplication>
#include <QDebug>
#include <QDir>
#include <QFileInfo>
#include <QPointer>
#include <QQmlContext>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickWidget>
#include <QStyleHints>
#include <QTemporaryFile>

#ifdef CHECK_LINKED_RIBBONUI
#include <RibbonUIQML/ribbonqml.h>
#ifdef RIBBONUI_BUILD_STATIC_LIB
#include <QtQml/qqmlextensionplugin.h>
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
Q_IMPORT_PLUGIN(RibbonUIQMLPlugin)
extern void qml_static_register_types_RibbonUIQML();
#else
Q_IMPORT_QML_PLUGIN(RibbonUIQMLPlugin)
#endif
#endif
#endif

namespace {
const char scene[] = R"QML(
import QtQuick 2.15
import RibbonUIQML 1.3
RibbonButton {
    text: hostAction.text
    enabled: hostAction.enabled
    checkable: hostAction.checkable
    checked: hostAction.checked
    onClicked: hostAction.trigger()
    iconSource: RibbonIcons.Save
    property QtObject themeRef: RibbonTheme
    property color frameColor: RibbonTheme.palette.windowBorder
    property color effective: RibbonTheme.palette.canvas
    property color localDark: RibbonTheme.darkPalette.canvas
    property color localLight: RibbonTheme.lightPalette.canvas
    property int controlRadius: RibbonTheme.metrics.controlRadius
    property int changes: 0
    Connections {
        target: RibbonTheme
        function onIsDarkModeChanged() { ++changes }
    }
    function light() { RibbonTheme.themeMode = RibbonThemeType.Light }
    function dark() { RibbonTheme.themeMode = RibbonThemeType.Dark }
    Component.onCompleted: RibbonUI.setTranslator(RibbonLocalization)
}
)QML";

class PaletteObserver : public QObject
{
public:
    bool delivered = false;
    bool event(QEvent *event) override
    {
        if (event->type() == QEvent::ApplicationPaletteChange)
            delivered = true;
        return QObject::event(event);
    }
};
}

#define CHECK(condition) do { if (!(condition)) { \
    qCritical() << "Failed at line" << __LINE__ << #condition; return 1; } } while (false)

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
#ifdef CHECK_LINKED_RIBBONUI
    RibbonUIQML::registerWindowTypes();
#if defined(RIBBONUI_BUILD_STATIC_LIB) && QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    qml_static_register_types_RibbonUIQML();
#endif
#endif
    const QString root = app.arguments().value(1);
#ifndef RIBBONUI_BUILD_STATIC_LIB
    CHECK(!root.isEmpty() && QFileInfo::exists(QDir(root).filePath("RibbonUIQML/qmldir")));
#endif
    QTemporaryFile fixture(QDir::tempPath() + "/ribbon-XXXXXX.qml");
    CHECK(fixture.open());
    CHECK(fixture.write(scene) == sizeof(scene) - 1);
    fixture.close();

    QAction action;
    action.setData(42);
    RibbonUICore::Command command("save", "Save", RibbonUICore::Icon::Save);
    command.shortcut = QKeySequence("Ctrl+S");
    command.checkable = true;
    command.applyTo(action);
    CHECK(RibbonUICore::Command::fromAction(action).toVariantMap() == command.toVariantMap());
    CHECK(action.data().toInt() == 42);

    const auto load = [&](QQuickWidget &view) -> QQuickItem * {
        if (!root.isEmpty())
            view.engine()->addImportPath(root);
        view.rootContext()->setContextProperty("hostAction", &action);
        view.setSource(QUrl::fromLocalFile(fixture.fileName()));
        app.processEvents();
        return view.status() == QQuickWidget::Ready ? view.rootObject() : nullptr;
    };

    const QColor light = RibbonUICore::Palette::light().canvas;
    const QColor dark = RibbonUICore::Palette::dark().canvas;
    for (int round = 0; round < 2; ++round) {
        QPointer<QObject> firstTheme, secondTheme;
        {
            QQuickWidget first;
            auto *a = load(first);
            CHECK(a);
            firstTheme = a->property("themeRef").value<QObject *>();
            CHECK(firstTheme && qmlEngine(firstTheme) == first.engine());
            CHECK(a->property("controlRadius").toInt() == RibbonUICore::Metrics{}.controlRadius);
            CHECK(a->property("iconSource").toInt() == command.iconSource);

            PaletteObserver observer;
            QEvent event(QEvent::ApplicationPaletteChange);
            app.sendEvent(&observer, &event);
            CHECK(observer.delivered);
#if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
            if (app.styleHints()->colorScheme() == Qt::ColorScheme::Unknown)
#endif
            {
                const QPalette previous = app.palette();
                auto palette = previous;
                for (const QColor &canvas : {dark, light}) {
                    palette.setColor(QPalette::Window, canvas);
                    app.setPalette(palette);
                    app.processEvents();
                    CHECK(a->property("effective").value<QColor>() == canvas);
                }
                app.setPalette(previous);
            }
            CHECK(QMetaObject::invokeMethod(a, "light"));
            const int before = a->property("changes").toInt();
            CHECK(QMetaObject::invokeMethod(a, "dark"));
            CHECK(QMetaObject::invokeMethod(a, "dark"));
            CHECK(a->property("changes").toInt() == before + 1);
            CHECK(a->property("effective").value<QColor>() == dark);
            CHECK(a->property("localLight").value<QColor>() == light);
            {
                QQuickWidget second;
                auto *b = load(second);
                CHECK(b && first.engine() != second.engine());
                secondTheme = b->property("themeRef").value<QObject *>();
                CHECK(secondTheme && firstTheme != secondTheme);
                CHECK(QMetaObject::invokeMethod(b, "light"));
                CHECK(b->property("effective").value<QColor>() == light);
                CHECK(b->property("localDark").value<QColor>() == dark);
                CHECK(a->property("effective").value<QColor>() == dark);
                const QColor seed(0x007e83);
                CHECK(firstTheme->setProperty("accentColor", seed));
                CHECK(a->property("frameColor").value<QColor>() == RibbonUICore::Palette::forAccent(true, seed).windowBorder);
                CHECK(b->property("frameColor").value<QColor>() == RibbonUICore::Palette::light().windowBorder);
                CHECK(a->property("changes").toInt() == before + 1);
                const bool old = action.isChecked();
                CHECK(QMetaObject::invokeMethod(a, "clicked"));
                CHECK(action.isChecked() != old && b->property("checked").toBool() == !old);
                action.setEnabled(false);
                CHECK(!a->isEnabled() && !b->isEnabled());
                action.setEnabled(true);
            }
            CHECK(!secondTheme && firstTheme);
            CHECK(QMetaObject::invokeMethod(a, "light"));
            CHECK(a->property("effective").value<QColor>() == light);
        }
        CHECK(!firstTheme);
    }
    qInfo() << "QQuickWidget checks passed on Qt" << qVersion();
}
