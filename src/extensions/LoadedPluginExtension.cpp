#include <QJSEngine>
#include <andromeda/extensions/LoadedPluginExtension.h>

namespace Andromeda
{

LoadedPluginExtension::LoadedPluginExtension(ExtensionMetadata metadata, std::unique_ptr<QObject> instance, std::unique_ptr<QPluginLoader> loader)
    : LoadedExtension(std::move(metadata))
    , m_instance(std::move(instance))
    , m_loader(std::move(loader))
{
    QJSEngine::setObjectOwnership(instance.get(), QJSEngine::CppOwnership);
}

LoadedPluginExtension::~LoadedPluginExtension()
{
    m_instance.reset();
    if (m_loader) {
        m_loader->unload();
    }
}

}