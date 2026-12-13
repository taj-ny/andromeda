#include "scripts/ScriptPreInitEvent.h"
#include "scripts/runtime/RuntimeScriptInitEvent.h"
#include <QDir>
#include <QFileInfo>
#include <QStandardPaths>
#include <QtConcurrentRun>
#include <QtEnvironmentVariables>
#include <andromeda/Engine.h>
#include <andromeda/Error.h>
#include <andromeda/extensions/ExtensionDependency.h>
#include <andromeda/extensions/ExtensionLifecyclePhaseException.h>
#include <andromeda/extensions/ExtensionLifecyclePhaseExecutor.h>
#include <andromeda/extensions/ExtensionManager.h>
#include <andromeda/extensions/ExtensionMetadata.h>
#include <andromeda/extensions/InstalledExtension.h>
#include <andromeda/extensions/LoadedPluginExtension.h>
#include <andromeda/extensions/LoadedScriptExtension.h>
#include <andromeda/modules/BuiltinModule.h>
#include <andromeda/plugins/Plugin.h>
#include <andromeda/plugins/PluginFactory.h>
#include <andromeda/plugins/PluginInitEvent.h>
#include <andromeda/plugins/PluginPostInitEvent.h>
#include <andromeda/plugins/PluginPreInitEvent.h>
#include <andromeda/plugins/PluginUnloadEvent.h>
#include <andromeda/plugins/runtime/RuntimePlugin.h>
#include <andromeda/plugins/runtime/RuntimePluginInitEvent.h>
#include <andromeda/promises/Promises.h>
#include <vector>

namespace Andromeda
{

ExtensionManager::ExtensionManager(Engine &engine)
    : m_engine(engine)
{
    const auto defaultPath = QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation) + "/andromeda/extensions";
    for (const auto &path : qEnvironmentVariable("ANDROMEDA_EXTENSION_PATH", defaultPath).split(':')) {
        m_packageDirectories.push_back(path);
    }
}

ExtensionManager::~ExtensionManager() = default;

QFuture<void> ExtensionManager::executeLoadPhase()
{
    return findInstalledExtensions().then(this, [this](const std::vector<InstalledExtension> &installedExtensions) {
        std::vector<ExtensionMetadata> allExtensions;
        for (const auto &installedExtension : installedExtensions) {
            allExtensions.push_back(installedExtension.metadata());
        }
        for (const auto &plugin : m_builtinPlugins) {
            allExtensions.push_back(plugin->metadata());
        }
        for (const auto &script : m_builtinScripts) {
            allExtensions.push_back(script.metadata());
        }
        for (const auto &dummyExtension : m_dummyExtensions) {
            allExtensions.push_back(dummyExtension);
        }

        struct ExtensionToLoad
        {
            bool required{};
            QStringList dependants;
        };
        std::map<QString, ExtensionToLoad> extensionsToLoad;
        const auto addExtensionToLoad = [&allExtensions,
                                         &extensionsToLoad](this const auto &self, const ExtensionDependency &dependency, const QString &dependant) -> void {
            auto &extensionToLoad = extensionsToLoad[dependency.id()];
            if (!dependency.optional()) {
                extensionToLoad.required = true;
                extensionToLoad.dependants.push_back(dependant);
            }

            // Add sub-dependencies
            auto it = std::find_if(allExtensions.begin(), allExtensions.end(), [&dependency](const auto &metadata) {
                return metadata.id() == dependency.id();
            });
            if (it != allExtensions.end()) {
                for (const auto &subDependency : it->dependencies()) {
                    self(subDependency, it->id());
                }
            }
        };

        for (const auto &consumerDependency : m_consumerDependencies) {
            addExtensionToLoad(consumerDependency, {""});
        }

        std::vector<ExtensionLifecyclePhaseExceptionEntry> exceptions;
        std::map<QString, ExtensionToLoad> nonExistentExtensions;

        for (const auto &[id, data] : extensionsToLoad) {
            const auto addException = [&id, &exceptions](const auto &exception) {
                exceptions.emplace_back(id, std::make_exception_ptr(exception));
            };
            const auto addMessageException = [&addException](const QString &message) {
                addException(std::runtime_error(message.toStdString()));
            };

            auto metadataIt = std::find_if(allExtensions.begin(), allExtensions.end(), [&id](const auto &metadata) {
                return metadata.id() == id;
            });
            if (metadataIt == allExtensions.end()) {
                auto quotedDependants = data.dependants;
                quotedDependants.replaceInStrings("^(.*)$", "'\\1'");
                addMessageException(QString("Not found but is a required dependency of [%1].").arg(quotedDependants.join(", ")));
                continue;
            }

            const auto metadata = *metadataIt;
            if (metadata.builtin()) {
                auto pluginIt = std::find_if(m_builtinPlugins.begin(), m_builtinPlugins.end(), [&id](const auto &builtinPlugin) {
                    return builtinPlugin->metadata().id() == id;
                });
                if (pluginIt != m_builtinPlugins.end()) {
                    m_loadedPlugins.push_back(std::move(*pluginIt));
                    m_builtinPlugins.erase(pluginIt);
                    continue;
                }

                auto scriptIt = std::find_if(m_builtinScripts.begin(), m_builtinScripts.end(), [&id](const auto &builtinScript) {
                    return builtinScript.metadata().id() == id;
                });
                if (scriptIt != m_builtinScripts.end()) {
                    m_loadedScripts.push_back(std::move(*scriptIt));
                    m_loadedScripts.erase(scriptIt);
                    continue;
                }

                auto dummyIt = std::find_if(m_dummyExtensions.begin(), m_dummyExtensions.end(), [&id](const auto &dummyExtension) {
                    return dummyExtension.id() == id;
                });
                if (dummyIt != m_dummyExtensions.end()) {
                    continue;
                }

                addMessageException("Marked as built-in but not added with ExtensionManager::addBuiltinExtension.");
                continue;
            }

            const QFileInfo file(metadata.packagePath() + "/" + metadata.file());
            if (!file.exists()) {
                addMessageException(QString("File '%1' does not exist.").arg(file.absoluteFilePath()));
                continue;
            }

            if (file.suffix() == "js") {
                const auto module = m_engine.qtEngine().importModule(file.absoluteFilePath());
                if (module.isError()) {
                    addException(Error(module, m_engine));
                    continue;
                }

                const auto defaultExport = module.property("default");
                if (defaultExport.isError()) {
                    addException(Error(defaultExport, m_engine));
                }

                m_loadedScripts.emplace_back(metadata, defaultExport);
            } else if (file.completeSuffix().startsWith("so")) {
                auto loader = std::make_unique<QPluginLoader>(file.absoluteFilePath());
                loader->setLoadHints({});
                if (!loader->load()) {
                    addMessageException(loader->errorString());
                    continue;
                }

                auto factory = dynamic_cast<PluginFactory *>(loader->instance());
                if (!factory) {
                    addMessageException("Plugin does not contain a PluginFactory.");
                    continue;
                }

                auto instance = factory->createPlugin();
                if (!instance) {
                    addMessageException("PluginFactory::createPlugin() returned nullptr.");
                }

                m_loadedPlugins.push_back(std::make_unique<LoadedPluginExtension>(metadata, std::move(instance), std::move(loader)));
            } else {
                addMessageException(QString("File '%1' has an unsupported extension.").arg(file.absoluteFilePath()));
                continue;
            }
        }

        if (exceptions.size()) {
            throw ExtensionLifecyclePhaseException("load", exceptions);
        }
    });
}

void ExtensionManager::addDependency(ExtensionDependency dependency)
{
    m_consumerDependencies.push_back(std::move(dependency));
}

void ExtensionManager::addBuiltinExtension(ExtensionMetadata metadata)
{
    metadata.setBuiltin(true);
    m_dummyExtensions.push_back(std::move(metadata));
}

void ExtensionManager::addBuiltinExtension(ExtensionMetadata metadata, QJSValue instance)
{
    metadata.setBuiltin(true);
    m_builtinScripts.emplace_back(std::move(metadata), std::move(instance));
}

void ExtensionManager::addBuiltinExtension(ExtensionMetadata metadata, std::unique_ptr<QObject> instance)
{
    metadata.setBuiltin(true);
    m_builtinPlugins.push_back(std::make_unique<LoadedPluginExtension>(std::move(metadata), std::move(instance), nullptr));
}

QFuture<std::vector<InstalledExtension>> ExtensionManager::findInstalledExtensions() const
{
    return QtConcurrent::run([packageDirectories = m_packageDirectories]() {
        std::vector<InstalledExtension> result;
        for (const auto &path : packageDirectories) {
            const QDir dir(path);
            if (!dir.exists()) {
                continue;
            }

            for (const auto &package : dir.entryInfoList(QDir::Filter::Dirs)) {
                QFile metadataFile(package.absoluteFilePath() + "/metadata.json");
                if (!metadataFile.exists()) {
                    continue;
                }

                if (!metadataFile.open(QIODeviceBase::ReadOnly | QIODeviceBase::Text)) {
                    continue; // TODO
                }

                QJsonDocument json = QJsonDocument::fromJson(metadataFile.readAll());
                ExtensionMetadata metadata(json.object());
                metadata.setPackagePath(package.absoluteFilePath());
                result.emplace_back(metadata);
            }
        }

        return result;
    });
}

QFuture<void> ExtensionManager::executePreInitPhase()
{
    ExtensionLifecyclePhaseExecutor executor("preInit", *this, m_engine);
    std::vector<LoadedExtension *> loadedExtensions = this->loadedExtensions();

    executor.setupPluginPhase<Plugin, &Plugin::preInit, PluginPreInitEvent>([loadedExtensions](auto &plugin, auto &instance) {
        return std::make_unique<PluginPreInitEvent>(plugin.metadata(), loadedExtensions);
    });
    executor.setupScriptPhase<ScriptPreInitEvent>([this, loadedExtensions](auto &script) {
        return std::make_unique<ScriptPreInitEvent>(std::make_unique<PluginPreInitEvent>(script.metadata(), loadedExtensions), m_engine);
    });

    return executor.execute();
}

QFuture<void> ExtensionManager::executeInitPhase()
{
    ExtensionLifecyclePhaseExecutor executor("init", *this, m_engine);

    executor.setupPluginPhase<Plugin, &Plugin::init, PluginInitEvent>([](auto &plugin, auto &instance) {
        return std::make_unique<PluginInitEvent>();
    });
    executor.setupScriptPhase();

    return executor.execute();
}

QFuture<void> ExtensionManager::executeRuntimeInitPhase()
{
    ExtensionLifecyclePhaseExecutor executor("runtimeInit", *this, m_engine);
    auto modules = std::make_shared<std::map<QString, QString>>(); // <extension id, module name>

    executor.setupPluginPhase<RuntimePlugin, &RuntimePlugin::runtimeInit, RuntimePluginInitEvent>(
        [this](auto &plugin, auto &instance) {
            return std::make_unique<RuntimePluginInitEvent>(m_engine);
        },
        [this, modules](auto &plugin, auto &instance, auto &event) {
            for (auto &module : event.builtinModulesRef()) {
                const auto &name = module->name();
                if (modules->contains(name)) {
                    throw std::runtime_error(QString("Module '%1' has already been registered by extension '%2'.").arg(name, (*modules)[name]).toStdString());
                }

                m_engine.registerBuiltinModule(std::move(module));
                (*modules)[name] = plugin.metadata().id();
            };
        });

    executor.setupScriptPhase<RuntimeScriptInitEvent>(
        [this](auto &script) {
            return std::make_unique<RuntimeScriptInitEvent>(m_engine);
        },
        [this, modules](auto &script, auto &event) {
            for (auto &module : event.builtinModules()) {
                const auto &name = module->name();
                if (modules->contains(name)) {
                    throw std::runtime_error(QString("Module '%1' has already been registered by extension '%2'.").arg(name, (*modules)[name]).toStdString());
                }

                m_engine.registerBuiltinModule(std::move(module));
                (*modules)[name] = script.metadata().id();
            }
        });

    return executor.execute();
}

QFuture<void> ExtensionManager::executePostInitPhase()
{
    ExtensionLifecyclePhaseExecutor executor("postInit", *this, m_engine);

    executor.setupPluginPhase<Plugin, &Plugin::postInit, PluginPostInitEvent>([](auto &plugin, auto &instance) {
        return std::make_unique<PluginPostInitEvent>();
    });
    executor.setupScriptPhase();

    return executor.execute();
}

QFuture<void> ExtensionManager::executeUnloadPhase()
{
    ExtensionLifecyclePhaseExecutor executor("unload", *this, m_engine);

    executor.setupPluginPhase<Plugin, &Plugin::unload, PluginUnloadEvent>([](auto &plugin, auto &instance) {
        return std::make_unique<PluginUnloadEvent>();
    });
    executor.setupScriptPhase();

    return executor.execute();
}

std::vector<LoadedExtension *> ExtensionManager::loadedExtensions()
{
    std::vector<LoadedExtension *> result;
    for (const auto &plugin : m_loadedPlugins) {
        result.push_back(plugin.get());
    }
    for (auto &script : m_loadedScripts) {
        result.push_back(&script);
    }
    return result;
}

}