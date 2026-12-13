#include "PromiseWatcher.h"
#include <QFuture>
#include <QJSValue>
#include <andromeda/EmbeddedScript.h>
#include <andromeda/Engine.h>
#include <andromeda/Error.h>
#include <andromeda/promises/Promises.h>
#include <qfuture.h>

namespace Andromeda::Promises
{

bool isPromise(QJSValue value, Engine &engine)
{
    const auto isPromiseFunc = engine.evaluateOnce(ANDROMEDA_EMBEDDED_SCRIPT("x => x?.then != undefined"));
    return engine.call(isPromiseFunc, {value}).toBool();
}

QFuture<QJSValue> valueToFutureImpl(QJSValue value, Engine &engine)
{
    if (!isPromise(value, engine)) {
        if (value.isError()) {
            return QtFuture::makeExceptionalFuture<QJSValue>(std::make_exception_ptr(Error(value, engine)));
        }
        return QtFuture::makeReadyValueFuture(value);
    }

    auto qtPromise = std::make_shared<QPromise<QJSValue>>();

    auto *promiseWatcher = new PromiseWatcher(value, engine);
    QObject::connect(
        promiseWatcher,
        &PromiseWatcher::fulfilled,
        promiseWatcher,
        [qtPromise, promiseWatcher](const auto &value) {
            qtPromise->addResult(value);
            qtPromise->finish();
            promiseWatcher->deleteLater();
        },
        Qt::SingleShotConnection);
    QObject::connect(
        promiseWatcher,
        &PromiseWatcher::rejected,
        promiseWatcher,
        [qtPromise, promiseWatcher, &engine](const auto &value) {
            qtPromise->setException(std::make_exception_ptr(Error(value, engine)));
            qtPromise->finish();
            promiseWatcher->deleteLater();
        },
        Qt::SingleShotConnection);

    qtPromise->start();
    promiseWatcher->start();
    return qtPromise->future();
}

QJSValue futureToPromiseImpl(QFuture<QJSValue> future, Engine &engine)
{
    const auto promiseFactoryFunc = engine.evaluateOnce(ANDROMEDA_EMBEDDED_SCRIPT(R"(
        functionHolder => {
            return new Promise((fulfill, reject) => {
                functionHolder.fulfill = fulfill;
                functionHolder.reject = reject;
            });
        }
    )"));
    const auto functionHolder = engine.qtEngine().newObject();
    const auto promise = promiseFactoryFunc.call({functionHolder});

    future
        .then([functionHolder](QJSValue value) {
            functionHolder.property("fulfill").call({value});
        })
        .onFailed([functionHolder](Error e) {
            functionHolder.property("reject").call({e.value()});
        });

    return promise;
}

}