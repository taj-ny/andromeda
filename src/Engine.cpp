#include "modules/AndromedaModule.h"
#include <QFile>
#include <QTimer>
#include <andromeda/EmbeddedScript.h>
#include <andromeda/Engine.h>
#include <andromeda/Error.h>
#include <andromeda/meta-types/MetaEnum.h>
#include <andromeda/meta-types/MetaQEnum.h>
#include <andromeda/promises/Promises.h>

namespace Andromeda
{

struct BuiltinModule
{
    QJSValue value;
    QString owner;
};

Engine::Engine()
{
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

    registerBuiltinModule("andromeda", AndromedaModule::create(*this));
}

Engine::~Engine() = default;

QJSValue Engine::importModule(QString module)
{
    if (m_builtinModules.contains(module)) {
        return m_builtinModules[module].value;
    } else if (m_commonJsModules.contains(module)) {
        return m_commonJsModules[module];
    }

    QFile file(module);
    if (!file.open(QIODeviceBase::ReadOnly | QIODeviceBase::Text)) {
        throw Error(m_engine.newErrorObject(QJSValue::GenericError, file.errorString()), *this);
    }

    QTextStream stream(&file);
    auto script = stream.readAll();

    if (!script.contains("__esModule")) {
        return m_engine.importModule(module);
    }

    script = QString("(exports) => {%1}").arg(script);
    auto result = m_engine.evaluate(script, module);
    if (result.isError()) {
        throw Error(result, *this);
    }

    const auto exports = m_engine.newObject();
    m_commonJsModules[module] = exports;
    result = result.call({exports});
    if (result.isError()) {
        m_commonJsModules.erase(module);
        throw Error(result, *this);
    }
    return exports;
}

void Engine::registerBuiltinModule(QString name, QJSValue value, std::optional<QString> owner)
{
    for (const auto &other : m_builtinModules) {
        if (name == other.first) {
            throw Error(m_engine.newErrorObject(QJSValue::GenericError, QString("Module %1 has already been registered by %2.").arg(name, other.second.owner)),
                        *this);
        }
    }

    m_builtinModules[name] = {
        .value = value,
        .owner = owner.value_or("unknown"),
    };
    m_engine.registerModule(name, value);
}

void Engine::registerBuiltinModule(QString name, QObject *value, std::optional<QString> owner)
{
    registerBuiltinModule(name, m_engine.newQObject(value), owner);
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

QJSValue Engine::callWithInstance(QJSValue function, QJSValue instance, QJSValueList args)
{
    const auto result = function.callWithInstance(instance, args);
    if (result.isError()) {
        throw Error(result, *this);
    }

    return result;
}

QJSValue Engine::catchCallWithInstance(QJSValue function, QJSValue instance, QJSValueList args)
{
    try {
        return callWithInstance(function, instance, args);
    } catch (const Error &e) {
        return e.value();
    }
}

MetaEnum &Engine::metaEnum(QString name)
{
    if (!m_metaEnums.contains(name)) {
        auto *metaEnum = new MetaEnum(*this);
        metaEnum->setParent(this);
        m_metaEnums[name] = metaEnum;
    }
    return *m_metaEnums[name];
}

MetaQEnum *Engine::metaQEnum(QMetaEnum qMetaEnum)
{
    const auto name = qMetaEnum.name();
    if (!m_metaQEnums.contains(name)) {
        auto *metaEnum = new MetaQEnum(qMetaEnum, *this);
        metaEnum->setParent(this);
        m_metaQEnums[name] = metaEnum;
    }
    return m_metaQEnums[name];
}

MetaQGadget *Engine::metaQGadget(const QMetaObject &qMetaObject, QMetaType metaType)
{
    const auto name = metaType.name();
    if (!m_metaQGadgets.contains(name)) {
        auto *metaGadget = new MetaQGadget(qMetaObject, *this);
        metaGadget->setParent(this);
        m_metaQGadgets[name] = metaGadget;
    }
    return m_metaQGadgets[name];
}

MetaQObject *Engine::metaQObject(const QMetaObject &qMetaObject, QMetaType metaType)
{
    const auto name = metaType.name();
    if (!m_metaQObjects.contains(name)) {
        auto *metaObject = new MetaQObject(qMetaObject, *this);
        metaObject->setParent(this);
        m_metaQObjects[name] = metaObject;
    }
    return m_metaQObjects[name];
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