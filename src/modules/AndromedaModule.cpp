#include "AndromedaModule.h"
#include <andromeda/Engine.h>

namespace Andromeda
{

AndromedaModule::AndromedaModule(Engine &engine)
    : QObjectBuiltinModule("andromeda")
    , m_engine(engine)
{
}

QJSValue AndromedaModule::require(QString module)
{
    const auto result = m_engine.importModule(module);
    if (result.isError()) {
        m_engine.qtEngine().throwError(result);
        return {};
    }
    return result;
}

}