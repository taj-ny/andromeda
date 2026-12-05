#pragma once

#include <QFuture>
#include <QJSValue>
#include <andromeda/Engine.h>
#include <andromeda/andromeda_export.h>

namespace Andromeda::Promises
{

ANDROMEDA_EXPORT bool isPromise(const QJSValue &value, Engine &engine);

ANDROMEDA_EXPORT QFuture<QJSValue> valueToFutureImpl(const QJSValue &value, Engine &engine);
ANDROMEDA_EXPORT QJSValue futureToPromiseImpl(QFuture<QJSValue> future, Engine &engine);

template<typename T = void>
QFuture<T> valueToFuture(const QJSValue &value, Engine &engine)
{
    const auto future = valueToFutureImpl(value, engine);
    if constexpr (std::is_void_v<T> || std::is_same_v<T, QJSValue>) {
        return future;
    } else {
        return future.then([&engine](const auto &jsValue) {
            return engine.qtEngine().fromScriptValue<T>(jsValue);
        });
    }
}

template<typename T = void>
QJSValue futureToPromise(QFuture<T> future, Engine &engine)
{
    QFuture<QJSValue> jsFuture;
    if constexpr (std::is_void_v<T>) {
        jsFuture = future.then([&engine]() {
            return QJSValue(QJSValue::UndefinedValue);
        });
    } else if constexpr (std::is_same_v<T, QJSValue>) {
        jsFuture = future;
    } else {
        jsFuture = future.then([&engine](const auto &value) {
            return engine.qtEngine().toScriptValue(value);
        });
    }
    return futureToPromiseImpl(jsFuture, engine);
}

}