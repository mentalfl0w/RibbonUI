#include <RibbonUICore/ribboncommand.h>
#include <RibbonUICore/ribbonstyle.h>
#include <QAction>
#include <QApplication>
#include <QCommandLineParser>
#include <QDateTime>
#include <QDebug>
#include <QDialog>
#include <QFileDialog>
#include <QFontInfo>
#include <QHBoxLayout>
#include <QLabel>
#include <QMainWindow>
#include <QMessageBox>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickItem>
#include <QQuickWidget>
#include <QSaveFile>
#include <QStatusBar>
#include <QTextEdit>
#include <QTextTable>
#include <QTimer>
#include <functional>

using RibbonUICore::Icon;

static void applyPalette(QMainWindow &window, QTextEdit &editor, bool dark, const QColor &accent)
{
    const auto colors = RibbonUICore::Palette::forAccent(dark, accent);
    auto palette = window.palette();
    palette.setColor(QPalette::Window, colors.canvas);
    palette.setColor(QPalette::WindowText, colors.muted);
    palette.setColor(QPalette::Base, colors.panel);
    palette.setColor(QPalette::Text, colors.ink);
    palette.setColor(QPalette::Highlight, colors.selection);
    palette.setColor(QPalette::HighlightedText, colors.ink);
    window.setPalette(palette);
    // A plain QFrame uses WindowText for its single-pixel paper outline.
    palette.setColor(QPalette::WindowText, colors.stroke);
    editor.setPalette(palette);
}

// The native editor and the Quick toolbar share a seed, not a process-wide style.
class EditorTheme : public QObject {
    Q_OBJECT
public:
    EditorTheme(QMainWindow &window, QTextEdit &editor) : m_window(window), m_editor(editor) {}
    Q_INVOKABLE void sync(bool dark, const QColor &accent) {
        applyPalette(m_window, m_editor, dark, accent);
    }
private:
    QMainWindow &m_window;
    QTextEdit &m_editor;
};

// Repeater delegates may have different QObject and visual parents.
static QQuickItem *control(QQuickItem *item, const QString &name)
{
    if (item->objectName() == name)
        return item;
    for (auto *child : item->childItems())
        if (auto *match = control(child, name))
            return match;
    return nullptr;
}

// Exercise the loaded Quick controls, including the asynchronously loaded tabs.
static void smoke(QMainWindow &window, QQuickItem *root, QTextEdit *editor, const QString &path)
{
    auto *timer = new QTimer(&window);
    QObject::connect(timer, &QTimer::timeout, &window, [=, &window, step = 0,
                     dark = root->property("dark").toBool()]() mutable {
        const auto click = [root](const char *name) {
            auto *button = control(root, name);
            return button && button->isEnabled() && QMetaObject::invokeMethod(button, "clicked");
        };
        const auto page = root->property("page").toInt();
        bool ok = false;
        switch (++step) {
        case 1: {
            const int weight = editor->fontWeight();
            ok = page == 0 && click("bold") && editor->fontWeight() != weight
                 && click("bold") && editor->fontWeight() == weight
                 && QMetaObject::invokeMethod(root, "selectPage", Q_ARG(QVariant, QVariant(1)));
            break;
        }
        case 2:
            ok = page == 1 && click("night");
            break;
        case 3:
            ok = root->property("dark").toBool() != dark
                 && RibbonUICore::isDarkPalette(editor->palette()) != dark
                 && click("night")
                 && QMetaObject::invokeMethod(root, "selectPage", Q_ARG(QVariant, QVariant(0)));
            break;
        case 4: {
            const QColor seed("#217346");
            ok = QMetaObject::invokeMethod(root, "applyColor", Q_ARG(QVariant, QVariant(seed)))
                 && editor->palette().color(QPalette::Highlight) == RibbonUICore::Palette::forAccent(dark, seed).selection;
            break;
        }
        case 5:
            ok = QMetaObject::invokeMethod(root, "resetColors")
                 && editor->palette().color(QPalette::Highlight) == RibbonUICore::Palette::forAccent(dark, {}).selection;
            break;
        case 6:
            ok = page == 0 && root->property("dark").toBool() == dark
                 && RibbonUICore::isDarkPalette(editor->palette()) == dark
                 && window.grab().save(path, "PNG");
            if (ok) {
                qInfo() << "Widget host smoke passed on Qt" << qVersion() << path;
                QApplication::quit();
            }
            break;
        }
        if (!ok) {
            qCritical() << "Widget host check failed at step" << step << "page" << page;
            QApplication::exit(1);
        }
    });
    timer->start(650);
}

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    QCommandLineParser parser;
    parser.addHelpOption();
    parser.addOption({"import-root", "Directory containing RibbonUIQML/qmldir.", "directory", RIBBONUI_IMPORT_ROOT});
    parser.addOption({"dark", "Start in dark mode."});
    parser.addOption({"smoke", "Verify the editor and save a window capture.", "PNG"});
    parser.process(app);

    // Both the actions and the engine must outlive the view.
    QObject actions;
    QQmlApplicationEngine engine;
    QMainWindow window;
    window.setWindowTitle("滨海步道观察手记  ·  RibbonUI");
    window.setMinimumSize(480, 380);
    window.resize(1024, 680);
    auto *page = new QWidget;
    window.setCentralWidget(page);
    auto *layout = new QHBoxLayout(page);
    layout->setContentsMargins(18, 8, 18, 10);
    auto *editor = new QTextEdit;
    layout->addStretch();
    layout->addWidget(editor, 1);
    layout->addStretch();
    editor->setMaximumWidth(816);
    editor->setFrameShape(QFrame::Box);
    editor->setFrameShadow(QFrame::Plain);
    editor->setLineWidth(1);
    editor->document()->setDocumentMargin(48);
    QFont documentFont = editor->font();
    documentFont.setFamilies({"Microsoft YaHei", "PingFang SC", "Noto Sans CJK SC", documentFont.family()});
    editor->setFont(QFont(QFontInfo(documentFont).family(), 12));
    editor->setHtml(R"(
        <h1 style="font-size:23pt; margin-bottom:16px">滨海步道观察手记</h1>
        <p style="font-size:12pt">清晨六点，潮水退到栈桥尽头。沙滩上留着细密的波纹，几行鸟爪印从水边伸向芦苇丛。</p>
        <h2 style="font-size:15pt; margin-top:24px">栈桥以北</h2>
        <p style="font-size:12pt">一只白鹭落在木桩上。阳光越过防波堤，另三只从浅滩起飞，沿着岸线向北飞去。</p>
        <h2 style="font-size:15pt; margin-top:24px">下次记录</h2>
        <p style="font-size:12pt">涨潮前一小时回到原处，对照同一机位的照片，记录木桩露出水面的高度。</p>
    )");
    editor->moveCursor(QTextCursor::NextBlock);
    auto *position = new QLabel;
    window.statusBar()->addWidget(position);
    window.statusBar()->setSizeGripEnabled(false);

    QVariantMap commands;
    auto add = [&](const char *id, const QString &label, Icon icon, std::function<void(bool)> callback,
                   bool checkable = false, QKeySequence shortcut = {}) {
        RibbonUICore::Command command(id, label, icon);
        command.checkable = checkable;
        command.shortcut = shortcut;
        auto *action = new QAction(&actions);
        command.applyTo(*action);
        window.addAction(action);
        QObject::connect(action, &QAction::triggered, editor, [editor, callback](bool checked) {
            callback(checked);
            editor->setFocus();
        });
        auto data = command.toVariantMap();
        data.insert("action", QVariant::fromValue<QObject *>(action));
        commands.insert(id, data);
        return action;
    };

    EditorTheme editorTheme(window, *editor);
    auto *night = add("night", "深色模式", Icon::WeatherMoon, [](bool) {}, true);
    night->setChecked(parser.isSet("dark"));
    add("theme", "主题", Icon::Color, [&](bool) {
        QDialog dialog(&window);
        dialog.setPalette(window.palette());
        dialog.setWindowTitle(QStringLiteral("主题中心"));
        auto *box = new QHBoxLayout(&dialog);
        auto *view = new QQuickWidget(&engine, &dialog);
        view->setResizeMode(QQuickWidget::SizeRootObjectToView);
        view->setSource(QUrl("qrc:/widgethost/ThemePanel.qml"));
        if (!view->rootObject())
            return;
        box->addWidget(view);
        dialog.setMinimumSize(480, 360);
        dialog.resize(660, 380);
        dialog.exec();
    });

    add("paste", "粘贴", Icon::ClipboardPaste, [=](bool) { editor->paste(); }, false, QKeySequence::Paste);
    auto *copy = add("copy", "复制", Icon::Copy, [=](bool) { editor->copy(); }, false, QKeySequence::Copy);
    auto *cut = add("cut", "剪切", Icon::Cut, [=](bool) { editor->cut(); }, false, QKeySequence::Cut);
    auto *undo = add("undo", "撤销", Icon::ArrowUndo, [=](bool) { editor->undo(); }, false, QKeySequence::Undo);
    auto *redo = add("redo", "重做", Icon::ArrowRedo, [=](bool) { editor->redo(); }, false, QKeySequence::Redo);
    auto *bold = add("bold", "加粗", Icon::TextBold, [=](bool on) {
        editor->setFontWeight(on ? QFont::Bold : QFont::Normal);
    }, true, QKeySequence::Bold);
    auto *italic = add("italic", "斜体", Icon::TextItalic, [=](bool on) { editor->setFontItalic(on); }, true, QKeySequence::Italic);
    auto *underline = add("underline", "下划线", Icon::TextUnderline, [=](bool on) { editor->setFontUnderline(on); }, true, QKeySequence::Underline);
    auto *strike = add("strike", "删除线", Icon::TextStrikethrough, [=](bool on) {
        QTextCharFormat format;
        format.setFontStrikeOut(on);
        editor->mergeCurrentCharFormat(format);
    }, true);

    auto align = [&](const char *id, const QString &label, Icon icon, Qt::Alignment mode) {
        return add(id, label, icon, [=](bool) { editor->setAlignment(mode); }, true);
    };
    auto *left = align("left", "左对齐", Icon::TextAlignLeft, Qt::AlignLeft);
    auto *center = align("center", "居中", Icon::TextAlignCenter, Qt::AlignHCenter);
    auto *right = align("right", "右对齐", Icon::TextAlignRight, Qt::AlignRight);
    auto *justify = align("justify", "两端对齐", Icon::TextAlignJustify, Qt::AlignJustify);
    auto style = [&](const char *id, const QString &label, Icon icon, int size) {
        return add(id, label, icon, [=](bool) {
            QTextCursor cursor = editor->textCursor();
            if (!cursor.hasSelection())
                cursor.select(QTextCursor::BlockUnderCursor);
            QTextCharFormat format;
            format.setFontPointSize(size);
            format.setFontWeight(size > 12 ? QFont::Bold : QFont::Normal);
            if (cursor.hasSelection())
                cursor.setCharFormat(format);
            else
                editor->setCurrentCharFormat(format);
        }, true);
    };
    auto *title = style("title", "标题", Icon::TextHeader1, 23);
    auto *subtitle = style("subtitle", "小标题", Icon::TextHeader2, 15);
    auto *body = style("body", "正文", Icon::TextParagraph, 12);
    add("clear", "清除格式", Icon::TextClearFormatting, [=](bool) {
        editor->setCurrentCharFormat(QTextCharFormat());
    });

    add("date", "日期", Icon::Calendar, [=](bool) { editor->insertPlainText(QDate::currentDate().toString(Qt::ISODate)); });
    add("time", "时间", Icon::Clock, [=](bool) { editor->insertPlainText(QTime::currentTime().toString("hh:mm")); });
    add("bullets", "项目符号", Icon::TextBulletList, [=](bool) { editor->textCursor().createList(QTextListFormat::ListDisc); });
    add("numbers", "编号", Icon::TextNumberListLtr, [=](bool) { editor->textCursor().createList(QTextListFormat::ListDecimal); });
    add("table", "插入表格", Icon::Table, [=](bool) { editor->textCursor().insertTable(3, 3); });
    auto *row = add("row", "追加行", Icon::TableInsertRow, [=](bool) {
        if (auto *table = editor->textCursor().currentTable())
            table->appendRows(1);
    });

    add("save", "另存为", Icon::Save, [&](bool) {
        const QString name = QFileDialog::getSaveFileName(&window, "另存为", "观察手记.html", "HTML (*.html)");
        if (name.isEmpty())
            return;
        QSaveFile file(name);
        const auto html = editor->toHtml().toUtf8();
        if (!file.open(QFile::WriteOnly) || file.write(html) != html.size() || !file.commit())
            QMessageBox::warning(&window, "保存失败", file.errorString());
        else
            window.statusBar()->showMessage("已保存  " + name, 3000);
    }, false, QKeySequence::SaveAs);

    auto sync = [=]() {
        const auto cursor = editor->textCursor();
        copy->setEnabled(cursor.hasSelection());
        cut->setEnabled(cursor.hasSelection());
        undo->setEnabled(editor->document()->isUndoAvailable());
        redo->setEnabled(editor->document()->isRedoAvailable());
        row->setEnabled(cursor.currentTable());
        bold->setChecked(editor->fontWeight() >= QFont::Bold);
        italic->setChecked(editor->fontItalic());
        underline->setChecked(editor->fontUnderline());
        strike->setChecked(editor->currentCharFormat().fontStrikeOut());
        const auto font = editor->currentFont();
        title->setChecked(font.pointSizeF() == 23 && font.bold());
        subtitle->setChecked(font.pointSizeF() == 15 && font.bold());
        body->setChecked(font.pointSizeF() == 12);
        const auto alignment = editor->alignment();
        left->setChecked(alignment.testFlag(Qt::AlignLeft));
        center->setChecked(alignment.testFlag(Qt::AlignHCenter));
        right->setChecked(alignment.testFlag(Qt::AlignRight));
        justify->setChecked(alignment.testFlag(Qt::AlignJustify));
        position->setText(QString("    第 %1 段    第 %2 列      %3 个字符")
                          .arg(cursor.blockNumber() + 1).arg(cursor.positionInBlock() + 1)
                          .arg(editor->document()->characterCount() - 1));
    };
    QObject::connect(editor, &QTextEdit::cursorPositionChanged, editor, sync);
    QObject::connect(editor, &QTextEdit::selectionChanged, editor, sync);
    QObject::connect(editor, &QTextEdit::textChanged, editor, sync);
    QObject::connect(editor, &QTextEdit::currentCharFormatChanged, editor, sync);
    for (auto *action : window.actions())
        QObject::connect(action, &QAction::triggered, editor, sync);
    sync();

    auto *quick = new QQuickWidget(&engine, &window);
    const QString root = parser.value("import-root");
    if (!root.isEmpty())
        engine.addImportPath(root);
    quick->rootContext()->setContextProperty("hostCommands", commands);
    quick->rootContext()->setContextProperty("hostEditor", editor);
    quick->rootContext()->setContextProperty("editorTheme", &editorTheme);
    quick->setResizeMode(QQuickWidget::SizeRootObjectToView);
    quick->setSource(QUrl("qrc:/widgethost/Toolbar.qml"));
    auto *bar = quick->rootObject();
    if (!bar)
        return 2;
    auto syncFont = [=]() { bar->setProperty("selectionFont", editor->currentFont()); };
    QObject::connect(editor, &QTextEdit::currentCharFormatChanged, bar, syncFont);
    syncFont();
    window.setMenuWidget(quick);
    auto resizeBar = [=]() { quick->setFixedHeight(qRound(bar->implicitHeight())); };
    QObject::connect(bar, &QQuickItem::implicitHeightChanged, quick, resizeBar);
    resizeBar();
    window.show();
    editor->setFocus();
    if (parser.isSet("smoke"))
        smoke(window, bar, editor, parser.value("smoke"));
    return app.exec();
}

#include "main.moc"
