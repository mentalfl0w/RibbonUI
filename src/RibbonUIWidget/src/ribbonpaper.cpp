#include "ribbonpaper.h"
#include "ribboninputs.h"
#include <QEvent>
#include <QPainter>
#include <QScroller>

namespace RibbonUIWidget {
namespace {
// Draw just the outline. A graphics effect on the whole document would
// allocate another document-sized texture every time the contents changed.
class Desk : public QWidget
{
public:
    RibbonRectangle *page = nullptr;
    void paintEvent(QPaintEvent *) override
    {
        if (!page)
            return;
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        auto color = widgetPalette(this).ink;
        for (int i = 1; i <= 7; ++i) {
            color.setAlphaF((widgetModern(this) ? .2 : .5) * (8 - i) / 8.);
            p.setPen(color);
            const int radius = page->radius() + i;
            p.drawRoundedRect(page->geometry().adjusted(-i, -i, i - 1, i - 1), radius, radius);
        }
    }
};
}

RibbonPaperView::RibbonPaperView(QWidget *parent) : RibbonView(parent)
{
    scroll = new QScrollArea(this);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setVerticalScrollBar(new RibbonScrollBar(scroll));
    scroll->setHorizontalScrollBar(new RibbonScrollBar(scroll));
    scroll->viewport()->setAutoFillBackground(false);
    QScroller::grabGesture(scroll->viewport(), QScroller::TouchGesture);
    auto *desk = new Desk;
    scroll->setWidget(desk);
    desk->setAutoFillBackground(false);
    contentLayout()->addWidget(scroll);
    page = desk->page = new RibbonRectangle(desk);
    contents = new QVBoxLayout(page->contentItem());
    contents->setContentsMargins(0, 0, 0, 0);
    contents->setAlignment(Qt::AlignTop);
    page->contentItem()->installEventFilter(this);
    scroll->viewport()->installEventFilter(this);
    layoutPage();
}

int RibbonPaperView::pageWidth() const { return paperWidth > 0 ? paperWidth : qRound(width() * .7); }
int RibbonPaperView::pageHeight() const
{
    if (paperHeight > 0)
        return paperHeight;
    const int height = contents->hasHeightForWidth() ? contents->heightForWidth(pageWidth()) : contents->sizeHint().height();
    return qMax(1, height + margin * 2);
}
int RibbonPaperView::pageRadius() const
{
    return radius >= 0 ? radius : widgetModern(this) ? RibbonUICore::Metrics{}.pageRadius : RibbonUICore::Metrics{}.controlRadius;
}

void RibbonPaperView::setPageWidth(int value) { paperWidth = value; layoutPage(); }
void RibbonPaperView::setPageHeight(int value) { paperHeight = value; layoutPage(); }
void RibbonPaperView::setPageMargin(int value) { margin = qMax(0, value); layoutPage(); }
void RibbonPaperView::setPageRadius(int value) { radius = value; layoutPage(); }

void RibbonPaperView::layoutPage()
{
    const int top = widgetModern(this) ? 20 : 30;
    contents->setSpacing(spacing());
    auto *desk = scroll->widget();
    desk->resize(qMax(pageWidth() + 16, scroll->viewport()->width()), pageHeight() + 2 * top);
    page->setGeometry((desk->width() - pageWidth()) / 2, top, pageWidth(), pageHeight());
    page->setRadius(pageRadius());
    page->setColor(widgetPalette(this).panel);
    desk->update();
}

bool RibbonPaperView::eventFilter(QObject *watched, QEvent *event)
{
    if (event->type() == QEvent::LayoutRequest || event->type() == QEvent::Resize)
        layoutPage();
    return RibbonView::eventFilter(watched, event);
}

void RibbonPaperView::changeEvent(QEvent *event)
{
    RibbonView::changeEvent(event);
    if (event->type() == QEvent::StyleChange || event->type() == QEvent::PaletteChange)
        layoutPage();
}
} // namespace RibbonUIWidget
