#include "ScriptPreInitEvent.h"
#include "JsLoadedExtension.h"

namespace Andromeda
{

ScriptPreInitEvent::ScriptPreInitEvent(std::unique_ptr<PluginPreInitEvent> wrappee, Engine &engine)
    : m_wrappee(std::move(wrappee))
{
    for (auto &[id, extension] : m_wrappee->loadedExtensions()) {
        m_loadedExtensions[id] = QVariant::fromValue(JsLoadedExtension(extension, engine));
    }
}

ScriptPreInitEvent::~ScriptPreInitEvent() = default;

JsExtensionMetadata ScriptPreInitEvent::metadata() const
{
    return m_wrappee->metadata();
}

}