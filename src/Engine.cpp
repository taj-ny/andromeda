#include <QTimer>
#include <andromeda/Engine.h>
#include <andromeda/modules/BuiltinModule.h>
#include <andromeda/promises/Promises.h>

namespace Andromeda
{

Engine::Engine()
{
    s_engines.insert(this);

    QJSEngine::setObjectOwnership(this, QJSEngine::CppOwnership);
    const auto self = m_engine.newQObject(this);

    const auto initFunc = evaluate(R"(
        self => {
            require = self.importModule;
        }
    )");
    call(initFunc, {self});

    // TODO Maybe perform the unhandled promise check after garbage collection if possible
    const auto patchPromiseFunc = m_engine.evaluate(R"(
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
    )");
    call(patchPromiseFunc, {self});
}

Engine::~Engine()
{
    s_engines.erase(this);
}

QJSValue Engine::importModule(const QString &module)
{
    if (m_builtinModules.contains(module)) {
        return m_builtinModules[module]->value();
    }

    const auto result = m_engine.importModule(module);
    if (result.isError()) {
        logError(result);
    }

    return result;
}

void Engine::registerBuiltinModule(const QString &name, std::unique_ptr<BuiltinModule> module)
{
    module->registerAndInitialize(*this);
    m_builtinModules[module->name()] = std::move(module);
}

QJSValue Engine::evaluate(const QString &script)
{
    const auto result = m_engine.evaluate(script);
    if (result.isError()) {
        logError(result);
    }

    return result;
}

QJSValue Engine::evaluateOnce(const QString &script)
{
    if (m_cachedScripts.contains(script)) {
        return m_cachedScripts.at(script);
    }
    return m_cachedScripts[script] = evaluate(script);
}

QJSValue Engine::call(const QJSValue &function, const QJSValueList &args)
{
    const auto result = function.call(args);
    if (result.isError()) {
        logError(result);
    }

    return result;
}

QString Engine::errorToString(const QJSValue &error)
{
    const auto name = error.property("name").toString();
    const auto message = error.property("message").toString();
    auto file = error.property("fileName").toString();
    if (file.isEmpty()) {
        file = "None (defined in a YAML file)";
    }
    const auto lineNumber = error.property("lineNumber").toUInt();
    const auto stack = error.property("stack").toString();

    return QString();
    // return QString("%1: %2\nFile: %3\nLine: %4\nStack:\n%5\n").arg(name, message, file, QString::number(lineNumber), QStringHelpers::indented(stack, 4));
}

void Engine::logError(const QJSValue &error)
{
    // qCCritical(INPUTACTIONS_SCRIPTING).nospace().noquote() << "Uncaught script error\n" << errorToString(error);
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

void Engine::unhandledPromiseRejection(const QJSValue &value)
{
    qWarning() << value.toString();
}

}