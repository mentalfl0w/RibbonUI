// Exercise the built QML plugin through a real window and scene graph.
#include <QCoreApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QEventLoop>
#include <QFile>
#include <QGuiApplication>
#include <QImage>
#include <QPointer>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QRegularExpression>
#include <QSGRendererInterface>
#include <QTimer>

namespace {
const char scene[] = R"QML(
Window {
    id: root
    visible: true
    width: 352
    height: 128
    color: "black"
    property real alpha: 0
    property bool mixed: true
    property bool showContent: true
    property int inset: 0
    property bool roundClip: true
    property bool useBlur: false
    property bool connected: true
    property bool opaque: false
    property bool invertPattern: false

    RibbonRectangle {
        x: 16; y: 16
        width: 96; height: 96
        color: Qt.rgba(1, 0, 0, root.alpha)
        radius: 24
        topLeftRadius: root.mixed ? 32 : radius
        topRightRadius: root.mixed ? 0 : radius
        bottomLeftRadius: root.mixed ? 0 : radius
        bottomRightRadius: root.mixed ? 16 : radius
        clipToRadius: root.roundClip
        leftPadding: root.inset
        topPadding: root.inset
        Rectangle {
            anchors.fill: parent
            visible: root.showContent
            color: "#00ff00"
        }
    }

    Rectangle {
        id: stripes
        objectName: "stripes"
        x: 128; y: 16
        width: 96; height: 96
        color: root.invertPattern ? "white" : "black"
        Rectangle { x: 48; width: 48; height: 96; color: root.invertPattern ? "black" : "white" }
    }

    RibbonBlur {
        objectName: "blur"
        x: 240; y: 16
        width: 96; height: 96
        target: root.connected ? stripes : null
        targetRect: Qt.rect(0, 0, 96, 96)
        enableEffect: root.useBlur
        maskOpacity: root.opaque ? 1 : 0
        maskColor: "#ff0000"
        blurRadius: 12
    }
}
)QML";

// Traverse the visual tree, including invisible ShaderEffectSource items.
// Looking only at effectActive would miss a disabled effect still sampling.
QQuickItem *findCapture(QQuickItem *item, QQuickItem *target)
{
    if (item->property("sourceItem").value<QObject *>() == target)
        return item;
    for (auto *child : item->childItems())
        if (auto *match = findCapture(child, target))
            return match;
    return nullptr;
}

struct Sample { int x, y; QColor color; };

bool nearColor(QColor a, QColor b)
{
    return qAbs(a.red() - b.red()) <= 4 && qAbs(a.green() - b.green()) <= 4
        && qAbs(a.blue() - b.blue()) <= 4;
}

QColor pixel(const QImage &frame, int x, int y)
{
    // Sample logical pixel centers, including at non-unit scale factors.
    return frame.pixelColor(int((x + 0.5) * frame.width() / 352),
                            int((y + 0.5) * frame.height() / 128));
}

int run(QQuickWindow *window)
{
    auto *blur = window->findChild<QQuickItem *>("blur");
    auto *target = window->findChild<QQuickItem *>("stripes");
    if (!blur || !target || !blur->property("effectActive").isValid()) {
        qCritical("Expected the RibbonBlur plugin with effectActive");
        return 2;
    }

    int passed = 0;
    QPointer<QQuickItem> lastCapture;
    auto verify = [&](const QString &name, const QVector<Sample> &samples,
                      bool active = false, bool connected = true) {
        QElapsedTimer timeout;
        timeout.start();
        QString detail;
        do {
            // Give Canvas, deferred Loader destruction and the render thread
            // time to catch up. Retry until pixels AND object state agree.
            QEventLoop loop;
            QTimer::singleShot(25, &loop, &QEventLoop::quit);
            window->update();
            loop.exec();
            QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
            if (!window->isExposed()) {
                detail = "window has not been exposed";
                continue;
            }
            if (window->rendererInterface()->graphicsApi() == QSGRendererInterface::Software) {
                qCritical("These shader checks need a graphics API, e.g. OpenGL via Mesa under Xvfb");
                return false;
            }
            const QImage frame = window->grabWindow();
            if (frame.isNull()) {
                detail = "empty frame";
                continue;
            }
            auto *capture = findCapture(blur, target);
            const bool bound = blur->property("target").value<QObject *>() == target;
            const bool flag = blur->property("effectActive").toBool();
            if (flag != active || bool(capture) != active || bound != connected ||
                (!active && !lastCapture.isNull())) {
                detail = QString("effectActive=%1 capture=%2 bound=%3 previousCaptureAlive=%4")
                    .arg(flag).arg(bool(capture)).arg(bound).arg(!lastCapture.isNull());
                continue;
            }
            detail.clear();
            for (const auto &s : samples) {
                const auto actual = pixel(frame, s.x, s.y);
                if (!nearColor(actual, s.color)) {
                    detail = QString("(%1,%2) expected %3 got %4")
                        .arg(s.x).arg(s.y).arg(s.color.name(), actual.name());
                    break;
                }
            }
            if (!detail.isEmpty())
                continue;
            if (active)
                lastCapture = capture;
            if (active && blur->property("blurRadius").toInt() > 0) {
                const auto edge = pixel(frame, 287, 64);
                if (edge.red() < 10 || edge.red() > 245 ||
                    !nearColor(edge, QColor(edge.red(), edge.red(), edge.red()))) {
                    detail = QString("expected a blurred black/white edge, got %1").arg(edge.name());
                    continue;
                }
                // A bilinearly sampled sharp edge can also have a grey center.
                // Sample both sides and reverse the live pattern to rule out stale frames.
                const int left = pixel(frame, 283, 64).red();
                const int right = pixel(frame, 292, 64).red();
                const bool reversed = window->property("invertPattern").toBool();
                if (qMin(left, right) <= 1 || qMax(left, right) >= 254 ||
                    (reversed ? left - right : right - left) < 15) {
                    detail = QString("expected softened edges, got %1 / %2").arg(left).arg(right);
                    continue;
                }
                qInfo() << "blur radius" << blur->property("blurRadius").toInt()
                        << "edge samples" << left << edge.red() << right;
            }
            qInfo().noquote() << "PASS" << name;
            ++passed;
            return true;
        } while (timeout.elapsed() < 3000);
        qCritical().noquote() << "FAIL" << name << detail;
        return false;
    };

    const QColor black(0, 0, 0), red(255, 0, 0), green(0, 255, 0);
    // A later radius change can hide a missing initial Qt 5 Canvas mask.
    if (!verify("initial transparent asymmetric mask", {{64, 64, green}, {17, 17, black},
                                                        {110, 17, green}, {110, 110, black}}))
        return 1;
    for (bool mixed : {false, true}) {
        window->setProperty("mixed", mixed);
        for (double alpha : {0., 0.5, 1.}) {
            window->setProperty("alpha", alpha);
            for (bool content : {false, true}) {
                window->setProperty("showContent", content);
                const QColor inside = content ? green : QColor(qRound(255 * alpha), 0, 0);
                const auto name = QString("%1 alpha=%2 %3")
                    .arg(mixed ? "mixed" : "uniform").arg(alpha).arg(content ? "child" : "fill");
                QVector<Sample> samples{{64, 64, inside}, {17, 17, black}, {110, 110, black},
                                        {110, 17, mixed ? inside : black}, {17, 110, mixed ? inside : black}};
                if (mixed) {
                    // Same offset from opposite corners distinguishes radius 32 from 16.
                    samples.append({22, 22, black});
                    samples.append({105, 105, inside});
                }
                if (!verify(name, samples))
                    return 1;
            }
        }
    }

    window->setProperty("inset", 5);
    if (!verify("padding keeps mask aligned", {{18, 64, red}, {22, 22, black}, {27, 27, green}}))
        return 1;
    window->setProperty("inset", 0);
    window->setProperty("roundClip", false);
    if (!verify("explicit rectangular clipping", {{17, 17, green}, {110, 110, green}}))
        return 1;

    if (!verify("disabled with target", {{287, 64, red}}))
        return 1;
    window->setProperty("useBlur", true);
    blur->setProperty("blurRadius", 0);
    if (!verify("zero radius preserves sharp capture", {{283, 64, black}, {292, 64, Qt::white}}, true))
        return 1;
    blur->setProperty("blurRadius", 12);
    if (!verify("live capture", {{171, 64, black}, {180, 64, Qt::white}}, true))
        return 1;
    window->setProperty("invertPattern", true);
    if (!verify("blur tracks source changes", {{171, 64, Qt::white}, {180, 64, black}}, true))
        return 1;
    window->setProperty("invertPattern", false);
    blur->setProperty("blurRadius", 32);
    if (!verify("default radius after source restoration", {{171, 64, black}, {180, 64, Qt::white}}, true))
        return 1;
    window->setProperty("useBlur", false);
    if (!verify("disabled releases capture", {{287, 64, red}}))
        return 1;
    window->setProperty("useBlur", true);
    if (!verify("reenabled with original target", {}, true))
        return 1;
    window->setProperty("opaque", true);
    if (!verify("opaque mask releases capture", {{287, 64, red}}))
        return 1;
    window->setProperty("opaque", false);
    window->setProperty("connected", false);
    if (!verify("no target", {{287, 64, red}}, false, false))
        return 1;
    window->setProperty("connected", true);
    if (!verify("target restored", {}, true))
        return 1;
    qInfo() << passed << "render checks passed, Qt" << qVersion() << "DPR" << window->devicePixelRatio();
    return 0;
}
} // namespace

int main(int argc, char **argv)
{
    QGuiApplication app(argc, argv);
    if (argc != 2) {
        qCritical("Usage: ribbon_renderchecks <directory-containing-RibbonUIQML>");
        return 2;
    }
    const QDir root(app.arguments().at(1));
    QFile qmldir(root.filePath("RibbonUIQML/qmldir"));
    if (!qmldir.open(QIODevice::ReadOnly)) {
        qCritical() << "Cannot open" << qmldir.fileName();
        return 2;
    }
    QByteArray imports = "import QtQuick 2.15\nimport QtQuick.Window 2.15\nimport RibbonUIQML";
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    const auto version = QRegularExpression(R"(RibbonRectangle\s+(\d+\.\d+)\s+)")
                             .match(QString::fromUtf8(qmldir.readAll())).captured(1);
    if (version.isEmpty()) {
        qCritical("Cannot determine the module version from RibbonUIQML/qmldir");
        return 2;
    }
    imports += " " + version.toUtf8();
#endif
    QQmlApplicationEngine engine;
    engine.addImportPath(root.absolutePath());
    engine.loadData(imports + "\n" + scene, QUrl("qrc:/RenderCheck.qml"));
    if (engine.rootObjects().isEmpty())
        return 2;
    auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().first());
    return window ? run(window) : 2;
}
