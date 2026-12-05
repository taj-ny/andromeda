#pragma once

#include <QFuture>
#include <QObject>
#include <andromeda/andromeda_export.h>

namespace Andromeda
{

class RuntimePluginInitEvent;

class ANDROMEDA_EXPORT RuntimePlugin
{
public:
    virtual ~RuntimePlugin() = default;

    virtual QFuture<void> runtimeInit(RuntimePluginInitEvent &event) { return QtFuture::makeReadyVoidFuture(); }

protected:
    RuntimePlugin() = default;

private:
    Q_DISABLE_COPY_MOVE(RuntimePlugin)
};

}