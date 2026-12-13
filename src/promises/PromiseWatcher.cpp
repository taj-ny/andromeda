#include "PromiseWatcher.h"
#include <andromeda/EmbeddedScript.h>
#include <andromeda/Engine.h>

namespace Andromeda
{

PromiseWatcher::PromiseWatcher(QJSValue promise, Engine &engine)
    : m_promise(promise)
    , m_engine(engine)
{
    QJSEngine::setObjectOwnership(this, QJSEngine::CppOwnership);
}

void PromiseWatcher::start()
{
    const auto self = m_engine.qtEngine().newQObject(this);
    const auto initFunc = m_engine.evaluateOnce(ANDROMEDA_EMBEDDED_SCRIPT(R"(
        (promise, self) => {
            if (promise.__then) {
                promise.__then(self.onFulfilled, self.onRejected);
            } else {
                promise.then(self.onFulfilled, self.onRejected) ;
            }
        }
    )"));
    m_engine.call(initFunc, {m_promise, self});
}

void PromiseWatcher::onFulfilled(QJSValue value)
{
    Q_EMIT fulfilled(value);
}

void PromiseWatcher::onRejected(QJSValue value)
{
    Q_EMIT rejected(value);
}

}