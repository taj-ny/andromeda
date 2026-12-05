#include "RuntimeScriptInitEvent.h"
#include <andromeda/modules/QJSValueBuiltinModule.h>

namespace Andromeda
{

RuntimeScriptInitEvent::RuntimeScriptInitEvent(Engine &engine)
    : m_parent(engine)
{
}

// void RuntimeScriptInitEvent::addModule(const QString &name, QJSValue value)
// {
//     auto module = std::make_unique<QJSValueBuiltinModule>(name);
//     module->setValue(std::move(value));
//     m_parent.builtinModules().push_back(std::move(module));
// }

}