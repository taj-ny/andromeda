#include <andromeda/extensions/LoadedExtension.h>
#include <andromeda/plugins/PluginPreInitEvent.h>

namespace Andromeda
{

PluginPreInitEvent::PluginPreInitEvent(QString extensionPackagePath, std::vector<LoadedExtension *> loadedExtensions)
    : m_extensionPackagePath(extensionPackagePath)
{
    for (auto *extension : loadedExtensions) {
        m_loadedExtensions[extension->metadata().id()] = extension;
    }
}

}