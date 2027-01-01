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
extern void qml_static_register_types_RibbonUI();
#endif
Q_IMPORT_QML_PLUGIN(RibbonUIPlugin)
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
        if (QFileInfo::exists(QDir(importRoot).filePath(QStringLiteral("RibbonUI/qmldir"))))
            engine.addImportPath(importRoot);
    }
    startPackageCheck(app);
    const auto args = app.arguments();
    QUrl url(QStringLiteral("qrc:/qt/qml/RibbonUIAPP/SplashScreen.qml"));
    const int previewOption = args.indexOf(QStringLiteral("--preview-qml-dir"));
    if (previewOption >= 0) {
        const auto path = args.value(previewOption + 1);
        const QDir source(path);
        const auto splash = source.absoluteFilePath(QStringLiteral("SplashScreen.qml"));
        if (path.isEmpty() || !QFileInfo(splash).isFile()
            || !QFileInfo(source.filePath(QStringLiteral("example.qml"))).isFile()) {
            qCritical("--preview-qml-dir requires a QML directory containing SplashScreen.qml and example.qml");
            return 2;
        }
        url = QUrl::fromLocalFile(splash);
    }
    engine.rootContext()->setContextProperty("appStartModern", args.contains("--modern"));
    engine.rootContext()->setContextProperty("appSkipTour", args.contains("--no-tour"));
    RibbonUIQML::registerWindowTypes();
#ifdef RIBBONUI_BUILD_STATIC_LIB
#if (QT_VERSION < QT_VERSION_CHECK(6, 0, 0))
    qml_static_register_types_RibbonUI();
#endif
#endif
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
        &app, [url](QObject *obj, const QUrl &objUrl) {
            if (!obj && url == objUrl)
                QCoreApplication::exit(-1);
        }, Qt::QueuedConnection);
    engine.load(url);

    return app.exec();
}
