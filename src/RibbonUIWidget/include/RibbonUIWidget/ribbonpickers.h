#pragma once

#include <QDate>
#include <QSpinBox>
#include <QWidget>

namespace RibbonUIWidget {

class RibbonSpinBox : public QSpinBox
{
    Q_OBJECT
public:
    explicit RibbonSpinBox(QWidget *parent = nullptr);
    Q_PROPERTY(int iconSource READ iconSource WRITE setIconSource)
    int iconSource() const { return glyph; }
    void setIconSource(int value);
protected:
    void changeEvent(QEvent *event) override;
    void paintEvent(QPaintEvent *) override;
private:
    int glyph = 0;
};

class RibbonSwatchColorPicker : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(QColor currentColor READ currentColor WRITE setCurrentColor NOTIFY currentColorChanged)
    Q_PROPERTY(QList<QColor> colors READ colors WRITE setColors NOTIFY colorsChanged)
public:
    explicit RibbonSwatchColorPicker(QWidget *parent = nullptr);
    QColor currentColor() const { return selected; }
    QList<QColor> colors() const { return shades; }
    void setColors(const QList<QColor> &colors);
    void setCurrentColor(const QColor &color);
signals:
    void colorsChanged();
    void currentColorChanged(QColor color);
    void activated(QColor color);
private:
    QList<QColor> shades;
    QColor selected{0x2c, 0x59, 0xb7};
};

class RibbonColorPicker : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(QColor currentColor READ currentColor WRITE setCurrentColor NOTIFY currentColorChanged)
public:
    explicit RibbonColorPicker(QWidget *parent = nullptr);
    bool isExpanded() const;
    void setExpanded(bool expanded);
    QColor currentColor() const { return swatches->currentColor(); }
    void setCurrentColor(const QColor &color) { swatches->setCurrentColor(color); }
    RibbonSwatchColorPicker *swatchPicker() const { return swatches; }
signals:
    void currentColorChanged(QColor color);
    void activated(QColor color);
private:
    void paintEvent(QPaintEvent *) override;
    QWidget *editor;
    RibbonSwatchColorPicker *swatches;
    RibbonSpinBox *channels[4];
};

class RibbonDatePicker : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(QDate currentDate READ currentDate WRITE setCurrentDate NOTIFY currentDateChanged)
public:
    explicit RibbonDatePicker(QWidget *parent = nullptr);
    QDate currentDate() const { return selected; }
    void setCurrentDate(QDate date);
signals:
    void currentDateChanged(QDate date);
    void activated(QDate date);
private:
    QDate selected;
    RibbonSpinBox *year, *month, *day;
};

} // namespace RibbonUIWidget
