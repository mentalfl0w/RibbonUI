#include "ui_RibbonDesignerPreview.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QWidget window;
    Ui::RibbonDesignerPreview preview;
    preview.setupUi(&window);
    window.show();
    return app.exec();
}
