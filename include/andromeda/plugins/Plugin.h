#pragma once

#include <QFuture>
#include <QObject>
#include <andromeda/andromeda_export.h>

namespace Andromeda
{

class PluginPreInitEvent;
class PluginInitEvent;
class PluginPostInitEvent;
class PluginUnloadEvent;

class ANDROMEDA_EXPORT Plugin
{
public:
    virtual ~Plugin() = default;

    virtual QFuture<void> preInit(PluginPreInitEvent &event) { return QtFuture::makeReadyVoidFuture(); }
    virtual QFuture<void> init(PluginInitEvent &event) { return QtFuture::makeReadyVoidFuture(); }
    virtual QFuture<void> postInit(PluginPostInitEvent &event) { return QtFuture::makeReadyVoidFuture(); }

    virtual QFuture<void> unload(PluginUnloadEvent &event) { return QtFuture::makeReadyVoidFuture(); }

protected:
    Plugin() = default;

private:
    Q_DISABLE_COPY_MOVE(Plugin)
};

}