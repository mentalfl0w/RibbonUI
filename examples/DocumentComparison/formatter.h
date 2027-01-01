#pragma once

#include <QQuickTextDocument>
#include <QTextCursor>
#include <QTextDocument>

class DocumentFormatter : public QObject
{
    Q_OBJECT
public:
    Q_INVOKABLE void apply(QQuickTextDocument *document, int start, int end,
                           const QVariantMap &properties)
    {
        if (!document || !document->textDocument())
            return;
        QTextCursor cursor(document->textDocument());
        cursor.setPosition(start);
        cursor.setPosition(end, QTextCursor::KeepAnchor);
        if (!cursor.hasSelection())
            cursor.select(QTextCursor::WordUnderCursor);
        QTextCharFormat format;
        if (properties.contains("family"))
            format.setFontFamilies({properties.value("family").toString()});
        if (properties.contains("size"))
            format.setFontPointSize(properties.value("size").toDouble());
        if (properties.contains("bold"))
            format.setFontWeight(properties.value("bold").toBool() ? QFont::Bold : QFont::Normal);
        if (properties.contains("italic"))
            format.setFontItalic(properties.value("italic").toBool());
        if (properties.contains("underline"))
            format.setFontUnderline(properties.value("underline").toBool());
        if (properties.contains("color"))
            format.setForeground(properties.value("color").value<QColor>());
        cursor.mergeCharFormat(format);
    }
};
