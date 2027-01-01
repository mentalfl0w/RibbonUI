#include <RibbonUIWidget/ribbonwidgets.h>
#include <QStandardItemModel>
#include <QtTest>

using namespace RibbonUIWidget;

class VisualTest : public QObject
{
    Q_OBJECT
private slots:
    void objectAndIcon()
    {
        RibbonObject o;
        o.setProperty("title", QStringLiteral("Insert"));
        o.setPropertyNames({"title", "absent"});
        o.getPropertiesReady();
        QCOMPARE(o.properties().size(), 1);
        QCOMPARE(o.properties()["title"].toString(), QStringLiteral("Insert"));
        RibbonIcon icon;
        icon.setIconSource(RibbonUICore::codepoint(RibbonUICore::Icon::Add));
        icon.setFilled(true);
        icon.resize(32, 32);
        const auto before = icon.grab().toImage();
        icon.setIconSourceFilled(RibbonUICore::codepoint(RibbonUICore::FilledIcon::Add));
        QCOMPARE(icon.grab().toImage(), before);
        icon.setIconSourceFilled(RibbonUICore::codepoint(RibbonUICore::FilledIcon::Checkmark));
        QVERIFY(icon.grab().toImage() != before);
    }

    void themeScope()
    {
        QWidget root, separate;
        RibbonThemeCenter center(&root);
        RibbonCheckBox check(&root);
        setWidgetTheme(&root, true, true);
        QVERIFY(widgetDark(&check));
        QVERIFY(widgetModern(&check));
        QVERIFY(!center.applyAccent("#12zz00"));
        QVERIFY(center.applyAccent("#007e83"));
        QCOMPARE(widgetPalette(&check).accent, RibbonUICore::Palette::forAccent(true, QColor("#007e83")).accent);
        QVERIFY(!widgetAccent(&separate).isValid());
        center.resetColors();
        QCOMPARE(widgetPalette(&check).accent, RibbonUICore::Palette::dark().accent);
        center.setShowWindowBorder(false);
        QVERIFY(!center.showWindowBorder());
    }

    void roundedMask()
    {
        RibbonRectangle rect;
        rect.resize(100, 70);
        rect.setCornerRadii(24, 0, 12, 0);
        rect.setColor(QColor(20, 30, 40, 90));
        rect.setPadding(QMargins(2, 2, 2, 2));
        auto *content = rect.contentItem();
        content->setAutoFillBackground(true);
        auto pal = content->palette();
        pal.setColor(QPalette::Window, Qt::red);
        content->setPalette(pal);
        rect.show();
        QCoreApplication::processEvents();
        auto image = rect.grab().toImage();
        QVERIFY(image.pixelColor(3, 3) != QColor(Qt::red));
        QCOMPARE(image.pixelColor(96, 3), QColor(Qt::red));
        QCOMPARE(image.pixelColor(50, 35), QColor(Qt::red));
        rect.setClipToRadius(false);
        QCOMPARE(rect.grab().toImage().pixelColor(3, 3), QColor(Qt::red));
    }

    void blurLifetime()
    {
        RibbonBlur blur;
        blur.resize(120, 50);
        blur.setMaskOpacity(0);
        auto target = new QWidget;
        target->resize(120, 50);
        target->setStyleSheet("background:white");
        QWidget black(target);
        black.setStyleSheet("background:black");
        black.resize(60, 50);
        blur.setTarget(target);
        blur.setTargetRect(target->rect());
        blur.setBlurRadius(0);
        blur.show();
        QTRY_VERIFY(blur.effectActive());
        QTRY_VERIFY(blur.grab().toImage().pixelColor(57, 25).red() < 10);
        blur.setBlurRadius(20);
        QTRY_VERIFY(blur.grab().toImage().pixelColor(57, 25).red() > 10);
        blur.setMaskOpacity(1);
        QVERIFY(!blur.effectActive());
        QCOMPARE(blur.target(), target);
        black.setParent(nullptr);
        delete target;
        QVERIFY(!blur.target());
    }

    void progress()
    {
        RibbonProgressBar bar;
        bar.setShowText(false);
        bar.resize(bar.sizeHint());
        QSignalSpy changes(&bar, &RibbonProgressBar::valueChanged);
        bar.setValue(.5);
        bar.setValue(.5);
        QCOMPARE(changes.count(), 1);
        auto shot = bar.grab().toImage();
        QCOMPARE(shot.pixelColor(50, 3), widgetPalette(&bar).sliderFill);
        QCOMPARE(shot.pixelColor(150, 3), widgetPalette(&bar).progressTrack);
        bar.setValue(3);
        QCOMPARE(bar.value(), 1.);
        RibbonProgressRing ring;
        ring.setCenterInTextLabel(true);
        ring.setShowText(false);
        ring.setIndeterminate(true);
        ring.show();
        const auto initial = ring.grab().toImage();
        QTRY_VERIFY(ring.grab().toImage() != initial);
        RibbonBusyBar busy;
        busy.resize(204, 8);
        busy.show();
        const auto start = busy.grab().toImage();
        QTRY_VERIFY(busy.grab().toImage() != start);
        busy.setRunning(false);
        QVERIFY(!busy.running());
        RibbonBusyRing spin;
        spin.show();
        setWidgetTheme(&spin, true, true);
        QCOMPARE(spin.animationDuration(), 4000);
        spin.setRunning(false);
        spin.setAnimationDuration(200);
        QVERIFY(!spin.running());
    }

    void pagination()
    {
        RibbonPageIndicator pages;
        pages.setCount(50);
        pages.setCurrentIndex(22);
        QVERIFY(pages.layout()->count() < 16);
        QTest::keyClick(&pages, Qt::Key_Right);
        QCOMPARE(pages.currentIndex(), 23);
        pages.setCount(5);
        QCOMPARE(pages.currentIndex(), 4);
        pages.setShowPagination(false);
        QCOMPARE(pages.layout()->count(), 5);
        pages.setCount(0);
        QCOMPARE(pages.currentIndex(), -1);
    }

    void table()
    {
        RibbonTableView view;
        view.resize(400, 180);
        view.setColumnsData({"name", "price", "action"});
        view.setColumnsReadability({true, false, false});
        auto *model = view.model();
        QSignalSpy resets(model, &QAbstractItemModel::modelReset);
        view.appendRow({{"name", "A"}, {"price", 17}});
        QCOMPARE(resets.count(), 0);
        QCOMPARE(model->rowCount(), 2);
        QCOMPARE(model->columnCount(), 4);
        QCOMPARE(model->index(1, 0).data().toInt(), 0);
        QCOMPARE(model->index(0, 1).data().toString(), QString("name"));
        QVERIFY(!model->setData(model->index(1, 2), 19));
        QVERIFY(model->setData(model->index(1, 1), "B"));
        QCOMPARE(view.rowsData().at(0).toMap().value("name").toString(), QString("B"));
        view.setCellFactory("action", [](QWidget *parent, int, const QVariantMap &) { return new RibbonButton(parent); });
        view.show();
        QTRY_VERIFY(view.indexWidget(model->index(1, 3)));
        view.setShowHeader(false);
        view.setShowRowIndex(false);
        QCOMPARE(view.model(), model);
        QCOMPARE(model->index(0, 0).data().toString(), QString("B"));
        QCOMPARE(model->columnCount(), 3);
        view.clear();
        QCOMPARE(model->rowCount(), 0);
    }

    void paper()
    {
        RibbonPaperView paper;
        paper.resize(600, 300);
        paper.setPageHeight(1200);
        paper.show();
        QTRY_COMPARE(paper.pageWidth(), 420);
        QTRY_VERIFY(paper.scrollArea()->verticalScrollBar()->maximum() > 800);
        setWidgetTheme(&paper, true, true);
        QCOMPARE(paper.pageRadius(), 10);
        paper.setPageHeight(100);
        QTRY_COMPARE(paper.scrollArea()->verticalScrollBar()->maximum(), 0);
    }
};
QTEST_MAIN(VisualTest)
#include "visuals.moc"
