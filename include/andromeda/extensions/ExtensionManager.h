#pragma once

#include <QFuture>
#include <QJSValue>
#include <QObject>
#include <QPluginLoader>
#include <andromeda/andromeda_export.h>
#include <andromeda/extensions/ExtensionMetadata.h>
#include <memory>
#include <vector>

namespace Andromeda
{

class Engine;
class ExtensionDependency;
class LoadedExtension;
class InstalledExtension;
class LoadedPluginExtension;
class PluginFactory;
class LoadedScriptExtension;

struct ConsumerDependency;
struct RequestedExtensionData;

class ANDROMEDA_EXPORT ExtensionManager : public QObject
{
    Q_OBJECT

public:
    ExtensionManager(Engine &engine);
    ~ExtensionManager() override;

    std::vector<LoadedExtension *> loadedExtensions();
    std::vector<QString> &extensionPackageDirectories() { return m_packageDirectories; }

    QFuture<std::vector<InstalledExtension>> findInstalledExtensions() const;

    void addDependency(ExtensionDependency dependency);

    /**
     * Adds a dummy extension which does not do anything. This can be used to allow extensions to add the consumer project as a dependency, preventing them
     * from also being loadable in unrelated projects also using Andromeda.
     */
    void addBuiltinExtension(ExtensionMetadata metadata);
    /**
     * Adds a built-in script.
     */
    void addBuiltinExtension(ExtensionMetadata metadata, QJSValue instance);
    /**
     * Adds a built-in plugin.
     * @param instance The object that would normally be returned by PluginFactory::createPlugin.
     */
    void addBuiltinExtension(ExtensionMetadata metadata, std::unique_ptr<QObject> instance);

    QFuture<void> executeLoadPhase();

    QFuture<void> executePreInitPhase();
    QFuture<void> executeRuntimeInitPhase();
    QFuture<void> executeInitPhase();
    QFuture<void> executePostInitPhase();

    QFuture<void> executeUnloadPhase();

private:
    std::vector<std::unique_ptr<LoadedPluginExtension>> m_loadedPlugins;
    std::vector<LoadedScriptExtension> m_loadedScripts;

    std::vector<ExtensionMetadata> m_dummyExtensions{};
    std::vector<std::unique_ptr<LoadedPluginExtension>> m_builtinPlugins;
    std::vector<LoadedScriptExtension> m_builtinScripts;
    std::vector<ExtensionDependency> m_consumerDependencies;

    std::vector<QString> m_packageDirectories;

    Engine &m_engine;
};

}