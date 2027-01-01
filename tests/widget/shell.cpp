#include <RibbonUIWidget/ribbonshell.h>
#include <RibbonUIWidget/ribbonwidgettheme.h>
#include <RibbonUIWidget/ribbonoverlays.h>

#include <QLabel>
#include <QScrollBar>
#include <QtTest>

using namespace RibbonUIWidget;

class ShellTest : public QObject
{
    Q_OBJECT
private slots:
    void windowFrame()
    {
        RibbonWindow window;
        window.setWindowTitle(QStringLiteral("RibbonUI"));
        setWidgetTheme(&window, false, true);
        auto tabs = new RibbonTabBar;
        auto page = new RibbonTabPage;
        page->setTitle("Home");
        auto group = new RibbonTabGroup;
        group->setText("Clipboard");
        group->contentLayout()->addWidget(new QLabel("Paste"));
        page->addGroup(group);
        tabs->addPage(page);
        window.setTabBar(tabs);
        auto view = new RibbonView;
        window.setView(view);
        window.setBottomBar(new RibbonBottomBar);
        window.show();
        QTRY_VERIFY(window.isVisible());
        QCOMPARE(window.borderWidth(), 1);
        QCOMPARE(window.titleBar()->height(), 30);
        QCOMPARE(window.titleBar()->y(), 1);
        QCOMPARE(window.bottomBar()->height(), 25);
        QCOMPARE(window.bottomBar()->geometry().bottom(), window.height() - 2);
        QCOMPARE(tabs->height(), 200);
        QVERIFY(view->height() > 0);
        const auto shot = window.grab().toImage();
        QCOMPARE(shot.pixelColor(0, shot.height()/2), shot.pixelColor(shot.width()-1, shot.height()/2));
        QCOMPARE(shot.pixelColor(0, shot.height()/2), shot.pixelColor(shot.width()/2, 0));
        QCOMPARE(shot.pixelColor(0, shot.height()/2), shot.pixelColor(shot.width()/2, shot.height()-1));
        if (window.borderRadius() > 0) {
            QVERIFY(shot.hasAlphaChannel());
            for (int x : {0, shot.width() - 1}) {
                for (int y : {0, shot.height() - 1})
                    QCOMPARE(shot.pixelColor(x, y).alpha(), 0);
            }
        }
        const QColor blue("#2C59B7");
        setWidgetTheme(&window, true, true, blue);
        const auto darkShot = window.grab().toImage();
        const QColor darkBorder = widgetPalette(&window).windowBorder;
        QCOMPARE(darkShot.pixelColor(darkShot.width() / 2, 0), darkBorder);
        window.showMaximized();
        QTRY_COMPARE(window.borderWidth(), 0);
        QCOMPARE(window.borderRadius(), 0);
        QTRY_COMPARE(window.titleBar()->y(), 0);
        window.showNormal();
        QTRY_COMPARE(window.borderWidth(), 1);
        QTRY_COMPARE(window.titleBar()->y(), 1);
        const auto restored = window.grab().toImage();
        QCOMPARE(restored.pixelColor(restored.width() / 2, 0), darkBorder);
        if (window.borderRadius() > 0)
            QCOMPARE(restored.pixelColor(0, 0).alpha(), 0);
        window.showFullScreen();
        QTRY_COMPARE(window.borderWidth(), 0);
        QCOMPARE(window.borderRadius(), 0);
        QTRY_COMPARE(window.titleBar()->y(), 0);
        QTRY_COMPARE(window.bottomBar()->geometry().bottom(), window.height() - 1);
        window.showNormal();
        QTRY_COMPARE(window.borderWidth(), 1);
        QTRY_COMPARE(window.titleBar()->y(), 1);
        QTRY_COMPARE(window.bottomBar()->geometry().bottom(), window.height() - 2);
        setWidgetTheme(&window, true, false);
        QCOMPARE(window.borderWidth(), 0);
        QCOMPARE(tabs->height(), 180);
        QVERIFY(view->backgroundVisible());
    }

    void notificationAnchors()
    {
        RibbonWindow window;
        auto *tabs = new RibbonTabBar;
        auto *group = new RibbonMessageBarGroup;
        auto *paper = new RibbonView;
        group->animationTime = 0;
        window.setTabBar(tabs);
        window.setMessageBar(group);
        window.setView(paper);
        setWidgetTheme(&window, true, true);
        window.show();
        group->showMessage(RibbonMessageBar::Info, "First");
        group->showMessage(RibbonMessageBar::Error, "Second");
        QTRY_COMPARE(group->y(), tabs->geometry().bottom() + 1 - 10);
        QTRY_COMPARE(paper->y(), group->y() + group->currentMessageHeight());
        group->setFolded(false);
        QTRY_COMPARE(group->y(), tabs->geometry().bottom() + 1);
        QTRY_COMPARE(paper->y(), group->y());
        group->clearMessages();
        QTRY_COMPARE(group->height(), 0);
    }

    void pageLifetime()
    {
        QWidget host;
        host.resize(670, 200);
        RibbonTabBar tabs(&host);
        tabs.resize(670, 200);
        setWidgetTheme(&tabs, false, true);
        for (int i = 0; i < 4; ++i) {
            auto page = new RibbonTabPage;
            page->setPreloadDelay(35);
            page->setTitle(QString::number(i));
            page->addGroupFactory([](QWidget *parent) {
                auto group = new RibbonTabGroup(parent);
                group->setText("Font");
                group->setShowOpenExternal(true);
                return group;
            });
            tabs.addPage(page);
        }
        host.show();
        QVERIFY(tabs.page(0)->getItem(0));
        QTRY_VERIFY(tabs.page(1)->getItem(0));
        QVERIFY(!tabs.page(2)->getItem(0));
        QVERIFY(!tabs.page(1)->animationsActive());
        tabs.button(2)->click();
        QCOMPARE(tabs.currentIndex(), 2);
        QVERIFY(tabs.page(2)->getItem(0));
        QTRY_VERIFY(!tabs.page(0)->getItem(0));
        tabs.page(2)->setTitle("Insert");
        QCOMPARE(tabs.button(2)->text(), QStringLiteral("Insert"));
        tabs.button(2)->click();
        QVERIFY(tabs.isFolded());
        QTRY_VERIFY(tabs.height() < 60);
        tabs.button(2)->click();
        QTRY_COMPARE(tabs.height(), 200);
        tabs.deletePage(1);
        QCOMPARE(tabs.currentIndex(), 1);
        QCOMPARE(tabs.button(1)->text(), QStringLiteral("Insert"));
        QCOMPARE(tabs.count(), 3);
        tabs.deletePage(1);
        QVERIFY(tabs.button(1)->isChecked());
    }

    void closeConfirmation()
    {
        RibbonWindow window;
        window.setConfirmedQuit(true);
        window.show();
        QVERIFY(!window.close());
        auto prompt = window.findChild<RibbonPopupDialog *>();
        QVERIFY(prompt);
        QTRY_VERIFY(prompt->isVisible());
        QVERIFY(window.isVisible());
        prompt->closeContent();
        QTRY_VERIFY(!prompt->isVisible());
        window.setConfirmedQuit(false);
        QVERIFY(window.close());
    }

    void navigation()
    {
        QWidget host;
        host.resize(640, 480);
        RibbonBackStageView view(&host);
        setWidgetTheme(&host, false, true);
        view.addPage("Home", new RibbonBackStagePage, RibbonBackStageView::Head);
        view.addPageFactory("Open", [](QWidget *parent) { return new RibbonBackStagePage(parent); });
        auto action = new RibbonBackStageMenuItem;
        action->setText("Print");
        view.addItem(action, nullptr, RibbonBackStageView::Tail);
        QSignalSpy clicks(action, &QAbstractButton::clicked);
        host.show();
        view.open();
        QTRY_VERIFY(view.page(0)->isVisible());
        QVERIFY(view.page(1));
        view.item(1)->click();
        QTRY_VERIFY(!view.page(0)->isVisible());
        QVERIFY(view.page(1)->isVisible());
        action->click();
        QCOMPARE(clicks.size(), 1);
        QCOMPARE(view.currentIndex(), 1);
        host.resize(800, 480);
        QTRY_COMPARE(view.width(), 800);
        QTest::keyClick(&view, Qt::Key_Escape);
        QTRY_VERIFY(view.isHidden());
    }
};

QTEST_MAIN(ShellTest)
#include "shell.moc"
