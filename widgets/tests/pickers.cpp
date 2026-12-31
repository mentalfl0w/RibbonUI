#include "ribboncontrols.h"
#include "ribbonpickers.h"
#include <QAbstractButton>
#include <QLayout>
#include <QtTest>

using namespace Ribbon;

class PickerTest : public QObject
{
    Q_OBJECT
private slots:
    void nativeInput()
    {
        QWidget panel;
        RibbonCheckBox check(&panel);
        RibbonRadioButton first(&panel), second(&panel);
        RibbonSwitchButton toggle(&panel);
        RibbonLineEdit edit(&panel);
        QTest::keyClick(&check, Qt::Key_Space);
        QVERIFY(check.isChecked());
        first.click();
        second.click();
        QVERIFY(!first.isChecked() && second.isChecked());
        toggle.setShowGrabberText(false);
        QTest::keyClick(&toggle, Qt::Key_Space);
        QVERIFY(toggle.isChecked());
        QTest::keyClicks(&edit, "Ribbon");
        QCOMPARE(edit.text(), QStringLiteral("Ribbon"));
        QVERIFY(!panel.grab().isNull());
    }

    void monthEnds()
    {
        RibbonDatePicker picker;
        QSignalSpy changes(&picker, &RibbonDatePicker::currentDateChanged);
        QSignalSpy edits(&picker, &RibbonDatePicker::activated);
        picker.setCurrentDate(QDate(2024, 1, 31));
        picker.setCurrentDate(QDate());
        QCOMPARE(edits.size(), 0);
        const auto fields = picker.findChildren<QSpinBox *>();
        QCOMPARE(fields.size(), 3);
        fields[1]->stepUp();
        QCOMPARE(picker.currentDate(), QDate(2024, 2, 29));
        fields[0]->stepUp();
        QCOMPARE(picker.currentDate(), QDate(2025, 2, 28));
        QCOMPARE(changes.size(), 3);
        QCOMPARE(edits.size(), 2);
    }

    void channels()
    {
        RibbonColorPicker picker;
        QSignalSpy edits(&picker, &RibbonColorPicker::activated);
        picker.setCurrentColor(QColor(12, 34, 56, 78));
        const auto fields = picker.findChildren<QSpinBox *>();
        QCOMPARE(fields.size(), 4);
        QCOMPARE(fields[3]->value(), 78);
        fields[0]->stepUp();
        QCOMPARE(picker.currentColor(), QColor(13, 34, 56, 78));
        auto swatches = picker.swatchPicker();
        swatches->setColors({QColor(Qt::red), QColor(Qt::blue)});
        auto button = qobject_cast<QAbstractButton *>(swatches->layout()->itemAt(1)->widget());
        QVERIFY(button);
        button->click();
        QCOMPARE(picker.currentColor(), QColor(Qt::blue));
        QCOMPARE(fields[3]->value(), 255);
        QCOMPARE(edits.size(), 2);
        QVERIFY(!picker.grab().isNull());
    }
};

QTEST_MAIN(PickerTest)
#include "pickers.moc"
