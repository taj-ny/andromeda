#include <andromeda/Engine.h>
#include <andromeda/modules/QJSValueBuiltinModule.h>

namespace Andromeda
{

QJSValueBuiltinModule::QJSValueBuiltinModule(QString name)
    : BuiltinModule(name)
{
}

QJSValueBuiltinModule::QJSValueBuiltinModule(QString name, QJSValue value)
    : BuiltinModule(name)
    , m_value(value)
{
}

void QJSValueBuiltinModule::registerAndInitialize(Engine &engine)
{
    auto object = m_value.value_or(engine.qtEngine().newObject());
    initialize(object);
    engine.qtEngine().registerModule(name(), object);
}

}