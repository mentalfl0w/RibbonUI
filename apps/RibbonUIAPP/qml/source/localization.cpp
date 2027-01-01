#include "localization.h"
#include <RibbonUIQML/ribbonconfig.h>

void Localization::loadCurrentLanguage(){
    QString language = RibbonUIQML::RibbonConfig::getInstance()->get("Settings", "Current Language").toString();
    setCurrentLanguage(language);
}

void Localization::saveCurrentLanguage(const QString &language){
    RibbonUIQML::RibbonConfig::getInstance()->set("Settings", "Current Language", language);
}
