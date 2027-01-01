import QtQuick
import RibbonUIQML 1.3
import RibbonUIAPP

RibbonSplashScreen {
    id: root
    homeUrl: "qrc:/qt/qml/RibbonUIAPP/example.qml"
    homeArgs: ({ deferShowUntilIncubated: true })
    delayMS: 0
    releaseContentOnFinish: true
    contentArgs: {
        "implicitHeight": 250,
        "implicitWidth": 450,
        "titleText": QT_TRANSLATE_NOOP("RibbonSplashScreen", "Example App"),
        "subTitleText": QT_TRANSLATE_NOOP("RibbonSplashScreen", "A example for users to use RibbonUI.")
    }

    Component.onCompleted: {
        if (appStartModern) RibbonTheme.modernStyle = true
        const accent = RibbonConfig.get("Theme", "Accent")
        if (accent) RibbonTheme.applyAccent(String(accent))
        RibbonTheme.borderFollowsAccent = String(RibbonConfig.get("Theme", "MatchBorder")) !== "false"
        RibbonUI.autoLoadLanguage = true
        RibbonUI.setTranslator(Localization)
    }
}
