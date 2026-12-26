#pragma once

#include <QJSEngine>
#include <QMetaEnum>
#include <QObject>
#include <andromeda/andromeda_export.h>
#include <andromeda/meta-types/MetaQGadgetT.h>
#include <andromeda/meta-types/MetaQObjectT.h>

namespace Andromeda
{

class AndromedaModule;
class EmbeddedScript;
class Error;
class MetaEnum;
class MetaQEnum;

struct BuiltinModule;

class ANDROMEDA_EXPORT Engine : public QObject
{
    Q_OBJECT

public:
    Engine();
    ~Engine() override;

    QJSEngine &qtEngine() { return m_engine; }

    /**
     * Extensions must use RuntimePluginInitEvent::registerBuiltinModule instead of this method.
     * @param owner Shown in exceptions/errors thrown when a module with the specified name has already been registered.
     * @throws Error A module with the specified name has already been registered.
     */
    void registerBuiltinModule(QString name, QJSValue value, std::optional<QString> owner = {});
    /**
     * Extensions must use RuntimePluginInitEvent::registerBuiltinModule instead of this method.
     * @param owner Shown in exceptions/errors thrown when a module with the specified name has already been registered.
     * @throws Error A module with the specified name has already been registered.
     */
    void registerBuiltinModule(QString name, QObject *value, std::optional<QString> owner = {});

    MetaEnum &metaEnum(QString name);
    template<typename T>
    MetaQEnum &metaQEnum()
    {
        return *metaQEnum(QMetaEnum::fromType<T>());
    }
    template<typename T>
    MetaQGadgetT<T> metaQGadget()
    {
        return metaQGadget(T::staticMetaObject, QMetaType::fromType<T>());
    }
    template<typename T>
    MetaQObjectT<T> metaQObject()
    {
        return metaQObject(T::staticMetaObject, QMetaType::fromType<T>());
    }

    /**
     * Supports CommonJS modules.
     * @throws Error The result is an error.
     */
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
     * Same as QJSValue::callWithInstance.
     * @throws Error The result is an error.
     */
    QJSValue callWithInstance(QJSValue function, QJSValue instance, QJSValueList args = {});
    /**
     * Same as Engine::callWithInstance but catches the exception and immediately emits the unhandledError signal.
     * @see call
     */
    QJSValue catchCallWithInstance(QJSValue function, QJSValue instance, QJSValueList args = {});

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
    MetaQEnum *metaQEnum(QMetaEnum qMetaEnum);
    MetaQGadget *metaQGadget(const QMetaObject &qMetaObject, QMetaType metaType);
    MetaQObject *metaQObject(const QMetaObject &qMetaObject, QMetaType metaType);

    QJSEngine m_engine;
    std::map<QString, BuiltinModule> m_builtinModules;
    std::map<QString, QJSValue> m_commonJsModules;
    std::map<QString, QJSValue> m_cachedScripts;

    std::map<QString, MetaEnum *> m_metaEnums;
    std::map<QString, MetaQEnum *> m_metaQEnums;
    std::map<QString, MetaQGadget *> m_metaQGadgets;
    std::map<QString, MetaQObject *> m_metaQObjects;
};

}
