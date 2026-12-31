#include <ribbonwidgets.h>
#include <QApplication>
#include <QTimer>

using namespace Ribbon;

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    RibbonWindow window;
    window.setWindowTitle(QObject::tr("Document — RibbonUI"));
    window.resize(1040, 760);
    auto *tabs = new RibbonTabBar;
    auto *home = new RibbonTabPage;
    home->setTitle(QObject::tr("Home"));
    auto *clipboard = new RibbonTabGroup;
    clipboard->setText(QObject::tr("Clipboard"));
    auto *format = new RibbonTabGroup;
    format->setText(QObject::tr("Font"));
    auto *colors = new RibbonTabGroup;
    colors->setText(QObject::tr("Text color"));
    auto *palette = new RibbonSwatchColorPicker;
    palette->setColors(palette->colors().mid(0, 40));
    colors->contentLayout()->addWidget(palette);
    auto *paper = new RibbonPaperView;
    auto *editor = new RibbonText;
    editor->setReadOnly(false);
    editor->setMinimumHeight(540);
    editor->setHtml(QObject::tr("<h1>Design review</h1><p>Select some text to change its font, size or color.</p>"));
    paper->pageLayout()->setContentsMargins(48, 40, 48, 32);
    paper->pageLayout()->addWidget(editor);
    auto addButton = [](RibbonTabGroup *group, Icon icon, const QString &label) {
        auto *button = new RibbonButton;
        button->setIconSource(codepoint(icon));
        button->setShowBg(false);
        button->setToolTip(label);
        button->setAccessibleName(label);
        button->setFixedSize(36, 32);
        group->contentLayout()->addWidget(button);
        return button;
    };
    QObject::connect(addButton(clipboard, Icon::ClipboardPaste, QObject::tr("Paste")), &RibbonButton::clicked, editor, &QTextEdit::paste);
    QObject::connect(addButton(clipboard, Icon::Copy, QObject::tr("Copy")), &RibbonButton::clicked, editor, &QTextEdit::copy);
    QObject::connect(addButton(clipboard, Icon::Cut, QObject::tr("Cut")), &RibbonButton::clicked, editor, &QTextEdit::cut);
    auto *family = new RibbonComboBox;
    family->addItems({"Arial", "Georgia", "Verdana", "Times New Roman", "Courier New"});
    format->contentLayout()->addWidget(family);
    QObject::connect(family, &QComboBox::currentTextChanged, editor, &QTextEdit::setFontFamily);
    auto *size = new RibbonSpinBox;
    size->setRange(6, 96);
    size->setValue(12);
    size->setFixedWidth(70);
    format->contentLayout()->addWidget(size);
    QObject::connect(size, qOverload<int>(&QSpinBox::valueChanged), editor, &QTextEdit::setFontPointSize);
    auto *bold = addButton(format, Icon::TextBold, QObject::tr("Bold"));
    auto *italic = addButton(format, Icon::TextItalic, QObject::tr("Italic"));
    auto *underline = addButton(format, Icon::TextUnderline, QObject::tr("Underline"));
    for (auto *button : {bold, italic, underline})
        button->setCheckable(true);
    QObject::connect(bold, &RibbonButton::clicked, editor, [editor](bool on) {
        editor->setFontWeight(on ? QFont::Bold : QFont::Normal);
    });
    QObject::connect(italic, &RibbonButton::clicked, editor, &QTextEdit::setFontItalic);
    QObject::connect(underline, &RibbonButton::clicked, editor, &QTextEdit::setFontUnderline);
    QObject::connect(palette, &RibbonSwatchColorPicker::activated, editor, &QTextEdit::setTextColor);
    home->addGroup(clipboard);
    home->addGroup(format);
    home->addGroup(colors);
    tabs->addPage(home);

    auto *insert = new RibbonTabPage;
    insert->setTitle(QObject::tr("Insert"));
    auto *insertGroup = new RibbonTabGroup;
    insertGroup->setText(QObject::tr("Date"));
    auto *date = new RibbonDatePicker;
    insertGroup->contentLayout()->addWidget(date);
    auto *addDate = addButton(insertGroup, Icon::Calendar, QObject::tr("Insert date"));
    QObject::connect(addDate, &RibbonButton::clicked, editor, [date, editor] {
        editor->insertPlainText(date->currentDate().toString(Qt::ISODate));
    });
    insert->addGroup(insertGroup);
    tabs->addPage(insert);
    auto *status = new RibbonBottomBar;
    auto *count = new QLabel;
    status->leftContent()->addWidget(count);
    auto update = [editor, count] {
        count->setText(QObject::tr("%1 characters").arg(editor->toPlainText().size()));
    };
    QObject::connect(editor, &QTextEdit::textChanged, count, update);
    update();
    window.setTabBar(tabs);
    window.setView(paper);
    window.setBottomBar(status);
    tabs->setShowSettingsBtn(true);
    QObject::connect(tabs, &RibbonTabBar::settingsBtnClicked, &window, [&window] {
        window.popup()->showContent(new RibbonThemeCenter);
    });
    setWidgetTheme(&window, false, true);
    window.show();
    window.activateWindow();
    if (app.arguments().contains("--snapshot")) {
        QTimer::singleShot(500, &window, [&] { app.exit(window.grab().save("document.png") ? 0 : 1); });
    }
    return app.exec();
}
