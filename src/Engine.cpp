#include "modules/AndromedaModule.h"
#include <QTimer>
#include <andromeda/EmbeddedScript.h>
#include <andromeda/Engine.h>
#include <andromeda/Error.h>
#include <andromeda/modules/BuiltinModule.h>
#include <andromeda/promises/Promises.h>

namespace Andromeda
{

Engine::Engine()
{
    s_engines.insert(this);

    QJSEngine::setObjectOwnership(this, QJSEngine::CppOwnership);
    const auto self = m_engine.newQObject(this);

    const auto patchPromiseFunc = evaluate(ANDROMEDA_EMBEDDED_SCRIPT(R"(
        self => {
            const patch = (promise) => {
                promise.__then = promise.then;
                promise.then = function(onFulfilled, onRejected) {
                    this.__handled = true;
                    return patch(this.__then(onFulfilled, onRejected));
                };

                promise.__then(undefined, x => {
                    self.delay(100).__then(() => {
                        if (!promise.__handled) {
                            self.unhandledPromiseRejection(x);
                        }
                    })
                });

                return promise;
            }

            const _Promise = Promise;
            Promise = function(executor) {
                return patch(new _Promise((resolve, reject) => {
                    executor(resolve, reject);
                }));
            }
            Promise.all = _Promise.all;
            Promise.race = _Promise.race;
            Promise.reject = _Promise.reject;
            Promise.resolve = _Promise.resolve;
        }
    )"));
    call(patchPromiseFunc, {self});

    registerBuiltinModule(std::make_unique<AndromedaModule>(*this));
}

Engine::~Engine()
{
    s_engines.erase(this);
}

QJSValue Engine::importModule(QString module)
{
    if (m_builtinModules.contains(module)) {
        return m_builtinModules[module]->value();
    }

    return m_engine.importModule(module);
}

void Engine::registerBuiltinModule(std::unique_ptr<BuiltinModule> module)
{
    module->registerAndInitialize(*this);
    m_builtinModules[module->name()] = std::move(module);
}

QJSValue Engine::evaluate(QString script, QString fileName, int lineNumber)
{
    const auto result = m_engine.evaluate(script, fileName, lineNumber);
    if (result.isError()) {
        throw Error(result, *this);
    }

    return result;
}

QJSValue Engine::evaluate(EmbeddedScript script)
{
    return evaluate(script.script(), script.file(), script.line());
}

QJSValue Engine::evaluateOnce(QString script, QString fileName, int lineNumber)
{
    if (m_cachedScripts.contains(script)) {
        return m_cachedScripts.at(script);
    }
    return m_cachedScripts[script] = evaluate(script, fileName, lineNumber);
}

QJSValue Engine::evaluateOnce(EmbeddedScript script)
{
    return evaluateOnce(script.script(), script.file(), script.line());
}

QJSValue Engine::call(QJSValue function, QJSValueList args)
{
    const auto result = function.call(args);
    if (result.isError()) {
        throw Error(result, *this);
    }

    return result;
}

QJSValue Engine::catchCall(QJSValue function, QJSValueList args)
{
    try {
        return call(function, args);
    } catch (const Error &e) {
        return e.value();
    }
}

Engine *Engine::engineForObject(const QObject *object)
{
    for (auto *engine : s_engines) {
        if (qjsEngine(object) == &engine->m_engine) {
            return engine;
        }
    }

    // qCCritical(INPUTACTIONS_SCRIPTING).noquote().nospace() << "Failed to get engine for object " << object;
    return {};
}

QJSValue Engine::delay(int32_t value)
{
    auto promise = std::make_shared<QPromise<void>>();
    promise->start();
    QTimer::singleShot(value, [promise]() {
        promise->finish();
    });
    return Promises::futureToPromise(promise->future(), *this);
}

void Engine::unhandledPromiseRejection(QJSValue value)
{
    Error(value, *this);
}

}