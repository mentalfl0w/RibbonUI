#include <RibbonUIQML/ribbonqml.h>
#include "formatter.h"

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickWindow>

int main(int argc, char **argv)
{
    QGuiApplication app(argc, argv);
    RibbonUIQML::registerWindowTypes();
    DocumentFormatter formatter;
    QQmlApplicationEngine engine;
    engine.addImportPath(QStringLiteral(RIBBON_DOCUMENT_IMPORT));
    engine.rootContext()->setContextProperty(QStringLiteral("formatter"), &formatter);
    engine.load(QUrl::fromLocalFile(QStringLiteral(RIBBON_DOCUMENT_QML)));
    if (engine.rootObjects().isEmpty())
        return 1;

    auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().first());
    if (!window)
        return 1;
    window->setPosition(40, 40);
    window->show();
    window->requestActivate();
    return app.exec();
}
