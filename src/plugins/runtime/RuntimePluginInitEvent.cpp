#include <andromeda/modules/BuiltinModule.h>
#include <andromeda/plugins/runtime/RuntimePluginInitEvent.h>

namespace Andromeda
{

RuntimePluginInitEvent::RuntimePluginInitEvent(Engine &engine)
    : m_engine(engine)
{
}

RuntimePluginInitEvent::~RuntimePluginInitEvent() = default;

}