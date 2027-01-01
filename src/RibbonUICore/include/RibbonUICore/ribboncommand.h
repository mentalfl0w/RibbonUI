#ifndef RIBBONCOMMAND_H
#define RIBBONCOMMAND_H

#include <RibbonUICore/ribbonicons.h>
#include <QKeySequence>
#include <QString>
#include <QVariantMap>

namespace RibbonUICore {

// A portable command description, not another action dispatcher. The host
// owns the action and its shortcut. On QAction::changed refresh the snapshot.
struct Command
{
    QString id;
    QString text;
    quint16 iconSource = 0;
    QKeySequence shortcut;
    bool enabled = true;
    bool checkable = false;
    bool checked = false;

    Command() = default;
    Command(const QString &id, const QString &text, Icon icon = Icon::NoIcon)
        : id(id), text(text), iconSource(codepoint(icon)) {}
    Command(const QString &id, const QString &text, FilledIcon icon)
        : id(id), text(text), iconSource(codepoint(icon)) {}

    QVariantMap toVariantMap() const
    {
        return {{QStringLiteral("id"), id},
                {QStringLiteral("text"), text},
                {QStringLiteral("iconSource"), int(iconSource)},
                {QStringLiteral("shortcut"), shortcut.toString(QKeySequence::NativeText)},
                {QStringLiteral("enabled"), enabled},
                {QStringLiteral("checkable"), checkable},
                {QStringLiteral("checked"), checkable && checked}};
    }

    // Templates keep QAction's Qt 5 Widgets dependency on the caller's side.
    // Leave QAction::data and its native QIcon intact.
    template<typename Action>
    void applyTo(Action &action) const
    {
        action.setObjectName(id);
        action.setText(text);
        action.setProperty("ribbonIconSource", int(iconSource));
        action.setShortcut(shortcut);
        action.setEnabled(enabled);
        action.setCheckable(checkable);
        action.setChecked(checkable && checked);
    }

    template<typename Action>
    static Command fromAction(const Action &action)
    {
        Command result;
        result.id = action.objectName();
        result.text = action.text();
        result.iconSource = action.property("ribbonIconSource").toUInt();
        result.shortcut = action.shortcut();
        result.enabled = action.isEnabled();
        result.checkable = action.isCheckable();
        result.checked = result.checkable && action.isChecked();
        return result;
    }
};

} // namespace RibbonUICore

#endif // RIBBONCOMMAND_H
