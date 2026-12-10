#include <andromeda/extensions/LoadedExtension.h>
#include <andromeda/plugins/PluginPreInitEvent.h>

namespace Andromeda
{

PluginPreInitEvent::PluginPreInitEvent(ExtensionMetadata metadata, std::vector<LoadedExtension *> loadedExtensions)
    : m_metadata(metadata)
{
    for (auto *extension : loadedExtensions) {
        m_loadedExtensions[extension->metadata().id()] = extension;
    }
}

}