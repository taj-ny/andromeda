#pragma once

#include <QString>
#include <QtClassHelperMacros>
#include <andromeda/andromeda_export.h>
#include <andromeda/extensions/ExtensionMetadata.h>
#include <map>

namespace Andromeda
{

class LoadedExtension;

class ANDROMEDA_EXPORT PluginPreInitEvent
{
public:
    PluginPreInitEvent(ExtensionMetadata metadata, std::vector<LoadedExtension *> loadedExtensions);

    /**
     * Metadata for this plugin.
     */
    ExtensionMetadata metadata() const { return m_metadata; }
    /**
     * Key - extension ID
     */
    std::map<QString, LoadedExtension *> loadedExtensions() { return m_loadedExtensions; }

private:
    Q_DISABLE_COPY_MOVE(PluginPreInitEvent)

    ExtensionMetadata m_metadata;
    std::map<QString, LoadedExtension *> m_loadedExtensions;
};

}