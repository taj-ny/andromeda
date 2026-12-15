#pragma once

#include <QJSValueList>
#include <QObject>
#include <QVariant>
#include <andromeda/andromeda_export.h>

namespace Andromeda
{

class Engine;

/**
 * A signal that can be exposed to JavaScript. Unlike Qt's built-in signals, this one catches errors.
 */
class ANDROMEDA_EXPORT Signal : public QObject
{
    Q_OBJECT

public:
    /**
     * @param parent Set as this object's parent QObject.
     */
    Signal(QObject *parent, Engine &engine);

    /**
     * Connects this signal to a Qt signal, causing it to be emitted whenever the Qt one is.
     */
    template<typename TSender, typename TSignal>
    void connectToQtSignal(TSender *sender, TSignal signal)
    {
        QObject::connect(sender, signal, this, [this](const auto &...args) {
            emit(args...);
        });
    }

    Q_INVOKABLE void connect(QJSValue handler);
    Q_INVOKABLE void disconnect(QJSValue handler);

    void emit(QJSValueList args);
    void emit(QVariantList args);

    template<typename... TArgs>
    void emit(TArgs &&...args)
    {
        emit(QVariantList{QVariant::fromValue(std::forward<TArgs>(args))...});
    }

private:
    std::vector<QJSValue> m_handlers;
    Engine &m_engine;
};

}