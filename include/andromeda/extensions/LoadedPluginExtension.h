#pragma once

#include <QJSValue>
#include <QPluginLoader>
#include <andromeda/andromeda_export.h>
#include <andromeda/extensions/LoadedExtension.h>

namespace Andromeda
{

class ANDROMEDA_EXPORT LoadedPluginExtension : public LoadedExtension
{
public:
    LoadedPluginExtension(ExtensionMetadata metadata, std::unique_ptr<QObject> instance, std::unique_ptr<QPluginLoader> loader);
    ~LoadedPluginExtension();

    QObject &instance() { return *m_instance; }
    const QObject &instance() const { return *m_instance; }

private:
    Q_DISABLE_COPY_MOVE(LoadedPluginExtension)

    std::unique_ptr<QObject> m_instance;
    std::unique_ptr<QPluginLoader> m_loader;
};

}