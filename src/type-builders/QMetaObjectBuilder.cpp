#include "andromeda/EmbeddedScript.h"
#include <andromeda/Engine.h>
#include <andromeda/type-builders/QMetaObjectBuilder.h>

namespace Andromeda
{

QMetaObjectBuilder::QMetaObjectBuilder(const QMetaObject *metaObject)
    : m_metaObject(metaObject)
    , m_name(QString(metaObject->className()).section("::", -1))
{
    for (int i = 0; i < metaObject->methodCount(); i++) {
        const auto method = metaObject->method(i);
        m_constMethods.insert(method.name());
    }
}

QJSValue QMetaObjectBuilder::build(Engine &engine)
{
    QJSValue metaObject = engine.qtEngine().newQMetaObject(m_metaObject);
    QJSValue result = metaObject;

    bool patchConstructors = true;
    for (int i = 0; i < m_metaObject->constructorCount(); i++) {
        const auto constructor = m_metaObject->constructor(i);

        const auto lastParamIndex = constructor.parameterCount() - 1;
        if (lastParamIndex < 0) {
            patchConstructors = false;
            break;
        }

        if (constructor.parameterMetaType(lastParamIndex) != QMetaType::fromType<Andromeda::Engine *>()) {
            patchConstructors = false;
            break;
        }
    }
    if (patchConstructors) {
        const auto createConstructorFunc = engine.evaluateOnce(ANDROMEDA_EMBEDDED_SCRIPT(R"(
            (metaObject, engine) => {
                return function(...args) {
                    return new metaObject(...args, engine);
                };
            };
        )"));
        result = engine.call(createConstructorFunc, {metaObject, engine.qtEngine().newQObject(&engine)});
    }

    patchVariadicMethods(result, engine);
    return result;
}

QJSValue QMetaObjectBuilder::patchInstance(QJSValue instance, Engine &engine)
{
    patchVariadicMethods(instance, engine);
    return instance;
}

QJSValue QMetaObjectBuilder::patchInstance(QObject *instance, Engine &engine)
{
    const auto jsInstance = engine.qtEngine().newQObject(instance);
    patchInstance(jsInstance, engine);
    return jsInstance;
}

void QMetaObjectBuilder::patchVariadicMethods(QJSValue object, Engine &engine)
{
    const auto createVariadicMethodFunc = engine.evaluateOnce(ANDROMEDA_EMBEDDED_SCRIPT(R"(
        (object, jsName, name, normalArgCount) => {
            object[jsName] = function(...args) {
                if (!normalArgCount || normalArgCount == args.length) {
                    return this[name]([...args]);
                }

                return this[name](...args.slice(0, normalArgCount), args.slice(0, -normalArgCount));
            }
        }
    )"));
    std::set<QString> variadicMethodNames;
    for (int i = 0; i < m_metaObject->methodCount(); i++) {
        const auto method = m_metaObject->method(i);
        const QString name = method.name();
        if (!name.startsWith("js_") || variadicMethodNames.contains(name)) {
            continue;
        }

        const auto lastParamIndex = method.parameterCount() - 1;
        if (lastParamIndex < 0) {
            continue;
        }

        if (method.parameterMetaType(lastParamIndex) != QMetaType::fromType<QJSValueList>() || QString(method.parameterNames()[lastParamIndex]) != "varargs") {
            continue;
        }

        const auto nameWithoutPrefix = name.mid(3);
        if (m_constMethods.contains(nameWithoutPrefix)) {
            throw std::runtime_error(QString("Variadic method %2::%1 cannot be patched because the type already contains a Q_INVOKABLE method named '%3'.")
                                         .arg(name, m_metaObject->metaType().name(), nameWithoutPrefix)
                                         .toStdString());
        }

        engine.call(createVariadicMethodFunc, {object, name.mid(3), name, lastParamIndex});
        variadicMethodNames.insert(name);
    }
}

QMetaObjectBuilder &QMetaObjectBuilder::setName(QString name)
{
    m_name = name;
    return *this;
}

}