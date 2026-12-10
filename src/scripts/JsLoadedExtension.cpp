#include "JsLoadedExtension.h"
#include <andromeda/Engine.h>
#include <andromeda/extensions/LoadedPluginExtension.h>
#include <andromeda/extensions/LoadedScriptExtension.h>

namespace Andromeda
{

JsLoadedExtension::JsLoadedExtension(LoadedExtension *parent, Engine &engine)
    : m_parent(parent)
{
    if (auto *plugin = dynamic_cast<LoadedPluginExtension *>(parent)) {
        m_instance = engine.qtEngine().newQObject(&plugin->instance());
    } else if (auto *script = dynamic_cast<LoadedScriptExtension *>(parent)) {
        m_instance = script->instance();
    }
}

JsExtensionMetadata JsLoadedExtension::metadata() const
{
    return m_parent->metadata();
}

}