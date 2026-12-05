#pragma once

#include <QString>
#include <QtClassHelperMacros>
#include <andromeda/andromeda_export.h>
#include <map>

namespace Andromeda
{

class LoadedExtension;

class ANDROMEDA_EXPORT PluginPreInitEvent
{
public:
    PluginPreInitEvent(std::vector<LoadedExtension *> loadedExtensions);

    /**
     * Key - extension ID
     */
    const std::map<QString, LoadedExtension *> &loadedExtensions() { return m_loadedExtensions; }

private:
    Q_DISABLE_COPY_MOVE(PluginPreInitEvent)

    std::map<QString, LoadedExtension *> m_loadedExtensions;
};

}