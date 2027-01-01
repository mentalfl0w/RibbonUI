#include <RibbonUIWidget/ribbonwidgets.h>
#include <QtTest>

using namespace RibbonUIWidget;

class CoverageTest : public QObject
{
    Q_OBJECT
private slots:
    void instantiate_data()
    {
        QTest::addColumn<int>("id");
        int id = 0;
#define CHECK_NATIVE(Type) QTest::newRow(#Type) << id++;
#include "components.inc"
#undef CHECK_NATIVE
    }

    void instantiate()
    {
        QFETCH(int, id);
        int index = 0;
#define CHECK_NATIVE(Type) if (id == index++) { exercise<Type>(); return; }
#include "components.inc"
#undef CHECK_NATIVE
        QFAIL("No matching native class");
    }

private:
    template<class T> void exercise()
    {
        QWidget root;
        root.resize(640, 480);
        T component(&root);
        if constexpr (std::is_same<T, RibbonMessageBarGroup>::value) {
            component.animationTime = 0;
            component.showMessage(RibbonMessageBar::Info, QStringLiteral("RibbonUI"));
            QTRY_VERIFY(component.height() > 0);
        }
        QCOMPARE(QString::fromLatin1(component.metaObject()->className()).section("::", -1),
                 QString::fromLatin1(QTest::currentDataTag()));
        if constexpr (std::is_base_of<QWidget, T>::value) {
            component.resize(component.sizeHint().expandedTo(QSize(40, 24)));
            setWidgetTheme(&root, false, false);
            QVERIFY(!component.grab().isNull());
            setWidgetTheme(&root, true, true, QColor("#007e83"));
            QVERIFY(!component.grab().isNull());
        }
    }
};
QTEST_MAIN(CoverageTest)
#include "coverage.moc"
