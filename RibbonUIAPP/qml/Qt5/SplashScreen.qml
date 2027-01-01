import QtQuick 2.15
import RibbonUI 1.1
import RibbonUIAPP 1.1

RibbonSplashScreen {
    id: root
    homeUrl: "qrc:/qt/qml/RibbonUIAPP/example.qml"
    homeArgs: ({ deferShowUntilIncubated: true })
    delayMS: 0
    releaseContentOnFinish: true
    contentArgs: {
        "implicitHeight": 250,
        "implicitWidth": 450,
        "titleText": qsTr("Example App"),
        "subTitleText": qsTr("A example for users to use RibbonUI.")
    }

    onContentArgsChanged: loadItemArgs()

    Component.onCompleted: {
        if (appStartModern) RibbonTheme.modernStyle = true
        const accent = RibbonConfig.get("Theme", "Accent")
        if (accent) RibbonTheme.applyAccent(String(accent))
        RibbonTheme.borderFollowsAccent = String(RibbonConfig.get("Theme", "MatchBorder")) !== "false"
        RibbonUI.autoLoadLanguage = true
        RibbonUI.setTranslator(Localization)
    }
}
