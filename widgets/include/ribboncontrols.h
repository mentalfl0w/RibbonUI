#pragma once

#include <QCheckBox>
#include <QLineEdit>
#include <QRadioButton>
#include <QVariantAnimation>

namespace Ribbon {

class RibbonCheckBox : public QCheckBox
{
    Q_OBJECT
public:
    explicit RibbonCheckBox(QWidget *parent = nullptr);
    QSize sizeHint() const override;
protected:
    void paintEvent(QPaintEvent *) override;
    bool hitButton(const QPoint &point) const override { return rect().contains(point); }
};

class RibbonRadioButton : public QRadioButton
{
    Q_OBJECT
public:
    explicit RibbonRadioButton(QWidget *parent = nullptr);
    QSize sizeHint() const override;
protected:
    void paintEvent(QPaintEvent *) override;
    bool hitButton(const QPoint &point) const override { return rect().contains(point); }
};

class RibbonSwitchButton : public QCheckBox
{
    Q_OBJECT
    Q_PROPERTY(bool showGrabberText READ showGrabberText WRITE setShowGrabberText)
public:
    explicit RibbonSwitchButton(QWidget *parent = nullptr);
    QSize sizeHint() const override;
    bool showGrabberText() const { return showState; }
    void setShowGrabberText(bool show);
protected:
    void paintEvent(QPaintEvent *) override;
    bool hitButton(const QPoint &point) const override { return rect().contains(point); }
private:
    int trackWidth() const;
    bool showState = true;
    QVariantAnimation motion;
};

class RibbonLineEdit : public QLineEdit
{
    Q_OBJECT
public:
    explicit RibbonLineEdit(QWidget *parent = nullptr);
protected:
    void paintEvent(QPaintEvent *event) override;
};

} // namespace Ribbon
