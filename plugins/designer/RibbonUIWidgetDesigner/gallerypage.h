#pragma once

#include <RibbonUIWidget/ribbonshell.h>

namespace RibbonUIWidget {

class RibbonGalleryPage : public RibbonTabPage
{
    Q_OBJECT
    Q_PROPERTY(Section section READ section WRITE setSection)
public:
    enum Section { Empty, Basic, Input, Progress, Indicator, Views, Others };
    Q_ENUM(Section)

    explicit RibbonGalleryPage(QWidget *parent = nullptr);
    Section section() const { return currentSection; }
    void setSection(Section section);

private:
    Section currentSection = Empty;
};

} // namespace RibbonUIWidget
