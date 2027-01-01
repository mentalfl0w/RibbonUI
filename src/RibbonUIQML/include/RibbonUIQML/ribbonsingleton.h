#ifndef RIBBONSINGLETON_H
#define RIBBONSINGLETON_H

#include <QCoreApplication>
#include <QObject>
#include <QPointer>
#include <QQmlEngine>

// QML owns each engine's singleton. A weak reference keeps the legacy C++
// getter useful for a single engine without extending the engine's lifetime.
// For multiple engines, use QQmlEngine::singletonInstance on the desired engine.
template<typename T>
struct RibbonSingletonState
{
    QPointer<T> managed;
    QPointer<T> standalone;
};

#define RIBBON_SINGLETON(X)                                                                  \
public:                                                                                      \
    static X *create(QQmlEngine *engine, QJSEngine *)                                        \
    {                                                                                        \
        if (!engine)                                                                         \
            return getInstance();                                                            \
        auto &state = singletonState();                                                       \
        X *item = state.standalone.data();                                                    \
        if (item) {                                                                          \
            state.standalone.clear();                                                        \
            item->setParent(nullptr);                                                        \
        } else {                                                                             \
            item = new X;                                                                    \
        }                                                                                    \
        state.managed = item;                                                                \
        if (QT_VERSION >= QT_VERSION_CHECK(6, 0, 0))                                         \
            queueEngineBinding(item);                                                        \
        return item;                                                                         \
    }                                                                                        \
    static X *getInstance()                                                                  \
    {                                                                                        \
        auto &state = singletonState();                                                       \
        if (state.managed)                                                                   \
            return state.managed.data();                                                     \
        if (!state.standalone) {                                                             \
            state.standalone = new X;                                                        \
            state.standalone->setParent(QCoreApplication::instance());                        \
        }                                                                                    \
        return state.standalone.data();                                                      \
    }                                                                                        \
    static void destroy()                                                                    \
    {                                                                                        \
        delete singletonState().standalone.data();                                           \
    }                                                                                        \
protected:                                                                                   \
    static RibbonSingletonState<X> &singletonState()                                          \
    {                                                                                        \
        static thread_local RibbonSingletonState<X> state;                                   \
        return state;                                                                        \
    }                                                                                        \
    static void queueEngineBinding(X *item)                                                  \
    {                                                                                        \
        QMetaObject::invokeMethod(item, [item]() {                                           \
            if (!qmlEngine(item))                                                            \
                return;                                                                      \
            if (item->metaObject() == &X::staticMetaObject)                                  \
                singletonState().managed = item;                                             \
            item->bindEngine();                                                              \
        }, Qt::QueuedConnection);                                                            \
    }                                                                                        \
    bool bindEngineBegin() const { return qmlEngine(this) != nullptr; }                       \
    void initialBind()                                                                       \
    {                                                                                        \
        /* Qt 5's generated registrar calls the public constructor, not create(). */          \
        if (QT_VERSION < QT_VERSION_CHECK(6, 0, 0))                                          \
            queueEngineBinding(this);                                                        \
    }                                                                                        \
private:                                                                                     \
    Q_DISABLE_COPY_MOVE(X)

#endif // RIBBONSINGLETON_H
