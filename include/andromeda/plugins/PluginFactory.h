#pragma once

#include <QObject>
#include <andromeda/andromeda_export.h>
#include <memory>

#define ANDROMEDA_PLUGIN_FACTORY                                \
    Q_OBJECT                                                    \
    Q_PLUGIN_METADATA(IID "dev.taj-ny.andromeda.PluginFactory")

namespace Andromeda
{

class ANDROMEDA_EXPORT PluginFactory : public QObject
{
    Q_OBJECT

public:
    virtual ~PluginFactory() = default;

    virtual std::unique_ptr<QObject> createPlugin() = 0;

protected:
    PluginFactory() = default;
};

}