#include "RuntimeScriptInitEvent.h"
#include <QJSValueIterator>
#include <andromeda/Engine.h>
#include <andromeda/Error.h>
#include <andromeda/plugins/runtime/RuntimePluginInitEvent.h>

namespace Andromeda
{

RuntimeScriptInitEvent::RuntimeScriptInitEvent(std::unique_ptr<RuntimePluginInitEvent> wrappee)
    : m_wrappee(std::move(wrappee))
{
}

RuntimeScriptInitEvent::~RuntimeScriptInitEvent() = default;

void RuntimeScriptInitEvent::registerBuiltinModule(QString name, QJSValue module)
{
    try {
        m_wrappee->registerBuiltinModule(name, module);
    } catch (const Error &e) {
        e.throwInEngine();
        return;
    }
}

}