#include "ribbontable.h"
#include "ribboninputs.h"
#include "ribboncontrols.h"
#include "ribbonwidgettheme.h"
#include <QHeaderView>
#include <QHelpEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QToolTip>

namespace RibbonUIWidget {
namespace {
enum { IsHeader = Qt::UserRole + 1, IsIndex };
}

class RibbonTableView::Data : public QAbstractTableModel
{
public:
    explicit Data(RibbonTableView *view) : QAbstractTableModel(view), table(view) {}
    int rowCount(const QModelIndex &parent = {}) const override
    {
        return parent.isValid() || columns.isEmpty() ? 0 : rows.size() + int(header);
    }
    int columnCount(const QModelIndex &parent = {}) const override
    {
        return parent.isValid() || columns.isEmpty() ? 0 : columns.size() + int(numbers);
    }
    QVariant data(const QModelIndex &index, int role) const override
    {
        if (!index.isValid())
            return {};
        const int r = index.row() - int(header);
        const int c = index.column() - int(numbers);
        if (role == IsHeader) return r < 0;
        if (role == IsIndex) return c < 0;
        if (role != Qt::DisplayRole && role != Qt::EditRole)
            return {};
        if (r < 0)
            return c < 0 ? QStringLiteral("\\") : columns.value(c);
        if (c < 0)
            return r;
        return rows.value(r).toMap().value(columns.value(c), QString());
    }
    Qt::ItemFlags flags(const QModelIndex &idx) const override
    {
        auto f = QAbstractTableModel::flags(idx);
        const int c = idx.column() - int(numbers);
        if (idx.row() >= int(header) && c >= 0 && editable.value(c, allEditable) &&
                !table->factories.contains(columns.value(c)))
            f |= Qt::ItemIsEditable;
        return f;
    }
    bool setData(const QModelIndex &idx, const QVariant &value, int role) override
    {
        if (!idx.isValid() || role != Qt::EditRole || !(flags(idx) & Qt::ItemIsEditable))
            return false;
        const int row = idx.row() - int(header);
        auto record = rows.at(row).toMap();
        record.insert(columns[idx.column() - int(numbers)], value);
        rows[row] = record;
        emit dataChanged(idx, idx, {Qt::DisplayRole, Qt::EditRole});
        emit table->rowsDataChanged();
        return true;
    }
    void append(const QVariantMap &row)
    {
        if (!columns.isEmpty())
            beginInsertRows({}, rowCount(), rowCount());
        rows.append(row);
        if (!columns.isEmpty())
            endInsertRows();
    }
    void reset(const QStringList &keys, const QVariantList &records, bool h, bool n)
    {
        beginResetModel();
        header = h;
        numbers = n;
        columns = keys;
        rows = records;
        endResetModel();
    }
    RibbonTableView *table;
    QStringList columns;
    QVariantList rows;
    QList<bool> editable;
    bool allEditable = false, header = true, numbers = true;
};

void RibbonDelegateChoice::paint(QPainter *p, const QStyleOptionViewItem &opt, const QModelIndex &idx) const
{
    const auto c = widgetPalette(opt.widget);
    const bool columnHeader = idx.data(IsHeader).toBool();
    const bool rowIndex = idx.data(IsIndex).toBool();
    const bool header = columnHeader || rowIndex;
    const bool selected = opt.state & QStyle::State_Selected;
    p->save();
    p->setClipRect(opt.rect);
    const bool modern = widgetModern(opt.widget);
    p->fillRect(opt.rect, header ? (modern ? c.ribbon : c.panel) : selected ? c.selection : c.panel);
    p->setPen(header ? (modern ? c.stroke : c.classicBorder) : c.line);
    p->drawLine(opt.rect.bottomLeft(), opt.rect.bottomRight());
    p->drawLine(opt.rect.topRight(), opt.rect.bottomRight());
    if (!header && selected) {
        p->setPen(QPen(c.fieldFocus, 2));
        const QRectF outline = QRectF(opt.rect).adjusted(2, 2, -2, -2);
        p->drawRect(outline);
    }
    QFont f = opt.font;
    f.setPixelSize(13);
    if (columnHeader)
        f.setWeight(QFont::DemiBold);
    p->setFont(f);
    p->setPen(c.ink);
    if (!(columnHeader && rowIndex)) {
        p->drawText(opt.rect.adjusted(3, 0, -3, 0), Qt::AlignCenter | Qt::TextSingleLine,
                    QFontMetrics(f).elidedText(idx.data().toString(), Qt::ElideRight, opt.rect.width() - 6));
    }
    p->restore();
}

QWidget *RibbonDelegateChoice::createEditor(QWidget *parent, const QStyleOptionViewItem &, const QModelIndex &idx) const
{
    auto *edit = new RibbonLineEdit(parent);
    edit->setAlignment(Qt::AlignCenter);
    edit->setMinimumHeight(0);
    edit->setClearButtonEnabled(false);
    auto *table = qobject_cast<RibbonTableView *>(this->parent());
    if (table) {
        emit table->editingNeedBegin(idx.row(), idx.column(), idx.data().toString());
        emit table->editingBegin();
    }
    return edit;
}

bool RibbonDelegateChoice::helpEvent(QHelpEvent *event, QAbstractItemView *view,
                                    const QStyleOptionViewItem &option, const QModelIndex &index)
{
    const auto *table = qobject_cast<RibbonTableView *>(view);
    if (!table || !table->showCellToolTip() || index.data(IsHeader).toBool())
        return false;
    const QString text = index.data().toString();
    QFont font = option.font;
    font.setPixelSize(13);
    if (QFontMetrics(font).horizontalAdvance(text) <= option.rect.width() - 6)
        return false;
    QToolTip::showText(event->globalPos(), text, view->viewport(), option.rect);
    return true;
}

RibbonTableView::RibbonTableView(QWidget *parent) : QTableView(parent), dataModel(new Data(this))
{
    horizontalHeader()->hide();
    verticalHeader()->hide();
    setShowGrid(false);
    setFrameShape(QFrame::NoFrame);
    setSelectionMode(QAbstractItemView::SingleSelection);
    setVerticalScrollMode(ScrollPerPixel);
    setHorizontalScrollMode(ScrollPerPixel);
    setHorizontalScrollBar(new RibbonScrollBar(this));
    setVerticalScrollBar(new RibbonScrollBar(this));
    setModel(dataModel);
    auto *delegate = new RibbonDelegateChoice(this);
    setItemDelegate(delegate);
    connect(delegate, &QAbstractItemDelegate::closeEditor, this, [this](QWidget *editor) {
        if (auto *edit = qobject_cast<QLineEdit *>(editor)) {
            emit editNeedFinished(currentIndex().row(), currentIndex().column(), edit->text());
            emit editingFinished();
        }
    });
    resizeCells();
}

QStringList RibbonTableView::columnsData() const { return dataModel->columns; }
QVariantList RibbonTableView::rowsData() const { return dataModel->rows; }
bool RibbonTableView::showHeader() const { return dataModel->header; }
bool RibbonTableView::showRowIndex() const { return dataModel->numbers; }

void RibbonTableView::resetSchema(bool h, bool n, const QStringList &columns)
{
    if (columns == columnsData() && h == showHeader() && n == showRowIndex())
        return;
    const bool changed = columns != columnsData();
    dataModel->reset(columns, dataModel->rows, h, n);
    customCells.clear();
    resizeCells();
    refreshWidgets();
    if (changed) emit columnsDataChanged();
}

void RibbonTableView::setColumnsData(const QStringList &columns) { resetSchema(showHeader(), showRowIndex(), columns); }
void RibbonTableView::setShowHeader(bool value) { resetSchema(value, showRowIndex(), columnsData()); }
void RibbonTableView::setShowRowIndex(bool value) { resetSchema(showHeader(), value, columnsData()); }
void RibbonTableView::setColumnsReadability(const QList<bool> &values)
{
    dataModel->allEditable = false;
    dataModel->editable = values;
}
void RibbonTableView::setColumnsReadability(bool value)
{
    dataModel->allEditable = value;
    dataModel->editable.clear();
}

void RibbonTableView::setRowsData(const QVariantList &rows)
{
    if (rows == dataModel->rows)
        return;
    dataModel->reset(dataModel->columns, rows, showHeader(), showRowIndex());
    customCells.clear();
    resizeCells();
    refreshWidgets();
    emit rowsDataChanged();
}

void RibbonTableView::appendRow(const QVariantMap &row)
{
    dataModel->append(row);
    if (!heights.isEmpty()) resizeCells();
    refreshWidgets();
    emit rowsDataChanged();
}

void RibbonTableView::clear() { setRowsData({}); }

void RibbonTableView::setCellWidth(int value) { cell.setWidth(qMax(1, value)); resizeCells(); }
void RibbonTableView::setCellHeight(int value) { cell.setHeight(qMax(1, value)); resizeCells(); }
void RibbonTableView::setRowIndexWidth(int value) { header.setWidth(qMax(1, value)); resizeCells(); }
void RibbonTableView::setRowIndexHeight(int value) { header.setHeight(qMax(1, value)); resizeCells(); }
void RibbonTableView::setColumnsWidth(const QList<int> &values) { widths = values; resizeCells(); }
void RibbonTableView::setRowsHeight(const QList<int> &values) { heights = values; resizeCells(); }

void RibbonTableView::resizeCells()
{
    horizontalHeader()->setMinimumSectionSize(1);
    verticalHeader()->setMinimumSectionSize(1);
    horizontalHeader()->setDefaultSectionSize(cell.width());
    verticalHeader()->setDefaultSectionSize(cell.height());
    if (showRowIndex()) setColumnWidth(0, header.width());
    if (showHeader()) setRowHeight(0, header.height());
    for (int i = 0; i < dataModel->columns.size(); ++i)
        setColumnWidth(i + int(showRowIndex()), widths.value(i) > 0 ? widths.at(i) : cell.width());
    for (int i = 0; i < heights.size() && i < dataModel->rows.size(); ++i)
        setRowHeight(i + int(showHeader()), heights[i] > 0 ? heights[i] : cell.height());
}

void RibbonTableView::setCellFactory(const QString &column, CellFactory factory)
{
    if (factory) factories.insert(column, std::move(factory));
    else factories.remove(column);
    for (const auto &idx : customCells)
        if (idx.isValid()) setIndexWidget(idx, nullptr);
    customCells.clear();
    refreshWidgets();
}

void RibbonTableView::refreshWidgets()
{
    if (factories.isEmpty() || !isVisible())
        return;
    // Bound the lifetime and cost of custom controls to the visible rows.
    const int first = qMax(0, rowAt(0) - int(showHeader()));
    const int bottom = rowAt(viewport()->height() - 1);
    const int last = bottom < 0 ? dataModel->rows.size() - 1 : bottom - int(showHeader());
    for (int i = customCells.size() - 1; i >= 0; --i) {
        const QModelIndex idx = customCells.at(i);
        const int row = idx.row() - int(showHeader());
        if (!idx.isValid() || row < first || row > last) {
            customCells.removeAt(i);
            if (idx.isValid()) setIndexWidget(idx, nullptr);
        }
    }
    for (auto it = factories.cbegin(); it != factories.cend(); ++it) {
        const int column = dataModel->columns.indexOf(it.key());
        if (column < 0)
            continue;
        for (int i = first; i <= last; ++i) {
            const auto idx = dataModel->index(i + int(showHeader()), column + int(showRowIndex()));
            if (!idx.isValid() || indexWidget(idx))
                continue;
            auto *item = it.value()(viewport(), i, dataModel->rows.at(i).toMap());
            if (item) {
                setIndexWidget(idx, item);
                customCells.append(idx);
            }
        }
    }
}

void RibbonTableView::resizeEvent(QResizeEvent *event)
{
    QTableView::resizeEvent(event);
    refreshWidgets();
}

void RibbonTableView::scrollContentsBy(int dx, int dy)
{
    QTableView::scrollContentsBy(dx, dy);
    refreshWidgets();
}

void RibbonTableView::mousePressEvent(QMouseEvent *event)
{
    const auto hit = indexAt(event->pos());
    if (event->button() == Qt::LeftButton && hit.isValid() && selectionModel()->isSelected(hit)) {
        clearSelection();
        setCurrentIndex({});
        return;
    }
    QTableView::mousePressEvent(event);
}
} // namespace RibbonUIWidget
