#pragma once

#include <QStyledItemDelegate>
#include <QTableView>
#include <functional>

namespace RibbonUIWidget {

class RibbonDelegateChoice : public QStyledItemDelegate
{
    Q_OBJECT
public:
    explicit RibbonDelegateChoice(QObject *parent = nullptr) : QStyledItemDelegate(parent) {}
    void paint(QPainter *, const QStyleOptionViewItem &, const QModelIndex &) const override;
    QWidget *createEditor(QWidget *, const QStyleOptionViewItem &, const QModelIndex &) const override;
    bool helpEvent(QHelpEvent *, QAbstractItemView *, const QStyleOptionViewItem &, const QModelIndex &) override;
};

class RibbonTableView : public QTableView
{
    Q_OBJECT
    Q_PROPERTY(QStringList columnsData READ columnsData WRITE setColumnsData NOTIFY columnsDataChanged)
    Q_PROPERTY(QVariantList rowsData READ rowsData WRITE setRowsData NOTIFY rowsDataChanged)
    Q_PROPERTY(bool showHeader READ showHeader WRITE setShowHeader)
    Q_PROPERTY(bool showRowIndex READ showRowIndex WRITE setShowRowIndex)
    Q_PROPERTY(bool showCellToolTip READ showCellToolTip WRITE setShowCellToolTip)
    Q_PROPERTY(int cellWidth READ cellWidth WRITE setCellWidth)
    Q_PROPERTY(int cellHeight READ cellHeight WRITE setCellHeight)
public:
    explicit RibbonTableView(QWidget *parent = nullptr);
    QStringList columnsData() const;
    QVariantList rowsData() const;
    bool showHeader() const;
    bool showRowIndex() const;
    bool showCellToolTip() const { return tips; }
    int cellWidth() const { return cell.width(); }
    int cellHeight() const { return cell.height(); }
    void setColumnsData(const QStringList &columns);
    void setRowsData(const QVariantList &rows);
    void setColumnsReadability(const QList<bool> &editable);
    void setColumnsReadability(bool editable);
    void setShowHeader(bool visible);
    void setShowRowIndex(bool visible);
    void setShowCellToolTip(bool enabled) { tips = enabled; }
    void setCellWidth(int value);
    void setCellHeight(int value);
    void setRowIndexWidth(int value);
    void setRowIndexHeight(int value);
    void setColumnsWidth(const QList<int> &widths);
    void setRowsHeight(const QList<int> &heights);
    using CellFactory = std::function<QWidget *(QWidget *, int, const QVariantMap &)>;
    void setCellFactory(const QString &column, CellFactory factory);
    Q_INVOKABLE void appendRow(const QVariantMap &row);
    Q_INVOKABLE void clear();
signals:
    void columnsDataChanged();
    void rowsDataChanged();
    void editingNeedBegin(int row, int column, QString display);
    void editingBegin();
    void editNeedFinished(int row, int column, QString display);
    void editingFinished();
protected:
    void mousePressEvent(QMouseEvent *) override;
    void resizeEvent(QResizeEvent *) override;
    void scrollContentsBy(int dx, int dy) override;
private:
    class Data;
    Data *dataModel;
    QSize cell{100, 30}, header{30, 30};
    QList<int> widths, heights;
    bool tips = true;
    void resizeCells();
    void refreshWidgets();
    void resetSchema(bool showHeader, bool showRowIndex, const QStringList &columns);
    QHash<QString, CellFactory> factories;
    QList<QPersistentModelIndex> customCells;
};
} // namespace RibbonUIWidget
