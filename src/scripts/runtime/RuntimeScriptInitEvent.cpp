#include "RuntimeScriptInitEvent.h"
#include <QJSValueIterator>
#include <andromeda/Engine.h>
#include <andromeda/modules/QJSValueBuiltinModule.h>

namespace Andromeda
{

RuntimeScriptInitEvent::RuntimeScriptInitEvent(Engine &engine)
    : m_builtinModules(engine.qtEngine().newObject())
{
}

std::vector<std::unique_ptr<BuiltinModule>> RuntimeScriptInitEvent::builtinModules()
{
    std::vector<std::unique_ptr<BuiltinModule>> result;
    QJSValueIterator it(m_builtinModules);
    while (it.hasNext()) {
        it.next();
        result.push_back(std::make_unique<QJSValueBuiltinModule>(it.name(), it.value()));
    }
    return result;
}

}