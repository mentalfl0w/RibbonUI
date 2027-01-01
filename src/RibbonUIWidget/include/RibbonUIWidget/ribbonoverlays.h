#pragma once

#include <QLabel>
#include <QPointer>
#include <QScrollArea>
#include <QTimer>
#include <QUrl>
#include <QVariantAnimation>

class QVBoxLayout;

namespace RibbonUIWidget {
class RibbonBlur;
class RibbonBusyBar;
class RibbonButton;
class RibbonCheckBox;

class RibbonMessage : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(QString senderText READ senderText WRITE setSenderText)
    Q_PROPERTY(bool received READ received WRITE setReceived)
public:
    explicit RibbonMessage(QWidget *parent = nullptr);
    QString senderText() const;
    void setSenderText(const QString &text);
    bool received() const { return incoming; }
    void setReceived(bool received);
    void setText(const QString &text);
    void addContent(QWidget *widget);
private:
    void paintEvent(QPaintEvent *) override;
    bool incoming = true;
    QLabel *senderLabel, *body;
    QWidget *bubble;
    QVBoxLayout *column;
};

class RibbonMessageListView : public QScrollArea
{
    Q_OBJECT
    Q_PROPERTY(bool autoScrollToBottom MEMBER autoScrollToBottom)
    Q_PROPERTY(int animationTime MEMBER animationTime)
public:
    explicit RibbonMessageListView(QWidget *parent = nullptr);
    RibbonMessage *append(const QString &sender, const QString &text, bool received = true);
    void addMessage(RibbonMessage *message);
    int count() const;
    bool autoScrollToBottom = false;
    int animationTime = 200;
public slots:
    void clearMessages();
    void scrollToUp();
    void scrollToBottom();
private:
    QVBoxLayout *rows;
    QTimer scrollTimer;
};

class RibbonMessageBar : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(Type type READ type WRITE setType)
    Q_PROPERTY(QString text READ text WRITE setText)
    Q_PROPERTY(bool rounded READ rounded WRITE setRounded)
    Q_PROPERTY(bool isMultiline READ isMultiline WRITE setMultiline)
public:
    enum Type { Info, Success, SevereWarning, Blocked, Error, Warning };
    Q_ENUM(Type)
    explicit RibbonMessageBar(QWidget *parent = nullptr);
    Type type() const { return severity; }
    void setType(Type type);
    QString text() const { return message; }
    void setText(const QString &text);
    bool rounded() const { return round; }
    void setRounded(bool value) { round = value; update(); }
    bool isMultiline() const;
    void setMultiline(bool value);
    void setExternalURL(const QUrl &url, const QString &label = {});
    void setActionALabel(const QString &label);
    void setActionBLabel(const QString &label);
    void setDismissLabel(const QString &label);
    void setOverflowLabel(const QString &label);
    QSize sizeHint() const override;
    int heightForWidth(int width) const override;
    bool hasHeightForWidth() const override { return true; }
public slots:
    void dismiss();
signals:
    void dismissClicked();
    void dismissed();
    void actionAClicked();
    void actionBClicked();
    void contentHeightChanged();
private:
    void paintEvent(QPaintEvent *) override;
    void resizeEvent(QResizeEvent *) override;
    void showEvent(QShowEvent *) override;
    void relayout();
    int textWidth(int width) const;
    QColor fill() const;
    Type severity = Info;
    int multiline = -1;
    bool round = false;
    QString message;
    QUrl link;
    RibbonButton *first, *second, *dismissButton, *more;
    QLabel *linkLabel;
    QVariantAnimation colorChange, fade;
};

class RibbonMessageBarGroup : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(bool folded READ folded WRITE setFolded NOTIFY foldedChanged)
    Q_PROPERTY(int animationTime MEMBER animationTime)
public:
    explicit RibbonMessageBarGroup(QWidget *parent = nullptr);
    RibbonMessageBar *showMessage(RibbonMessageBar::Type type, const QString &text,
                                  const QString &actionA = {}, const QString &actionB = {},
                                  const QUrl &externalURL = {}, const QString &externalURLLabel = {},
                                  bool disableMultiline = false, bool rounded = false);
    bool folded() const { return collapsed; }
    int count() const { return messages.size(); }
    RibbonMessageBar *currentMessage() const;
    int currentMessageHeight() const;
    int barHeight() const;
    int animationTime = 400;
    void setPanelGeometry(int inset, bool roundTop, int availableHeight);
    QSize sizeHint() const override;
public slots:
    void clearMessages();
    void setFolded(bool folded);
signals:
    void foldedChanged(bool folded);
    void countChanged(int count);
private:
    bool event(QEvent *event) override;
    void updateHandler();
    void layoutRows();
    bool eventFilter(QObject *, QEvent *) override;
    void resizeEvent(QResizeEvent *) override;
    void refresh();
    int panelInset = 0;
    int panelHeight = -1;
    bool roundPanelTop = false;
    bool collapsed = true;
    RibbonBlur *backdrop;
    QScrollArea *list;
    QWidget *handler = nullptr;
    RibbonButton *toggle, *clear;
    QList<RibbonMessageBar *> messages;
    QVBoxLayout *rows;
    QVariantAnimation extent;
};

class RibbonToolTip : public QLabel
{
    Q_OBJECT
    Q_PROPERTY(int delay MEMBER delay)
public:
    explicit RibbonToolTip(QWidget *parent = nullptr);
    void attach(QWidget *widget);
    void showAt(const QPoint &globalPosition);
    int delay = 1000;
private:
    void paintEvent(QPaintEvent *) override;
    bool eventFilter(QObject *, QEvent *) override;
    QTimer timer;
    QPointer<QWidget> target;
};

// This widget spans the parent while open. The content and the blurred panel
// are children, so navigating a tour never opens a second native window.
class RibbonPopup : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(bool blurEnabled READ blurEnabled WRITE setBlurEnabled)
    Q_PROPERTY(bool destroyAfterClose MEMBER destroyAfterClose)
public:
    explicit RibbonPopup(QWidget *parent = nullptr);
    QWidget *contentWidget() const { return content; }
    void setContentWidget(QWidget *widget);
    void setShowCloseBtn(bool visible);
    bool blurEnabled() const { return blur; }
    void setBlurEnabled(bool enabled);
    void setTarget(QWidget *widget);
    void setRadius(int radius);
    void showContent(QWidget *widget, const QVariantMap &args = {});
    bool destroyAfterClose = true;
public slots:
    virtual void open();
    void closeContent();
signals:
    void opened();
    void aboutToHide();
    void closed();
protected:
    void positionPanel(bool animate = false);
    virtual QPoint panelPosition(const QSize &size) const;
    bool autoClose = true;
private:
    bool eventFilter(QObject *, QEvent *) override;
    bool focusNextPrevChild(bool next) override;
    void keyPressEvent(QKeyEvent *) override;
    void mousePressEvent(QMouseEvent *) override;
    void closeEvent(QCloseEvent *) override;
    void hideEvent(QHideEvent *) override;
    void resizeEvent(QResizeEvent *) override;
    bool blur = false;
    bool closing = false;
    bool presented = false;
    RibbonBlur *panel;
    RibbonButton *dismiss;
    QPointer<QWidget> content;
    QPointer<QWidget> focusBeforeOpen;
    QPointer<QWidget> blurTarget;
    QVariantAnimation transition, movement;
};

class RibbonPopupDialog : public RibbonPopup
{
    Q_OBJECT
    Q_PROPERTY(QString title READ title WRITE setTitle)
    Q_PROPERTY(QString message READ message WRITE setMessage)
    Q_PROPERTY(int buttonFlags READ buttonFlags WRITE setButtonFlags)
public:
    enum ButtonFlag { NeutralButton = 1, NegativeButton = 2, PositiveButton = 4 };
    Q_ENUM(ButtonFlag)
    explicit RibbonPopupDialog(QWidget *parent = nullptr);
    QString title() const;
    QString message() const;
    void setTitle(const QString &title);
    void setMessage(const QString &message);
    void setNeutralText(const QString &text);
    void setNegativeText(const QString &text);
    void setPositiveText(const QString &text);
    int buttonFlags() const { return flags; }
    void setButtonFlags(int buttons);
signals:
    void neutralClicked();
    void negativeClicked();
    void positiveClicked();
private:
    int flags = 0;
    QLabel *heading, *body;
    RibbonButton *neutral, *negative, *positive;
};

class RibbonTourContent : public QWidget
{
    Q_OBJECT
public:
    explicit RibbonTourContent(QWidget *parent = nullptr);
    void setTitle(const QString &title);
    void setText(const QString &text);
private:
    QLabel *heading, *body;
};

// QML's nonvisual step is a QObject. The target may become available long
// after the step was added or disappear while the tour is running.
class RibbonTourItem : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QWidget *target READ target WRITE setTarget NOTIFY propertiesUpdated)
    Q_PROPERTY(QString title READ title WRITE setTitle NOTIFY propertiesUpdated)
    Q_PROPERTY(QString text READ text WRITE setText NOTIFY propertiesUpdated)
public:
    explicit RibbonTourItem(QObject *parent = nullptr) : QObject(parent) {}
    QWidget *target() const { return widget; }
    void setTarget(QWidget *target);
    QString title() const { return heading; }
    QString text() const { return description; }
    void setTitle(const QString &title);
    void setText(const QString &text);
signals:
    void propertiesUpdated();
    void entered();
    void exited();
private:
    QPointer<QWidget> widget;
    QMetaObject::Connection destruction;
    QString heading, description;
};

class RibbonTour : public RibbonPopup
{
    Q_OBJECT
    Q_PROPERTY(int currentIndex READ currentIndex WRITE setCurrentIndex)
    Q_PROPERTY(bool preferShowAbove MEMBER preferShowAbove)
    Q_PROPERTY(bool useHighlightOrRect MEMBER useHighlightOrRect)
    Q_PROPERTY(bool alwaysNotAutoPopup READ alwaysNotAutoPopup WRITE setAlwaysNotAutoPopup)
public:
    explicit RibbonTour(QWidget *parent = nullptr);
    void addItem(RibbonTourItem *item);
    RibbonTourItem *addStep(QWidget *target, const QString &title, const QString &text);
    int currentIndex() const { return index; }
    QWidget *currentTarget() const;
    bool alwaysNotAutoPopup() const;
    void setAlwaysNotAutoPopup(bool checked);
    bool preferShowAbove = true;
    bool useHighlightOrRect = true;
    int contentEdgeMargin = 10;
public slots:
    void open() override;
    void next();
    void previous();
    void setCurrentIndex(int index);
    void refresh(int delay = 200);
private:
    void paintEvent(QPaintEvent *) override;
    QPoint panelPosition(const QSize &size) const override;
    void leaveStep();
    void enterStep();
    QRect targetRect() const;
    bool active = false;
    int index = 0;
    QList<QPointer<RibbonTourItem>> steps;
    QPointer<RibbonTourItem> entered;
    RibbonTourContent *description;
    RibbonCheckBox *suppress;
    RibbonButton *back, *forward;
    QTimer refreshTimer;
    QRect highlight;
    QVariantAnimation highlightMovement;
};

class RibbonSplashScreenContent : public QWidget
{
    Q_OBJECT
public:
    explicit RibbonSplashScreenContent(QWidget *parent = nullptr);
    void setPicSource(const QString &source);
    void setLabelText(const QString &text);
    void setTitleText(const QString &text);
    void setSubTitleText(const QString &text);
    void setLogText(const QString &text);
    QString logText() const;
    QSize sizeHint() const override;
private:
    void paintEvent(QPaintEvent *) override;
    void resizeEvent(QResizeEvent *) override;
    RibbonButton *minimize, *quit;
    RibbonBusyBar *bar;
    QPixmap logo;
    QString label, title, subtitle, log;
};

class RibbonSplashScreen : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(int delayMS MEMBER delayMS)
    Q_PROPERTY(bool releaseContentOnFinish MEMBER releaseContentOnFinish)
public:
    explicit RibbonSplashScreen(QWidget *parent = nullptr);
    void setContentWidget(QWidget *content);
    QWidget *contentWidget() const { return content; }
    void start(QWidget *homeWindow);
    int delayMS = 0;
    bool releaseContentOnFinish = false;
public slots:
    void showLoadingLog(const QString &message, const QVariant &details = {});
signals:
    void loadingLog(const QString &message, const QVariant &details);
    void finished();
private:
    bool eventFilter(QObject *, QEvent *) override;
    void hideEvent(QHideEvent *) override;
    void finish();
    QTimer minimumDelay, fallback;
    QPointer<QWidget> home, content;
    bool waitingForPaint = false;
};

} // namespace RibbonUIWidget
