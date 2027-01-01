#include <RibbonUIWidget/ribboncontrols.h>
#include <RibbonUIWidget/ribbonpickers.h>
#include <RibbonUICore/ribbonicons.h>
#include <QAbstractButton>
#include <QCalendarWidget>
#include <QLayout>
#include <QtTest>

using namespace RibbonUIWidget;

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

    void compactSpinButtons()
    {
        RibbonSpinBox input;
        input.setFixedSize(90, 25);
        input.setIconSource(RibbonUICore::codepoint(RibbonUICore::Icon::DataPie));
        input.setRange(0, 2);
        input.show();
        QTest::mouseClick(&input, Qt::LeftButton, Qt::NoModifier, QPoint(80, 6));
        QCOMPARE(input.value(), 1);
        QTest::mouseClick(&input, Qt::LeftButton, Qt::NoModifier, QPoint(80, 18));
        QCOMPARE(input.value(), 0);
        QTest::mouseClick(&input, Qt::LeftButton, Qt::NoModifier, QPoint(80, 18));
        QCOMPARE(input.value(), 0);
        QTest::keyClick(&input, Qt::Key_Up);
        QCOMPARE(input.value(), 1);
    }

    void monthEnds()
    {
        RibbonDatePicker picker;
        QSignalSpy changes(&picker, &RibbonDatePicker::currentDateChanged);
        QSignalSpy edits(&picker, &RibbonDatePicker::activated);
        picker.setCurrentDate(QDate(2024, 1, 31));
        picker.setCurrentDate(QDate());
        QCOMPARE(edits.size(), 0);
        const auto fields = picker.findChildren<RibbonSpinBox *>();
        QCOMPARE(fields.size(), 3);
        fields[1]->stepUp();
        QCOMPARE(picker.currentDate(), QDate(2024, 2, 29));
        fields[0]->stepUp();
        QCOMPARE(picker.currentDate(), QDate(2025, 2, 28));
        QCOMPARE(changes.size(), 3);
        QCOMPARE(edits.size(), 2);
    }

    void popup()
    {
        RibbonDatePicker picker;
        picker.setCurrentDate(QDate(2024, 2, 29));
        picker.show();
        auto trigger = picker.findChild<QAbstractButton *>("calendarButton");
        QVERIFY(trigger);
        trigger->click();
        auto popup = picker.findChild<QWidget *>("calendarPopup");
        QVERIFY(popup && popup->isVisible());
        auto calendar = popup->findChild<QCalendarWidget *>();
        QVERIFY(calendar);
        QCOMPARE(calendar->selectedDate(), picker.currentDate());
        auto nextMonth = popup->findChild<QAbstractButton *>("nextMonth");
        QVERIFY(nextMonth);
        nextMonth->click();
        QCOMPARE(calendar->monthShown(), 3);
        QTest::keyClick(popup, Qt::Key_Escape);
        QVERIFY(!popup->isVisible());
        QCOMPARE(picker.currentDate(), QDate(2024, 2, 29));

        trigger->click();
        QCOMPARE(calendar->monthShown(), 2);
        QSignalSpy edits(&picker, &RibbonDatePicker::activated);
        auto today = popup->findChild<QAbstractButton *>("calendarToday");
        QVERIFY(today);
        today->click();
        QCOMPARE(picker.currentDate(), QDate::currentDate());
        QCOMPARE(edits.size(), 1);
        QVERIFY(!popup->isVisible());
    }

    void channels()
    {
        RibbonColorPicker picker;
        QSignalSpy edits(&picker, &RibbonColorPicker::activated);
        QVERIFY(!picker.isExpanded());
        auto more = picker.findChild<QAbstractButton *>("moreColors");
        QVERIFY(more);
        more->click();
        QVERIFY(picker.isExpanded());
        picker.setCurrentColor(QColor(12, 34, 56, 78));
        const auto fields = picker.findChildren<RibbonSpinBox *>();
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
