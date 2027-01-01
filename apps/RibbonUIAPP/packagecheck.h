#pragma once

#include <QGuiApplication>
#include <QTimer>
#include <QWindow>

inline void startPackageCheck(QGuiApplication &app)
{
    const QString prefix = QStringLiteral("--verify-package=");
    for (const QString &argument : app.arguments()) {
        if (!argument.startsWith(prefix))
            continue;

        const bool versionMatches = argument.mid(prefix.size()) == QString::fromLatin1(qVersion());
        auto *timer = new QTimer(&app);
        auto *deadline = new QTimer(&app);
        deadline->setSingleShot(true);
        QObject::connect(deadline, &QTimer::timeout, &app, [] {
            qWarning("Package check timed out waiting for the main window");
            QCoreApplication::exit(3);
        });
        QObject::connect(timer, &QTimer::timeout, &app, [timer, deadline, versionMatches] {
            if (!versionMatches) {
                timer->stop();
                deadline->stop();
                qWarning("Unexpected Qt runtime version: %s", qVersion());
                QCoreApplication::exit(2);
                return;
            }
            for (const auto *window : QGuiApplication::topLevelWindows()) {
                if (window->objectName() == QStringLiteral("ribbonMainWindow") && window->isExposed()) {
                    timer->stop();
                    deadline->stop();
                    QTimer::singleShot(500, [] { QCoreApplication::exit(0); });
                    return;
                }
            }
        });
        deadline->start(20000);
        timer->start(50);
        return;
    }
}
