#include <RibbonUIWidget/ribbonwidgets.h>
#include <QApplication>
#include <QTest>

using namespace RibbonUIWidget;

// Match the geometry and inputs in tests/parity/tst_widgets.qml.
int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    QWidget scene;
    scene.setFixedSize(800, 480);
    RibbonColorPicker colors(&scene);
    colors.setExpanded(true);
    colors.move(16, 16);
    RibbonDatePicker date(&scene);
    date.setCurrentDate(QDate(2024, 2, 29));
    date.move(16, 390);
    RibbonTableView table(&scene);
    table.setGeometry(340, 18, 330, 120);
    table.setColumnsData({"Name", "Qty", "Status"});
    table.appendRow({{"Name","Paper"}, {"Qty","12"}, {"Status","Ready"}});
    table.appendRow({{"Name","Ink"}, {"Qty","8"}, {"Status","Ready"}});
    table.appendRow({{"Name","Envelopes"}, {"Qty","24"}, {"Status","Ready"}});
    RibbonRectangle panel(&scene);
    panel.setGeometry(698, 18, 80, 80);
    panel.setCornerRadii(24, 0, 24, 0);
    panel.setBorderWidth(1);
    RibbonIcon icon(panel.contentItem());
    icon.setGeometry(24, 24, 32, 32);
    icon.setIconSource(RibbonUICore::codepoint(RibbonUICore::Icon::Save));
    icon.setIconSize(32);
    RibbonProgressBar bar(&scene);
    bar.setValue(.64);
    bar.setShowText(false);
    bar.setGeometry(340, 174, 200, 6);
    RibbonProgressRing ring(&scene);
    ring.setValue(.64);
    ring.setShowText(false);
    ring.setGeometry(585, 152, 50, 50);
    RibbonCheckBox check(&scene);
    check.setText("Show toolbar");
    check.setChecked(true);
    check.move(340, 232);
    RibbonRadioButton radio(&scene);
    radio.setText("Landscape");
    radio.setChecked(true);
    radio.move(500, 232);
    RibbonSwitchButton toggle(&scene);
    toggle.setChecked(true);
    toggle.move(680, 230);
    RibbonLineEdit edit(&scene);
    edit.setGeometry(340, 290, 194, 30);
    edit.setText("RibbonUI");
    edit.setClearButtonEnabled(false);
    RibbonSpinBox spin(&scene);
    spin.setGeometry(562, 290, 96, 30);
    spin.setValue(42);
    RibbonPageIndicator pages(&scene);
    pages.setCount(5);
    pages.setCurrentIndex(2);
    pages.move(334, 362);
    RibbonText text(&scene);
    text.setText("Page 3 of 5");
    text.setViewOnly(true);
    text.setGeometry(340, 425, 150, 26);
    scene.show();
    scene.setFocus();
    QTest::mouseMove(&scene, QPoint(799, 479));
    for (bool dark : {false, true}) {
        setWidgetTheme(&scene, dark, true);
        panel.setColor(widgetPalette(&scene).panel);
        panel.setBorderColor(widgetPalette(&scene).stroke);
        QTest::qWait(450);
        if (!scene.grab().save(dark ? "widgets-controls-dark.png" : "widgets-controls-light.png"))
            return 1;
    }
    return 0;
}
