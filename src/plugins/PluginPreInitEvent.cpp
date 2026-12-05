#include <andromeda/extensions/LoadedExtension.h>
#include <andromeda/plugins/PluginPreInitEvent.h>

namespace Andromeda
{

PluginPreInitEvent::PluginPreInitEvent(std::vector<LoadedExtension *> loadedExtensions)
{
    for (auto *extension : loadedExtensions) {
        m_loadedExtensions[extension->metadata().id()] = extension;
    }
}

}