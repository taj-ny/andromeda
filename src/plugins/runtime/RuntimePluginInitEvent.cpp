#include <andromeda/Engine.h>
#include <andromeda/plugins/runtime/RuntimePluginInitEvent.h>

namespace Andromeda
{

RuntimePluginInitEvent::RuntimePluginInitEvent(QString id, Engine &engine)
    : m_id(id)
    , m_engine(engine)
{
}

RuntimePluginInitEvent::~RuntimePluginInitEvent() = default;

void RuntimePluginInitEvent::registerBuiltinModule(QString name, QJSValue value)
{
    m_engine.registerBuiltinModule(name, value, m_id);
}

void RuntimePluginInitEvent::registerBuiltinModule(QString name, QObject *value)
{
    m_engine.registerBuiltinModule(name, value, m_id);
}

}