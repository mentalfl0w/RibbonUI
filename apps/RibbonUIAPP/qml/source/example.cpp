#include <QGuiApplication>
#include <QDir>
#include <QFileInfo>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QtQml/qqmlextensionplugin.h>
#include <RibbonUIQML/ribbonqml.h>
#include "ribbonuiapp_version.h"
#include "../../packagecheck.h"

#ifdef RIBBONUI_BUILD_STATIC_LIB
#if (QT_VERSION < QT_VERSION_CHECK(6, 0, 0))
#define Q_IMPORT_QML_PLUGIN(PLUGIN) \
Q_IMPORT_PLUGIN(PLUGIN)
extern void qml_static_register_types_RibbonUIQML();
#endif
Q_IMPORT_QML_PLUGIN(RibbonUIQMLPlugin)
#endif
int main(int argc, char *argv[])
{
    RibbonUIQML::initialize(); // Must set before QGuiApplication
    QGuiApplication app(argc, argv);
    app.setApplicationVersion(QStringLiteral(RIBBONUIAPP_VERSION));
    QQmlApplicationEngine engine;
    const QDir executableDir(QCoreApplication::applicationDirPath());
#ifdef Q_OS_MACOS
    const auto deployedImports = executableDir.absoluteFilePath(QStringLiteral("../Resources/qml"));
    const auto buildImports = executableDir.absoluteFilePath(QStringLiteral("../../../../../qml"));
#else
    const auto deployedImports = executableDir.absoluteFilePath(QStringLiteral("qml"));
    const auto buildImports = executableDir.absoluteFilePath(QStringLiteral("../../qml"));
#endif
    for (const auto &importRoot : {buildImports, deployedImports}) {
        if (QFileInfo::exists(QDir(importRoot).filePath(QStringLiteral("RibbonUIQML/qmldir"))))
            engine.addImportPath(importRoot);
    }
    startPackageCheck(app);
    const auto args = app.arguments();
    engine.rootContext()->setContextProperty("appStartModern", args.contains("--modern"));
    engine.rootContext()->setContextProperty("appSkipTour", args.contains("--no-tour"));
    RibbonUIQML::registerWindowTypes();
#ifdef RIBBONUI_BUILD_STATIC_LIB
#if (QT_VERSION < QT_VERSION_CHECK(6, 0, 0))
    qml_static_register_types_RibbonUIQML();
#endif
#endif
    const QUrl url("qrc:/qt/qml/RibbonUIAPP/SplashScreen.qml");
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
        &app, [url](QObject *obj, const QUrl &objUrl) {
            if (!obj && url == objUrl)
                QCoreApplication::exit(-1);
        }, Qt::QueuedConnection);
    engine.load(url);

    return app.exec();
}
