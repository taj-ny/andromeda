#include <QMetaMethod>
#include <QMetaType>
#include <andromeda/EmbeddedScript.h>
#include <andromeda/Engine.h>
#include <andromeda/meta-types/MetaObject.h>

namespace Andromeda
{

MetaObject::MetaObject(const QMetaObject &metaObject, Engine &engine)
    : m_qMetaObject(metaObject)
    , m_jsQMetaObject(engine.qtEngine().newQMetaObject(&metaObject))
    , m_engine(engine)
{
    wrapVariadicMethods();
}

bool MetaObject::allConstructorsHaveEngineParam()
{
    for (int i = 0; i < m_qMetaObject.constructorCount(); i++) {
        const auto constructor = m_qMetaObject.constructor(i);

        const auto lastParamIndex = constructor.parameterCount() - 1;
        if (lastParamIndex < 0) {
            return false;
        }

        if (constructor.parameterMetaType(lastParamIndex) != QMetaType::fromType<Engine *>()) {
            return false;
        }
    }
    return true;
}

void MetaObject::patch()
{
    patch(m_jsQMetaObject);
    jsValue().setProperty("andromedaMetaObject", m_engine.qtEngine().newQObject(this));
}

void MetaObject::patch(QJSValue object)
{
    for (const auto &[name, method] : m_customMethods) {
        if (object.hasProperty(name)) {
            throw std::runtime_error(QString("Custom method %1::%2 cannot be created because the type already contains a Q_INVOKABLE method named '%3'.")
                                         .arg(m_qMetaObject.metaType().name(), +"js_" + name, name)
                                         .toStdString());
        }

        object.setProperty(name, method);
    }
}

void MetaObject::wrapVariadicMethods()
{
    const auto createVariadicMethodFunc = m_engine.evaluateOnce(ANDROMEDA_EMBEDDED_SCRIPT(R"(
        (name, normalArgCount) => {
            return function(...args) {
                if (!normalArgCount || normalArgCount == args.length) {
                    return this[name]([...args]);
                }

                return this[name](...args.slice(0, normalArgCount), args.slice(0, -normalArgCount));
            }
        }
    )"));
    std::set<QString> variadicMethodNames;
    for (int i = 0; i < m_qMetaObject.methodCount(); i++) {
        const auto method = m_qMetaObject.method(i);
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
        m_customMethods[nameWithoutPrefix] = m_engine.call(createVariadicMethodFunc, {name, lastParamIndex});
        variadicMethodNames.insert(name);
    }
}

QJSValue MetaObject::jsValue()
{
    return m_customConstructor.isUndefined() ? m_jsQMetaObject : m_customConstructor;
}

}