#include "JsLoadedExtension.h"
#include <andromeda/Engine.h>
#include <andromeda/extensions/LoadedPluginExtension.h>
#include <andromeda/extensions/LoadedScriptExtension.h>

namespace Andromeda
{

JsLoadedExtension::JsLoadedExtension(LoadedExtension &extension, Engine &engine)
{
    if (auto *plugin = dynamic_cast<LoadedPluginExtension *>(&extension)) {
        m_instance = engine.qtEngine().newQObject(&plugin->instance());
    } else if (auto *script = dynamic_cast<LoadedScriptExtension *>(&extension)) {
        m_instance = script->instance();
    }
}

}