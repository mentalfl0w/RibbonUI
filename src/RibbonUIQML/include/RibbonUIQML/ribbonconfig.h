#ifndef RIBBONCONFIG_H
#define RIBBONCONFIG_H

#include <QVariant>
#include <QMutex>
#include <QSettings>
#include <RibbonUIQML/definitions.h>
#include "ribbonsingleton.h"

namespace RibbonUIQML {

class RIBBONUI_API RibbonConfig : public QObject
{
    Q_OBJECT
    QML_NAMED_ELEMENT(RibbonConfig)
    QML_SINGLETON

    RIBBON_SINGLETON(RibbonConfig)
public:
    Q_INVOKABLE void set(QString qstrnodename,QString qstrkeyname,QVariant qvarvalue);
    Q_INVOKABLE void setArray(QString qstrnodename,QString qstrkeyname,QVariant qvarvalue);
    Q_INVOKABLE QVariant get(QString qstrnodename,QString qstrkeyname);
    Q_INVOKABLE QVariant getArray(QString qstrnodename,QString qstrkeyname);
    void clear();

#if (QT_VERSION < QT_VERSION_CHECK(6, 0, 0))
public:
#else
private:
#endif
    explicit RibbonConfig(QString qstrfilename = "");
    ~RibbonConfig() override;
protected:
    virtual bool bindEngine(){return bindEngineBegin();};
    QString qstrFileName;
    QSettings *setting=nullptr;
    QMutex mutex;
};
} // namespace RibbonUIQML

#endif // RIBBONCONFIG_H

