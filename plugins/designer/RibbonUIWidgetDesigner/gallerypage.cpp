#include "gallerypage.h"
#include "gallery.h"

namespace RibbonUIWidget {

RibbonGalleryPage::RibbonGalleryPage(QWidget *parent) : RibbonTabPage(parent) {}

void RibbonGalleryPage::setSection(Section section)
{
    if (currentSection == section)
        return;
    while (count())
        delete takeGroup(count() - 1);
    currentSection = section;
    switch (section) {
    case Empty: break;
    case Basic: RibbonWidgetGallery::basicPage(this); break;
    case Input: RibbonWidgetGallery::inputPage(this); break;
    case Progress: RibbonWidgetGallery::progressPage(this); break;
    case Indicator: RibbonWidgetGallery::indicatorPage(this); break;
    case Views: RibbonWidgetGallery::viewsPage(this); break;
    case Others: RibbonWidgetGallery::othersPage(this); break;
    }
}

} // namespace RibbonUIWidget
