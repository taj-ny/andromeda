#include <QMetaMethod>
#include <andromeda/EmbeddedScript.h>
#include <andromeda/Engine.h>
#include <andromeda/meta-types/MetaQObject.h>

namespace Andromeda
{

MetaQObject::MetaQObject(const QMetaObject &metaObject, Engine &engine)
    : MetaObject(metaObject, engine)
    , m_engine(engine)
{
    const auto createConstructorFunc = engine.evaluateOnce(ANDROMEDA_EMBEDDED_SCRIPT(R"(
        (metaObject, qMetaObject, engine) => {
            return function(...args) {
                if (engine) {
                    args.push(engine);
                }

                const instance = new qMetaObject(...args);
                metaObject.registerNewInstance(instance, instance);
                return instance;
            };
        };
    )"));
    const auto constructor = engine.call(createConstructorFunc,
                                         {m_engine.qtEngine().newQObject(this),
                                          jsQMetaObject(),
                                          allConstructorsHaveEngineParam() ? engine.qtEngine().newQObject(&engine) : QJSValue::UndefinedValue});
    setCustomConstructor(constructor);

    patch();
}

QJSValue MetaQObject::qObjectToJsValue(QObject *instance)
{
    if (!m_instances.contains(instance)) {
        return {};
    }
    return m_instances[instance];
}

QObject *MetaQObject::jsValueToQObject(QJSValue value)
{
    for (const auto &[instance, jsValue] : m_instances) {
        if (jsValue.strictlyEquals(value)) {
            return instance;
        }
    }
    return {};
}

void MetaQObject::registerInstance(QObject *instance)
{
    auto jsValue = m_engine.qtEngine().newQObject(instance);
    patch(jsValue);
    registerInstance(instance, jsValue);
}

void MetaQObject::registerInstance(QObject *instance, QJSValue jsValue)
{
    connect(instance, &QObject::destroyed, this, &MetaQObject::onInstanceDestroyed);
    m_instances[instance] = jsValue;
}

void MetaQObject::onInstanceDestroyed(QObject *instance)
{
    m_instances.erase(instance);
}

}