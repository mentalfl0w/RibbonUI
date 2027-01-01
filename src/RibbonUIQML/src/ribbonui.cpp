#include <RibbonUIQML/ribbonui.h>
#include <QMutex>
#include <QOperatingSystemVersion>
#include <QWKQuick/qwkquickglobal.h>
#include <QtQuick/QQuickWindow>
#include <QGuiApplication>
#include <QDir>
#include "ribbonuiqml_version.h"

namespace RibbonUIQML {


RibbonUI::RibbonUI(QObject *parent)
    : QObject(parent)
{
    _version = RIBBONUIQML_VERSION;
    _qtVersion = QString(qVersion()).replace('.',"").toInt();
    _isWin11 = QOperatingSystemVersion::current() >= QOperatingSystemVersion(QOperatingSystemVersion::Windows, 10, 0, 22000);
    initialBind();
}

void initialize()
{
    if (QCoreApplication::instance())
        return;
    if (!qEnvironmentVariableIsSet("QT_QUICK_CONTROLS_STYLE")) {
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
#else
        qputenv("QT_QUICK_CONTROLS_STYLE", "Default");
#endif
    }
    // Let Qt or the host choose the graphics API, including on Windows.
    QQuickWindow::setDefaultAlphaBuffer(true);
    if (!qEnvironmentVariableIsSet("QT_SCALE_FACTOR_ROUNDING_POLICY"))
        QGuiApplication::setHighDpiScaleFactorRoundingPolicy(
            Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
}

void registerWindowTypes()
{
    QWK::registerTypes(nullptr);
}

#ifdef RIBBONUI_QT5_DESIGN_PREVIEW
// Qt 5 Designer loads the module into its own process without the App launcher.
Q_COREAPP_STARTUP_FUNCTION(registerWindowTypes)
#endif

RibbonLocalization *RibbonUI::defaultTranslator()
{
    if (auto *engine = qmlEngine(this)) {
        const int id = qmlTypeId("RibbonUI", 1, 3, "RibbonLocalization");
        if (id >= 0) {
            if (auto *translator = engine->singletonInstance<RibbonLocalization *>(id))
                return translator;
        }
    }
    return RibbonLocalization::getInstance();
}

void RibbonUI::setTranslator(RibbonLocalization *translator)
{
    if (!translator)
        translator = defaultTranslator();
    if (_translator && _translator != translator)
        _translator->enabled(false);
    _translator = translator;
    if (!_translator->enabled())
        _translator->enabled(true);
    initTranslator();
}

// Opening another RibbonWindow must not displace the application's translator.
void RibbonUI::ensureTranslator()
{
    if (!_translator)
        setTranslator();
}

void RibbonUI::initTranslator(){
    if (!_translator)
        _translator = defaultTranslator();
    QDir dir(":/i18n");
    QStringList filters;
    filters<<"*.qm";
    dir.setNameFilters(filters);
    QStringList matchedFiles = dir.entryList();
    for(auto &file : std::as_const(matchedFiles)){
        QString project, lang;
        int start = 0;
        int end = file.indexOf('_');

        if (end > start)
            project = file.mid(start, end - start);

        start = file.indexOf('_') + 1;
        end = file.lastIndexOf('.');
        if (start > 0 && end > start)
            lang = file.mid(start, end - start);

        if(!lang.isEmpty() && !project.isEmpty()){
            if(_autoLoadLanguage || (!_autoLoadLanguage && project == "RibbonUI")){
                _translator->registerLanguage(lang, ":/i18n/" + file, project);
                continue;
            }
        }
    }
    emit initTranslatorFinished();
}

void RibbonUI::setAutoLoadLanguage(bool value){
    if (_autoLoadLanguage == value)
        return;
    _autoLoadLanguage = value;
    initTranslator();
    emit autoLoadLanguageChanged();
}

#if (QT_VERSION < QT_VERSION_CHECK(6, 0, 0))
Q_INVOKABLE QColor RibbonUI::color(QString colorName){
    return QColor(colorName);
}

Q_INVOKABLE QColor RibbonUI::alpha(QString colorName, float alpha){
    QColor c(colorName);
    if(alpha > 1)
        c.setAlpha(alpha);
    else
        c.setAlphaF(alpha);
    return c;
}
#endif

} // namespace RibbonUIQML
