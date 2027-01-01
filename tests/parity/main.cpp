#include <RibbonUIQML/ribbonqml.h>
#include <QtQuickTest/quicktest.h>

class Setup : public QObject
{
    Q_OBJECT
public slots:
    void applicationAvailable() { RibbonUIQML::registerWindowTypes(); }
};

QUICK_TEST_MAIN_WITH_SETUP(ribbonvisual, Setup)
#include "main.moc"
