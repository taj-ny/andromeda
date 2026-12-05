#pragma once

#include <QJSEngine>
#include <QMetaEnum>
#include <QObject>
#include <QPluginLoader>
#include <andromeda/andromeda_export.h>
#include <memory>

namespace Andromeda
{

class BuiltinModule;
class CoreModule;
class FulfillablePromise;
class InputBackend;
class Promise;

class ANDROMEDA_EXPORT Engine : public QObject
{
    Q_OBJECT

public:
    Engine();
    ~Engine() override;

    void registerBuiltinModule(const QString &name, std::unique_ptr<BuiltinModule> module);

    Q_INVOKABLE QJSValue importModule(const QString &module);

    /**
     * Same as QJSEngine::evaluate but with error logging.
     */
    QJSValue evaluate(const QString &script);
    QJSValue evaluateOnce(const QString &script);

    /**
     * Same as QJSEngine::newQMetaObject, but also adds all invokable methods from TStatic to TInstance.
     */
    template<typename TInstance, typename TStatic>
    QJSValue newQMetaObject()
    {
        QStringList staticMethodNames;
        for (int i = 0; i < TStatic::staticMetaObject.methodCount(); i++) {
            staticMethodNames.push_back(TStatic::staticMetaObject.method(i).name());
        }

        const auto instanceMetaObject = m_engine.newQMetaObject(&TInstance::staticMetaObject);
        const auto staticMetaObject = m_engine.newQMetaObject(&TStatic::staticMetaObject);
        const auto func = evaluateOnce(R"(
            (instanceMetaObject, staticMetaObject, staticMethodNames) => {
                const staticInstance = new staticMetaObject();
                for (let staticMethodName of staticMethodNames) {
                    instanceMetaObject[staticMethodName] = (...args) => staticInstance[staticMethodName](...args);
                }
            }
        )");
        call(func, {instanceMetaObject, staticMetaObject, m_engine.toScriptValue(staticMethodNames)});
        return instanceMetaObject;
    }

    QJSEngine &qtEngine() { return m_engine; }

    /**
     * @returns The engine for the specified object or nullptr.
     */
    static Engine *engineForObject(const QObject *object);

    /**
     * Same as QJSValue::call but with error logging.
     */
    QJSValue call(const QJSValue &function, const QJSValueList &args = {});

    Q_INVOKABLE QJSValue delay(int32_t value);
    Q_INVOKABLE void unhandledPromiseRejection(const QJSValue &value);

    static QString errorToString(const QJSValue &error);
    static void logError(const QJSValue &error);

private:
    QJSEngine m_engine;
    std::map<QString, std::unique_ptr<BuiltinModule>> m_builtinModules;
    std::map<QString, QJSValue> m_cachedScripts;

    inline static std::set<Engine *> s_engines;
};

}