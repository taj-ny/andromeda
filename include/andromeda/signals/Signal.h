#pragma once

#include <QJSValueList>
#include <QObject>
#include <QVariant>
#include <andromeda/andromeda_export.h>
#include <variant>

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
     * @param parent Must be an object constructed from JavaScript, otherwise the Signal will be invalid. The Signal's parent QObject is set to this.
     */
    Signal(QObject *parent);
    /**
     * @param parent Does not have to be constructed from JavaScript. The Signal's parent QObject is set to this.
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
    Engine *engine();

    std::vector<QJSValue> m_handlers;
    std::variant<Engine *, const QObject *> m_engineSource;
};

}