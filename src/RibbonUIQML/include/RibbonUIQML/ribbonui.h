#ifndef RIBBONUI_H
#define RIBBONUI_H

#include "ribbonsingleton.h"
#include <RibbonUIQML/definitions.h>
#include "ribbonlocalization.h"

namespace RibbonUIQML {

class RibbonUI : public QObject
{
    Q_OBJECT
    QML_NAMED_ELEMENT(RibbonUI)
    QML_SINGLETON

    Q_PROPERTY_R(QString, version)
    Q_PROPERTY_R(int, qtVersion)
    Q_PROPERTY_R(int, isWin11)
    Q_PROPERTY_RW(QVariantMap, windowsSet)
    Q_PROPERTY(bool autoLoadLanguage READ autoLoadLanguage WRITE setAutoLoadLanguage NOTIFY autoLoadLanguageChanged FINAL)

    RIBBON_SINGLETON(RibbonUI)
public:
    RIBBONUI_API Q_INVOKABLE void setTranslator(RibbonLocalization *translator = nullptr);
    Q_INVOKABLE void ensureTranslator();
    Q_INVOKABLE void initTranslator();
    bool autoLoadLanguage(){return _autoLoadLanguage;};
    void setAutoLoadLanguage(bool value);
#if (QT_VERSION < QT_VERSION_CHECK(6, 0, 0))
    Q_INVOKABLE QColor color(QString colorName);
    Q_INVOKABLE QColor alpha(QString colorName, float alpha = 1);
public:
#else
private:
#endif
    explicit RibbonUI(QObject *parent = nullptr);
private:
    bool bindEngine(){return bindEngineBegin();};
    RibbonLocalization *defaultTranslator();
    QPointer<RibbonLocalization> _translator;
    bool _autoLoadLanguage = false;

signals:
    void autoLoadLanguageChanged();
    void initTranslatorFinished();
};

} // namespace RibbonUIQML

#endif // RIBBONUI_H
