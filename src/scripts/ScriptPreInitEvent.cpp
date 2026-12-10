#include "ScriptPreInitEvent.h"
#include "JsLoadedExtension.h"

namespace Andromeda
{

ScriptPreInitEvent::ScriptPreInitEvent(std::unique_ptr<PluginPreInitEvent> parent, Engine &engine)
    : m_parent(std::move(parent))
{
    for (auto &[id, extension] : m_parent->loadedExtensions()) {
        m_loadedExtensions[id] = QVariant::fromValue(JsLoadedExtension(extension, engine));
    }
}

ScriptPreInitEvent::~ScriptPreInitEvent() = default;

JsExtensionMetadata ScriptPreInitEvent::metadata() const
{
    return m_parent->metadata();
}

}