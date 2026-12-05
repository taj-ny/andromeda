#include "PromiseWatcher.h"
#include <QFuture>
#include <QJSValue>
#include <andromeda/Engine.h>
#include <andromeda/JsException.h>
#include <andromeda/promises/Promises.h>
#include <qfuture.h>

namespace Andromeda::Promises
{

bool isPromise(const QJSValue &value, Engine &engine)
{
    const auto isPromiseFunc = engine.evaluateOnce("x => x?.then != undefined");
    return engine.call(isPromiseFunc, {value}).toBool();
}

QFuture<QJSValue> valueToFutureImpl(const QJSValue &value, Engine &engine)
{
    if (!isPromise(value, engine)) {
        if (value.isError()) {
            return QtFuture::makeExceptionalFuture<QJSValue>(std::make_exception_ptr(JsException(value)));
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
        [qtPromise, promiseWatcher](const auto &value) {
            qtPromise->setException(std::make_exception_ptr(JsException(value)));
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
    const auto promiseFactoryFunc = engine.evaluateOnce(R"(
        functionHolder => {
            return new Promise((fulfill, reject) => {
                functionHolder.fulfill = fulfill;
                functionHolder.reject = reject;
            });
        }
    )");
    const auto functionHolder = engine.qtEngine().newObject();
    const auto promise = promiseFactoryFunc.call({functionHolder});

    future
        .then([functionHolder](const QJSValue &value) {
            functionHolder.property("fulfill").call({value});
        })
        .onFailed([functionHolder](const JsException &e) {
            functionHolder.property("reject").call({e.value()});
        });

    return promise;
}

}