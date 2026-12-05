#include <andromeda/plugins/PluginPreInitEvent.h>

namespace Andromeda
{

PluginPreInitEvent::PluginPreInitEvent(std::vector<LoadedExtension *> loadedExtensions)
    : m_loadedExtensions(std::move(loadedExtensions))
{
}

}