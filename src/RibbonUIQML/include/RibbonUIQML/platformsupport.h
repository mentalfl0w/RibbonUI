#ifndef PLATFORMSUPPORT_H
#define PLATFORMSUPPORT_H

#include <QWindow>
#include "ribbonsingleton.h"

namespace RibbonUIQML {

class PlatformSupport : public QObject
{
    Q_OBJECT
    QML_NAMED_ELEMENT(PlatformSupport)
    QML_SINGLETON

    RIBBON_SINGLETON(PlatformSupport)
public:
#ifdef Q_OS_MACOS
    Q_INVOKABLE void showSystemTitleBtns(QWindow *window, bool enable);
#endif
#if (QT_VERSION < QT_VERSION_CHECK(6, 0, 0))
public:
#else
private:
#endif
    PlatformSupport(QObject *parent = nullptr) : QObject(parent){}
private:
    bool bindEngine(){return bindEngineBegin();};
};
} // namespace RibbonUIQML

#endif // PLATFORMSUPPORT_H
