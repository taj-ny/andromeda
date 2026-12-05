#include <andromeda/Engine.h>
#include <andromeda/modules/QObjectBuiltinModule.h>

namespace Andromeda
{

QObjectBuiltinModule::QObjectBuiltinModule(QString name)
    : BuiltinModule(std::move(name))
{
}

void QObjectBuiltinModule::registerAndInitialize(Engine &engine)
{
    auto object = engine.qtEngine().newQObject(this);
    initialize(object);
    engine.qtEngine().registerModule(name(), object);
}

}