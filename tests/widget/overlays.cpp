#include <RibbonUIWidget/ribbonoverlays.h>
#include <RibbonUIWidget/ribbonwidgettheme.h>
#include <RibbonUIWidget/ribboninputs.h>
#include <QtTest>

using namespace RibbonUIWidget;

class OverlayTest : public QObject
{
    Q_OBJECT
private slots:
    void notificationTypes()
    {
        RibbonMessageBar bar;
        setWidgetTheme(&bar, false, true);
        bar.resize(380, 32);
        bar.setType(RibbonMessageBar::Success);
        bar.setText("Saved");
        QCOMPARE(bar.grab().toImage().pixelColor(6, 6), QColor("#e3f5df"));
        setWidgetTheme(&bar, true, true);
        QCOMPARE(bar.grab().toImage().pixelColor(6, 6), QColor("#3a3d1f"));
        bar.setActionALabel("Retry");
        bar.setType(RibbonMessageBar::Warning);
        QVERIFY(bar.isMultiline());
        QVERIFY(bar.heightForWidth(380) > 55);
        bar.setText(QString(150, 'X'));
        QVERIFY(bar.heightForWidth(120) > bar.heightForWidth(380));
        bar.show();
        QSignalSpy action(&bar, &RibbonMessageBar::actionAClicked);
        for (auto *button : bar.findChildren<RibbonButton *>())
            if (button->text() == QStringLiteral("Retry"))
                button->click();
        QCOMPARE(action.count(), 1);
    }

    void burstAndClear()
    {
        QWidget host;
        host.resize(0, 400);
        RibbonMessageBarGroup group(&host);
        group.animationTime = 25;
        host.show();
        for (int n = 0; n < 3; ++n) {
            for (int i = 0; i < 7; ++i)
                group.showMessage(RibbonMessageBar::Info, QString::number(i));
            QCOMPARE(group.currentMessage()->text(), QStringLiteral("6"));
            QCOMPARE(group.count(), 7);
            host.resize(550, 400);
            QTRY_COMPARE(group.height(), group.barHeight());
            QVERIFY(group.currentMessageHeight() > 0);
            group.setFolded(false);
            QTRY_COMPARE(group.height(), host.height());
            group.clearMessages();
            QCOMPARE(group.count(), 0);
            QVERIFY(!group.currentMessage());
            QVERIFY(group.folded());
        }
        group.showMessage(RibbonMessageBar::Success, "Ready");
        group.showMessage(RibbonMessageBar::Warning, "Retry")->dismiss();
        QTRY_COMPARE(group.count(), 1);
        QCOMPARE(group.currentMessage()->text(), QStringLiteral("Ready"));
    }

    void conversation()
    {
        RibbonMessageListView list;
        list.setFixedSize(280, 140);
        list.autoScrollToBottom = true;
        list.animationTime = 50;
        list.show();
        for (int i = 0; i < 5; ++i)
            list.append("Author", "Hello", i % 2);
        QCOMPARE(list.count(), 5);
        QTRY_VERIFY(list.verticalScrollBar()->maximum() > 0);
        QTRY_COMPARE(list.verticalScrollBar()->value(), list.verticalScrollBar()->maximum());
        list.scrollToUp();
        QCOMPARE(list.verticalScrollBar()->value(), 0);
        list.clearMessages();
        QCOMPARE(list.count(), 0);
    }

    void popupBeforeHost()
    {
        QWidget host;
        RibbonPopupDialog dialog(&host);
        host.show();
        QVERIFY(!dialog.isVisible());
        dialog.open();
        QTRY_VERIFY(dialog.isVisible());
        dialog.hide();
        QVERIFY(dialog.contentWidget());
    }

    void dialogAndPopup()
    {
        QWidget host;
        host.resize(760, 540);
        host.show();
        RibbonPopupDialog dialog(&host);
        dialog.setButtonFlags(RibbonPopupDialog::NeutralButton | RibbonPopupDialog::PositiveButton);
        dialog.setPositiveText("Save");
        dialog.setMessage("Save changes?");
        QSignalSpy accepted(&dialog, &RibbonPopupDialog::positiveClicked);
        QSignalSpy opened(&dialog, &RibbonPopup::opened);
        dialog.open();
        QTRY_COMPARE(opened.count(), 1);
        QCOMPARE(dialog.geometry(), host.rect());
        for (auto *button : dialog.findChildren<RibbonButton *>())
            if (button->text() == QStringLiteral("Save"))
                button->click();
        QCOMPARE(accepted.count(), 1);
        QTRY_VERIFY(!dialog.isVisible());
        dialog.open();
        QTest::keyClick(&dialog, Qt::Key_Escape);
        QTRY_VERIFY(!dialog.isVisible());
        RibbonPopup popup(&host);
        QPointer<QLabel> content = new QLabel;
        popup.showContent(content, {{"text", "Preview"}});
        QCOMPARE(content->text(), QStringLiteral("Preview"));
        QTest::mouseClick(&popup, Qt::LeftButton, Qt::NoModifier, QPoint(5, 5));
        QTRY_VERIFY(!content);
    }

    void tourLifecycle()
    {
        QWidget host;
        host.resize(760, 540);
        QWidget target(&host);
        target.setGeometry(60, 440, 180, 40);
        host.show();
        RibbonTour tour(&host);
        auto *late = tour.addStep(nullptr, "Async", "Waiting");
        auto *first = tour.addStep(&target, "Title", "First");
        auto *second = tour.addStep(&target, "Title", "Second");
        QString events;
        for (auto *item : {late, first, second}) {
            const QString key = item == late ? "A" : item == first ? "B" : "C";
            connect(item, &RibbonTourItem::entered, &tour, [&, key] { events += key; });
            connect(item, &RibbonTourItem::exited, &tour, [&, key] { events += key.toLower(); });
        }
        QSignalSpy opened(&tour, &RibbonTour::opened);
        tour.open();
        QTRY_COMPARE(opened.count(), 1);
        QVERIFY(events.isEmpty());
        tour.next();
        late->setTarget(&host);
        QCOMPARE(tour.currentTarget(), &target);
        tour.next();
        tour.previous();
        QCOMPARE(events, QStringLiteral("BbCcB"));
        tour.refresh(10);
        tour.closeContent();
        QTRY_VERIFY(!tour.isVisible());
        QCOMPARE(events, QStringLiteral("BbCcBb"));
        tour.useHighlightOrRect = false;
        tour.open();
        QTRY_COMPARE(events, QStringLiteral("BbCcBbA"));
        tour.closeContent();
        QCOMPARE(events, QStringLiteral("BbCcBbAa"));
    }

    void delayedTooltip()
    {
        QWidget anchor;
        anchor.show();
        RibbonToolTip tip(&anchor);
        tip.delay = 20;
        tip.setText("Save");
        QEvent enter(QEvent::Enter);
        QApplication::sendEvent(&anchor, &enter);
        QTRY_VERIFY(tip.isVisible());
        QEvent leave(QEvent::Leave);
        QApplication::sendEvent(&anchor, &leave);
        QVERIFY(!tip.isVisible());
    }

    void splash()
    {
        QWidget home;
        RibbonSplashScreen splash;
        splash.delayMS = 40;
        splash.releaseContentOnFinish = true;
        QSignalSpy done(&splash, &RibbonSplashScreen::finished);
        splash.start(&home);
        splash.showLoadingLog("Loading documents");
        auto *content = qobject_cast<RibbonSplashScreenContent *>(splash.contentWidget());
        QVERIFY(content);
        QCOMPARE(content->logText(), QStringLiteral("Loading documents"));
        QVERIFY(!home.isVisible());
        QTRY_COMPARE(done.count(), 1);
        QVERIFY(home.isVisible());
        QVERIFY(!splash.isVisible());
        QVERIFY(!splash.contentWidget());
    }
};

QTEST_MAIN(OverlayTest)
#include "overlays.moc"
