#pragma once

#include <QtClassHelperMacros>
#include <andromeda/andromeda_export.h>
#include <vector>

namespace Andromeda
{

class LoadedExtension;

class ANDROMEDA_EXPORT PluginPreInitEvent
{
public:
    PluginPreInitEvent(std::vector<LoadedExtension *> loadedExtensions);

    const std::vector<LoadedExtension *> &loadedExtensions() { return m_loadedExtensions; }

private:
    Q_DISABLE_COPY_MOVE(PluginPreInitEvent)

    std::vector<LoadedExtension *> m_loadedExtensions;
};

}