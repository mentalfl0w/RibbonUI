#include <RibbonUIWidget/ribboninputs.h>
#include <RibbonUIWidget/ribbonoverlays.h>
#include <QHelpEvent>
#include <RibbonUIWidget/ribbonwidgettheme.h>
#include <QAction>
#include <QAbstractItemView>
#include <QLineEdit>
#include <QtTest>
using namespace RibbonUIWidget;

class InputTest : public QObject
{
    Q_OBJECT
private slots:
    void buttonAction()
    {
        RibbonButton b;
        QAction action("Bold", &b);
        action.setCheckable(true);
        action.setProperty("ribbonIconSource", RibbonUICore::codepoint(RibbonUICore::Icon::Save));
        b.setDefaultAction(&action);
        QCOMPARE(b.iconSource(), int(RibbonUICore::codepoint(RibbonUICore::Icon::Save)));
        b.resize(120, 30);
        b.move(300, 300);
        b.setShowTooltip(false);
        b.show();
        QTest::keyClick(&b, Qt::Key_Space);
        QVERIFY(action.isChecked());
        setWidgetTheme(&b, true, true);
        QTest::mouseMove(&b, QPoint(160, 50));
        QTRY_COMPARE(b.grab().toImage().pixelColor(7, 6), widgetPalette(&b).checked);
        action.setEnabled(false);
        QVERIFY(!b.isEnabled());
    }

    void tooltipLifetime()
    {
        RibbonButton button;
        button.setText("Save");
        button.show();
        QHelpEvent help(QEvent::ToolTip, QPoint(7, 7), button.mapToGlobal(QPoint(7, 7)));
        QVERIFY(!button.findChild<RibbonToolTip *>());
        QApplication::sendEvent(&button, &help);
        auto tip = button.findChild<RibbonToolTip *>();
        QVERIFY(tip && tip->isVisible());
        QCOMPARE(tip->text(), button.text());
        button.setShowTooltip(false);
        QVERIFY(!tip->isVisible());
    }

    void splitKeyboardAndMouse()
    {
        RibbonPushButton split;
        split.resize(80, 50);
        split.setText("Save");
        auto menu = split.ribbonMenu();
        menu->addAction("Disabled")->setEnabled(false);
        menu->addSeparator();
        auto first = menu->addAction("Save as...");
        auto last = menu->addAction("Export");
        QSignalSpy primary(&split, &RibbonButton::clicked);
        QSignalSpy secondary(last, &QAction::triggered);
        split.show();
        QTest::mouseClick(&split, Qt::LeftButton, {}, QPoint(10, 10));
        QTest::keyClick(&split, Qt::Key_Return);
        QCOMPARE(primary.count(), 2);
        QTest::mouseClick(&split, Qt::LeftButton, {}, QPoint(75, 10));
        QTRY_VERIFY(menu->isVisible());
        QCOMPARE(menu->activeAction(), first);
        QTest::keyClick(menu, Qt::Key_Down);
        QTest::keyClick(menu, Qt::Key_Return);
        QCOMPARE(secondary.count(), 1);
        QCOMPARE(primary.count(), 2);
        QTest::keyClick(&split, Qt::Key_F4);
        QTRY_VERIFY(menu->isVisible());
        QTest::keyClick(menu, Qt::Key_Escape);
        QTRY_VERIFY(!menu->isVisible());
    }

    void menuWidgets()
    {
        RibbonMenu menu;
        auto item = new RibbonMenuItem;
        item->setText("Cut");
        item->setIconSource(RibbonUICore::codepoint(RibbonUICore::Icon::Save));
        auto a = menu.addItem(item);
        menu.addItem(new RibbonMenuSeparator);
        menu.addAction("Paste");
        QSignalSpy chosen(item, &RibbonMenuItem::triggered);
        menu.popup(QPoint(50, 50));
        menu.setActiveAction(a);
        QVERIFY(!menu.grab().isNull());
        QTest::keyClick(&menu, Qt::Key_Return);
        QCOMPARE(chosen.count(), 1);
    }

    void editorAndContextMenu()
    {
        RibbonTextEdit edit;
        setWidgetTheme(&edit, true, false);
        edit.setIconSource(RibbonUICore::codepoint(RibbonUICore::Icon::Save));
        edit.resize(200, 50);
        edit.show();
        edit.setFocus();
        QTRY_VERIFY(edit.hasFocus());
        QSignalSpy committed(&edit, &RibbonTextEdit::commit);
        QTest::keyClicks(&edit, "Office");
        QTest::keyClick(&edit, Qt::Key_Return);
        QCOMPARE(committed.count(), 1);
        QCOMPARE(edit.toPlainText(), QStringLiteral("Office"));
        auto clear = edit.findChild<RibbonButton *>("clearButton");
        QVERIFY(clear && clear->isVisible());
        edit.setReadOnly(true);
        QVERIFY(!clear->isVisible());
        edit.selectAll();
        RibbonTextBoxMenu menu(&edit);
        menu.popup(QPoint(50, 50));
        QVERIFY(!menu.actions()[0]->isVisible());
        QVERIFY(menu.actions()[1]->isVisible());
        menu.hide();
        edit.setReadOnly(false);
        clear->click();
        QVERIFY(edit.toPlainText().isEmpty());
    }

    void combo()
    {
        RibbonComboBox box;
        box.addItems({"One", "Two", "Three"});
        QCOMPARE(box.currentIndex(), 0);
        box.show();
        box.showPopup();
        QTRY_VERIFY(box.view()->isVisible());
        QTest::keyClick(box.view(), Qt::Key_Down);
        QTest::keyClick(box.view(), Qt::Key_Return);
        QCOMPARE(box.currentIndex(), 1);
        box.setEditable(true);
        box.setEditText("Four");
        QCOMPARE(box.currentText(), QStringLiteral("Four"));
        QVERIFY(!box.grab().isNull());
    }

    void slider()
    {
        RibbonSlider s;
        s.setShowTooltip(false);
        s.resize(210, 28);
        s.show();
        s.setValue(40);
        QTest::mouseClick(s.findChild<RibbonButton *>("decrease"), Qt::LeftButton);
        QCOMPARE(s.value(), 39);
        QTest::mouseClick(&s, Qt::LeftButton, {}, QPoint(105, 14));
        QCOMPARE(s.value(), 50);
        s.setOrientation(Qt::Vertical);
        s.setShowButton(false);
        s.resize(28, 210);
        QTest::mouseClick(&s, Qt::LeftButton, {}, QPoint(14, 12));
        QCOMPARE(s.value(), 100);
        QVERIFY(!s.grab().isNull());
    }

    void scroll()
    {
        for (auto axis : {Qt::Vertical, Qt::Horizontal}) {
            RibbonScrollBar bar;
            bar.setOrientation(axis);
            bar.setAlwaysOn(true);
            bar.resize(axis == Qt::Vertical ? QSize(18, 180) : QSize(180, 18));
            bar.setRange(0, 100);
            bar.setValue(50);
            bar.setSingleStep(5);
            bar.show();
            QTest::mouseClick(&bar, Qt::LeftButton, {}, QPoint(8, 8));
            QCOMPARE(bar.value(), 45);
            QTest::mouseClick(&bar, Qt::LeftButton, {}, bar.rect().bottomRight() - QPoint(8, 8));
            QCOMPARE(bar.value(), 50);
            QVERIFY(!bar.grab().isNull());
            RibbonScrollIndicator indicator;
            indicator.setOrientation(axis);
            indicator.resize(bar.size());
            indicator.setPageSize(.25);
            indicator.setPosition(.9);
            indicator.setActive(true);
            QCOMPARE(indicator.position(), .75);
            QVERIFY(!indicator.grab().isNull());
        }
    }
};

QTEST_MAIN(InputTest)
#include "inputs.moc"
