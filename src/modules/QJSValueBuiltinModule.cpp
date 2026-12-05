#include <andromeda/Engine.h>
#include <andromeda/modules/QJSValueBuiltinModule.h>

namespace Andromeda
{

QJSValueBuiltinModule::QJSValueBuiltinModule(QString name)
    : BuiltinModule(std::move(name))
{
}

void QJSValueBuiltinModule::registerAndInitialize(Engine &engine)
{
    auto object = m_value.value_or(engine.qtEngine().newObject());
    initialize(object);
    engine.qtEngine().registerModule(name(), object);
}

}