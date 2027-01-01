#pragma once

#include <QAbstractButton>
#include <QBoxLayout>
#include <QHash>
#include <QPointer>
#include <QScrollArea>
#include <QTimer>
#include <QVariantAnimation>
#include <QWidget>
#include <functional>

namespace RibbonUIWidget {
class RibbonPopup;
class RibbonPopupDialog;
class RibbonBlur;

class RibbonTabButton : public QAbstractButton
{
    Q_OBJECT
    Q_PROPERTY(bool folded READ isFolded WRITE setFolded)
    Q_PROPERTY(bool highlight READ isHighlighted WRITE setHighlighted)
public:
    explicit RibbonTabButton(QWidget *parent = nullptr);
    bool isFolded() const { return folded; }
    bool isHighlighted() const { return highlighted; }
    void setFolded(bool on);
    void setHighlighted(bool on);
    QSize sizeHint() const override;
signals:
    void foldRequested(bool fold);
protected:
    void paintEvent(QPaintEvent *) override;
    void nextCheckState() override;
    bool event(QEvent *event) override;
private:
    void animateUnderline();
    bool folded = false;
    bool highlighted = false;
    QVariantAnimation underline;
};

class RibbonTabGroup : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(QString text READ text WRITE setText)
    Q_PROPERTY(bool showBorder READ showBorder WRITE setShowBorder)
    Q_PROPERTY(bool showOpenExternal READ showOpenExternal WRITE setShowOpenExternal)
public:
    explicit RibbonTabGroup(QWidget *parent = nullptr);
    void setText(const QString &text);
    QString text() const { return caption; }
    bool showBorder() const { return divider; }
    void setShowBorder(bool value);
    bool showOpenExternal() const { return !external->isHidden(); }
    void setShowOpenExternal(bool value);
    void setExternalToolTipText(const QString &text) { external->setToolTip(text); }
    QHBoxLayout *contentLayout() const { return content; }
    Q_INVOKABLE void addWidget(QWidget *widget) { content->addWidget(widget); }
    QSize sizeHint() const override;
signals:
    void openExternal();
protected:
    void paintEvent(QPaintEvent *) override;
    void resizeEvent(QResizeEvent *) override;
private:
    QString caption;
    QAbstractButton *external;
    QHBoxLayout *content;
    bool divider = true;
};

// Directly supplied groups keep their state. Factory groups can be released
// once they leave the current page and its two immediate neighbours.
class RibbonTabPage : public QScrollArea
{
    Q_OBJECT
    Q_PROPERTY(QString title READ title WRITE setTitle NOTIFY titleChanged)
    Q_PROPERTY(int preloadDelay READ preloadDelay WRITE setPreloadDelay)
    Q_PROPERTY(bool animationsActive READ animationsActive)
public:
    using Factory = std::function<QWidget *(QWidget *)>;
    explicit RibbonTabPage(QWidget *parent = nullptr);
    QString title() const { return caption; }
    void setTitle(const QString &title);
    Q_INVOKABLE void addGroup(QWidget *group);
    void insertGroup(int index, QWidget *group);
    QWidget *takeGroup(int index);
    void addGroupFactory(Factory factory);
    QWidget *getItem(int index) const;
    int count() const { return groups.size(); }
    bool animationsActive() const;
    int preloadDelay() const { return timer.interval(); }
    void setPreloadDelay(int ms) { timer.setInterval(qMax(0, ms)); }
signals:
    void titleChanged(const QString &title);
    void containerItemUpdated();
protected:
    void wheelEvent(QWheelEvent *event) override;
    void showEvent(QShowEvent *event) override;
private:
    friend class RibbonTabBar;
    void activate(int distance);
    void load();
    void ready();
    struct Group {
        QPointer<QWidget> widget;
        Factory factory;
    };
    QVector<Group> groups;
    QHBoxLayout *row;
    QString caption;
    QTimer timer;
    bool selected = true;
    bool active = false;
    bool pending = false;
};

class RibbonTabBar : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(bool folded READ isFolded WRITE setFolded NOTIFY foldedChanged)
    Q_PROPERTY(int currentIndex READ currentIndex WRITE setPage NOTIFY currentChanged)
    Q_PROPERTY(bool showSettingsBtn READ showSettingsBtn WRITE setShowSettingsBtn)
public:
    explicit RibbonTabBar(QWidget *parent = nullptr);
    int addPage(RibbonTabPage *page, bool highlight = false);
    Q_INVOKABLE void addPageWidget(QWidget *page) { addPage(qobject_cast<RibbonTabPage *>(page)); }
    int insertPage(int index, RibbonTabPage *page, bool highlight = false);
    RibbonTabPage *takePage(int index);
    RibbonTabPage *page(int index) const { return pages.value(index); }
    RibbonTabButton *button(int index) const { return buttons.value(index); }
    int count() const { return pages.size(); }
    bool isFolded() const { return folded; }
    int currentIndex() const { return current; }
    bool showSettingsBtn() const { return !settings->isHidden(); }
    void setShowSettingsBtn(bool value);
    QHBoxLayout *rightToolBar() const { return tools; }
public slots:
    void setPage(int index);
    void deletePage(int index);
    void setFolded(bool folded);
    void refresh();
signals:
    void currentChanged(int index);
    void foldedChanged(bool folded);
    void settingsBtnClicked();
protected:
    void paintEvent(QPaintEvent *) override;
    void resizeEvent(QResizeEvent *) override;
    void changeEvent(QEvent *) override;
    void showEvent(QShowEvent *) override;
    bool eventFilter(QObject *object, QEvent *event) override;
private:
    friend class RibbonWindow;
    void paintModernPanel(QPainter &painter, QPoint origin, int notificationHeight) const;
    bool panelPaintedByWindow = false;
    int targetHeight() const;
    void arrange();
    void preload();
    void finishSlide();
    QVector<RibbonTabPage *> pages;
    QVector<RibbonTabButton *> buttons;
    QScrollArea *strip;
    QHBoxLayout *tabs;
    QHBoxLayout *tools;
    QWidget *viewport;
    RibbonTabButton *settings;
    QAbstractButton *collapse;
    int current = -1;
    int previous = -1;
    bool folded = false;
    QVariantAnimation folding;
    QVariantAnimation sliding;
    QTimer reopen;
};

class RibbonView : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(int spacing READ spacing WRITE setSpacing)
    Q_PROPERTY(QColor bgColor READ backgroundColor WRITE setBackgroundColor)
    Q_PROPERTY(bool bgVisible READ backgroundVisible WRITE setBackgroundVisible)
public:
    explicit RibbonView(QWidget *parent = nullptr);
    QVBoxLayout *contentLayout() const { return content; }
    int spacing() const { return content->spacing(); }
    void setSpacing(int value) { content->setSpacing(value); }
    void setBorderFix(int top, int bottom);
    void setBackgroundColor(QColor color);
    QColor backgroundColor() const;
    void setBackgroundVisible(bool show);
    bool backgroundVisible() const;
protected:
    void paintEvent(QPaintEvent *) override;
private:
    QVBoxLayout *content;
    QColor fill;
    int visibleOverride = -1;
};

class RibbonTitleBar : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(bool showPinBtn READ showPinBtn WRITE setShowPinBtn)
    Q_PROPERTY(bool showStyleSwitch READ showStyleSwitch WRITE setShowStyleSwitch)
    Q_PROPERTY(bool showDarkmodeBtn READ showDarkmodeBtn WRITE setShowDarkmodeBtn)
public:
    explicit RibbonTitleBar(QWidget *parent = nullptr);
    QHBoxLayout *leftContent() const { return left; }
    QHBoxLayout *rightContent() const { return right; }
    bool showStyleSwitch() const { return !styleSwitch->isHidden(); }
    bool showDarkmodeBtn() const { return !darkButton->isHidden(); }
    bool showPinBtn() const { return !pin->isHidden(); }
    void setShowStyleSwitch(bool visible);
    void setShowDarkmodeBtn(bool visible);
    void setShowPinBtn(bool visible);
    QSize minimumSizeHint() const override;
protected:
    void paintEvent(QPaintEvent *) override;
    void mouseDoubleClickEvent(QMouseEvent *) override;
    void mousePressEvent(QMouseEvent *) override;
    void mouseMoveEvent(QMouseEvent *) override;
private:
    QHBoxLayout *left;
    QHBoxLayout *right;
    QAbstractButton *pin;
    QAbstractButton *darkButton;
    QAbstractButton *styleSwitch;
    QPoint dragOffset;
};

class RibbonBottomBar : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(bool showVersion READ showVersion WRITE setShowVersion)
public:
    explicit RibbonBottomBar(QWidget *parent = nullptr);
    QHBoxLayout *leftContent() const { return left; }
    QHBoxLayout *rightContent() const { return right; }
    bool showVersion() const { return !version->isHidden(); }
    void setShowVersion(bool visible) { version->setVisible(visible); }
protected:
    void paintEvent(QPaintEvent *) override;
private:
    QHBoxLayout *left;
    QHBoxLayout *right;
    QAbstractButton *version;
};

class RibbonWindow : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(int borderWidth READ borderWidth)
    Q_PROPERTY(int borderRadius READ borderRadius)
    Q_PROPERTY(bool confirmedQuit READ confirmedQuit WRITE setConfirmedQuit)
public:
    enum Status { Standard, SingleTask, SingleInstance };
    Q_ENUM(Status)
    explicit RibbonWindow(QWidget *parent = nullptr);
    RibbonTitleBar *titleBar() const { return title; }
    RibbonTabBar *tabBar() const { return bar; }
    RibbonBottomBar *bottomBar() const { return bottom; }
    QVBoxLayout *contentLayout() const { return content; }
    RibbonPopup *popup();
    QWidget *messageBar() const { return messages; }
    void setMessageBar(QWidget *bar);
    void setTabBar(RibbonTabBar *tabs);
    void setView(QWidget *view);
    void setBottomBar(RibbonBottomBar *statusBar);
    int borderWidth() const;
    int borderRadius() const;
    bool confirmedQuit() const { return confirm; }
    void setConfirmedQuit(bool ask) { confirm = ask; }
    RibbonWindow *showWindow(const QString &key, std::function<RibbonWindow *()> factory,
                             Status status = Standard, const QVariantMap &args = {});
protected:
    bool event(QEvent *) override;
    bool eventFilter(QObject *, QEvent *) override;
    void paintEvent(QPaintEvent *) override;
    void changeEvent(QEvent *) override;
    void showEvent(QShowEvent *) override;
    void resizeEvent(QResizeEvent *) override;
    void closeEvent(QCloseEvent *) override;
private:
    void queueMessageLayout();
    void layoutMessages();
    QWidget *messageSpace = nullptr;
    bool messageLayoutPending = false;
    void updateFrame();
    RibbonTitleBar *title;
    QVBoxLayout *content;
    QVBoxLayout *frame;
    QPointer<RibbonTabBar> bar;
    QPointer<RibbonBottomBar> bottom;
    QPointer<QWidget> view;
    QPointer<QWidget> messages;
    RibbonPopup *panel = nullptr;
    RibbonPopupDialog *question = nullptr;
    QWidget *shade;
    QWidget *resizeFrame;
    bool confirm = false;
    QHash<QString, QPointer<RibbonWindow>> windows;
};

class RibbonBackStageGroup : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(QString groupName READ groupName WRITE setGroupName)
public:
    explicit RibbonBackStageGroup(QWidget *parent = nullptr);
    QVBoxLayout *contentLayout() const { return content; }
    QString groupName() const { return caption; }
    void setGroupName(const QString &text);
    void setTitleFontSize(int size);
    void setBackground(QColor color, int radius = 0);
protected:
    void paintEvent(QPaintEvent *) override;
    void updateMargins();
    QVBoxLayout *content;
    QString caption;
    int titleSize = 15;
    int inset = 0;
    bool divider = true;
    QColor fill = Qt::transparent;
    int corner = 0;
};

class RibbonBackStagePage : public RibbonBackStageGroup
{
    Q_OBJECT
    Q_PROPERTY(QString pageName READ pageName WRITE setPageName)
public:
    explicit RibbonBackStagePage(QWidget *parent = nullptr);
    QString pageName() const { return groupName(); }
    void setPageName(const QString &text) { setGroupName(text); }
    void setMargins(int size);
};

class RibbonBackStageMenuItem : public QAbstractButton
{
    Q_OBJECT
    Q_PROPERTY(QString menuText READ text WRITE setText)
    Q_PROPERTY(bool clickOnly READ clickOnly WRITE setClickOnly)
public:
    explicit RibbonBackStageMenuItem(QWidget *parent = nullptr);
    bool clickOnly() const { return actionOnly; }
    void setClickOnly(bool value) { actionOnly = value; }
    QSize sizeHint() const override;
protected:
    void paintEvent(QPaintEvent *) override;
    void nextCheckState() override {}
private:
    bool actionOnly = false;
};

class RibbonBackStageView : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(int currentIndex READ currentIndex WRITE setPage NOTIFY currentChanged)
    Q_PROPERTY(bool showBackBtn READ showBackBtn WRITE setShowBackBtn)
    Q_PROPERTY(bool blurEnabled READ blurEnabled WRITE setBlurEnabled)
public:
    enum MenuItemLocation { Head, Body, Tail };
    Q_ENUM(MenuItemLocation)
    explicit RibbonBackStageView(QWidget *parent = nullptr);
    int addItem(RibbonBackStageMenuItem *item, QWidget *page, MenuItemLocation section = Body);
    int addPage(const QString &text, QWidget *page, MenuItemLocation section = Body);
    int addPageFactory(const QString &text, RibbonTabPage::Factory factory, MenuItemLocation section = Body);
    int currentIndex() const { return current; }
    QWidget *page(int index) const;
    RibbonBackStageMenuItem *item(int index) const;
    bool showBackBtn() const { return !back->isHidden(); }
    void setShowBackBtn(bool visible) { back->setVisible(visible); }
    bool blurEnabled() const { return backdrop != nullptr; }
    void setBlurEnabled(bool visible);
    void setBackText(const QString &text) { back->setText(text); }
public slots:
    void setPage(int index);
    void open();
    void dismiss();
signals:
    void currentChanged(int index);
    void backBtnClicked();
protected:
    void resizeEvent(QResizeEvent *) override;
    void showEvent(QShowEvent *) override;
    void paintEvent(QPaintEvent *) override;
    void keyPressEvent(QKeyEvent *) override;
    bool eventFilter(QObject *object, QEvent *event) override;
private:
    struct Entry {
        RibbonBackStageMenuItem *button;
        QWidget *page;
        RibbonTabPage::Factory factory;
    };
    int append(Entry entry, MenuItemLocation section);
    void arrange();
    void moveIndicator(bool animate);
    void preload();
    RibbonBlur *backdrop = nullptr;
    QWidget *navigation;
    QWidget *indicator;
    QWidget *viewport;
    QWidget *actions;
    QAbstractButton *back;
    QVBoxLayout *sections[3];
    QWidget *rules[2];
    QScrollArea *body;
    QVector<Entry> entries;
    int current = -1;
    int previous = -1;
    QVariantAnimation transition;
    QVariantAnimation slide;
    QVariantAnimation selection;
};

} // namespace RibbonUIWidget
