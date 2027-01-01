#pragma once

#include "ribbonshell.h"
#include "ribbonvisuals.h"

namespace RibbonUIWidget {

class RibbonPaperView : public RibbonView
{
    Q_OBJECT
    Q_PROPERTY(int pageWidth READ pageWidth WRITE setPageWidth)
    Q_PROPERTY(int pageHeight READ pageHeight WRITE setPageHeight)
    Q_PROPERTY(int pageMargin READ pageMargin WRITE setPageMargin)
    Q_PROPERTY(int pageRadius READ pageRadius WRITE setPageRadius)
public:
    explicit RibbonPaperView(QWidget *parent = nullptr);
    QVBoxLayout *pageLayout() const { return contents; }
    QScrollArea *scrollArea() const { return scroll; }
    int pageWidth() const;
    int pageHeight() const;
    int pageMargin() const { return margin; }
    int pageRadius() const;
    void setPageWidth(int value);
    void setPageHeight(int value);
    void setPageMargin(int value);
    void setPageRadius(int value);
protected:
    bool eventFilter(QObject *, QEvent *) override;
    void changeEvent(QEvent *) override;
private:
    void layoutPage();
    int paperWidth = 0, paperHeight = 0, margin = 50, radius = -1;
    QScrollArea *scroll;
    RibbonRectangle *page;
    QVBoxLayout *contents;
};
} // namespace RibbonUIWidget
