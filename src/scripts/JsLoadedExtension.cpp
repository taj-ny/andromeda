#include "JsLoadedExtension.h"
#include <andromeda/Engine.h>
#include <andromeda/extensions/LoadedPluginExtension.h>
#include <andromeda/extensions/LoadedScriptExtension.h>

namespace Andromeda
{

JsLoadedExtension::JsLoadedExtension(LoadedExtension *wrappee, Engine &engine)
    : m_wrappee(wrappee)
{
    if (auto *plugin = dynamic_cast<LoadedPluginExtension *>(wrappee)) {
        m_instance = engine.qtEngine().newQObject(&plugin->instance());
    } else if (auto *script = dynamic_cast<LoadedScriptExtension *>(wrappee)) {
        m_instance = script->instance();
    }
}

JsExtensionMetadata JsLoadedExtension::metadata() const
{
    return m_wrappee->metadata();
}

}