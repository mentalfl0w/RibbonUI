#pragma once

#include <RibbonUIWidget/ribbonwidgets.h>

namespace RibbonWidgetGallery {

RibbonUIWidget::RibbonButton *button(const QString &text,
    RibbonUICore::Icon icon = RibbonUICore::Icon::NoIcon, bool background = true);
RibbonUIWidget::RibbonSlider *slider(int value, int width, bool vertical = false, bool handles = true);
void basicPage(RibbonUIWidget::RibbonTabPage *page, RibbonUIWidget::RibbonButton *custom = nullptr,
               RibbonUIWidget::RibbonTour *tour = nullptr);
void inputPage(RibbonUIWidget::RibbonTabPage *page);
void progressPage(RibbonUIWidget::RibbonTabPage *page);
void indicatorPage(RibbonUIWidget::RibbonTabPage *page);
void viewsPage(RibbonUIWidget::RibbonTabPage *page);
void othersPage(RibbonUIWidget::RibbonTabPage *page);

} // namespace RibbonWidgetGallery
