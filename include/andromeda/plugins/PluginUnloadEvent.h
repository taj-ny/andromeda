#pragma once

#include <QtClassHelperMacros>
#include <andromeda/andromeda_export.h>

namespace Andromeda
{

class ANDROMEDA_EXPORT PluginUnloadEvent
{
public:
    PluginUnloadEvent() = default;

private:
    Q_DISABLE_COPY_MOVE(PluginUnloadEvent)
};

}