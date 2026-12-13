#pragma once

#include <QJSEngine>
#include <QMetaEnum>
#include <QObject>
#include <andromeda/andromeda_export.h>
#include <memory>

namespace Andromeda
{

class BuiltinModule;
class EmbeddedScript;
class Error;

class ANDROMEDA_EXPORT Engine : public QObject
{
    Q_OBJECT

public:
    Engine();
    ~Engine() override;

    QJSEngine &qtEngine() { return m_engine; }

    void registerBuiltinModule(std::unique_ptr<BuiltinModule> module);

    QJSValue importModule(QString module);

    /**
     * Same as QJSEngine::evaluate.
     * @throws Error The result is an error.
     */
    QJSValue evaluate(QString script, QString fileName = {}, int lineNumber = 1);
    /**
     * @see evaluate(QString, QString, int)
     */
    QJSValue evaluate(EmbeddedScript script);

    /**
     * Same as Engine::evaluate but caches the result, unless it is an error.
     * @see evaluate(QString, QString, int)
     */
    QJSValue evaluateOnce(QString script, QString fileName = {}, int lineNumber = 1);
    /**
     * Same as Engine::evaluate but caches the result, unless it is an error.
     * @see evaluate(EmbeddedScript)
     */
    QJSValue evaluateOnce(EmbeddedScript script);

    /**
     * Same as QJSValue::call.
     * @throws Error The result is an error.
     */
    QJSValue call(QJSValue function, QJSValueList args = {});
    /**
     * Same as Engine::call but catches the exception and immediately emits the unhandledError signal.
     * @see call
     */
    QJSValue catchCall(QJSValue function, QJSValueList args = {});

    /**
     * @returns The engine for the specified object or nullptr.
     */
    static Engine *engineForObject(const QObject *object);

    Q_INVOKABLE QJSValue delay(int32_t value);
    Q_INVOKABLE void unhandledPromiseRejection(QJSValue value);

Q_SIGNALS:
    /**
     * Emitted when an Error object and all of its copies are destroyed and its handled property is false. Also emitted on unhandled promise rejections.
     *
     * The error provided by this signal will never emit it, regardless of its handled property.
     */
    void unhandledError(const Error &error);

private:
    QJSEngine m_engine;
    std::map<QString, std::unique_ptr<BuiltinModule>> m_builtinModules;
    std::map<QString, QJSValue> m_cachedScripts;

    inline static std::set<Engine *> s_engines;
};

}
