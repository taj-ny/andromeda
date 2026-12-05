#pragma once

#include <QtClassHelperMacros>
#include <andromeda/andromeda_export.h>

namespace Andromeda
{

class ANDROMEDA_EXPORT PluginPostInitEvent
{
public:
    PluginPostInitEvent() = default;

private:
    Q_DISABLE_COPY_MOVE(PluginPostInitEvent)
};

}