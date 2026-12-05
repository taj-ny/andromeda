#include <QFuture>
#include <andromeda/Engine.h>
#include <andromeda/andromeda_export.h>
#include <andromeda/extensions/ExtensionLifecyclePhaseException.h>
#include <andromeda/extensions/ExtensionManager.h>
#include <andromeda/extensions/ExtensionMetadata.h>
#include <andromeda/extensions/LoadedPluginExtension.h>
#include <andromeda/extensions/LoadedScriptExtension.h>
#include <andromeda/promises/Promises.h>
#include <qfuture.h>

namespace Andromeda
{

class ANDROMEDA_EXPORT ExtensionLifecyclePhaseExecutor
{
public:
    ExtensionLifecyclePhaseExecutor(QString name, ExtensionManager &extensionManager, Engine &engine)
        : m_name(std::move(name))
        , m_extensionManager(extensionManager)
        , m_engine(engine)
    {
    }

    template<typename TPlugin, auto TPluginFunction, typename TPluginEvent>
    void setupPluginPhase(std::function<std::shared_ptr<TPluginEvent>(LoadedPluginExtension &plugin, TPlugin &instance)> factory)
    {
        m_pluginInstanceIsTPlugin = [](auto &instance) {
            return dynamic_cast<TPlugin *>(&instance);
        };
        m_pluginEventFactory = [factory = std::move(factory)](auto &plugin, auto &instance) -> std::shared_ptr<void> {
            return std::static_pointer_cast<void>(factory(plugin, dynamic_cast<TPlugin &>(instance)));
        };
        m_pluginFunctionCaller = [](auto &instance, auto *event) {
            return (dynamic_cast<TPlugin &>(instance).*TPluginFunction)(*static_cast<TPluginEvent *>(event));
        };
    }

    template<typename TPlugin, auto TPluginFunction, typename TPluginEvent>
    void setupPluginPhase(std::function<std::shared_ptr<TPluginEvent>(LoadedPluginExtension &plugin, TPlugin &instance)> factory,
                          std::function<QFuture<void>(LoadedPluginExtension &plugin, TPlugin &instance, TPluginEvent &event)> postInvocationHandler)
    {
        setupPluginPhase<TPlugin, TPluginFunction, TPluginEvent>(std::move(factory));
        m_pluginPostInvocationHandler = [postInvocationEventHandler = std::move(postInvocationHandler)](auto &plugin, auto &instance, auto *event) {
            return postInvocationEventHandler(plugin, dynamic_cast<TPlugin &>(instance), *static_cast<TPluginEvent *>(event));
        };
    }

    template<typename TPlugin, auto TPluginFunction, typename TPluginEvent>
    void setupPluginPhase(std::function<std::shared_ptr<TPluginEvent>(LoadedPluginExtension &plugin, TPlugin &instance)> factory,
                          std::function<void(LoadedPluginExtension &plugin, TPlugin &instance, TPluginEvent &event)> postInvocationHandler)
    {
        setupPluginPhase<TPlugin, TPluginFunction, TPluginEvent>(std::move(factory));
        m_pluginPostInvocationHandler = [postInvocationHandler = std::move(postInvocationHandler)](auto &plugin, auto &instance, auto *event) {
            postInvocationHandler(plugin, dynamic_cast<TPlugin &>(instance), *static_cast<TPluginEvent *>(event));
            return QtFuture::makeReadyVoidFuture();
        };
    }

    void setupScriptPhase(QString functionName) { m_scriptFunctionName = std::move(functionName); }

    template<typename TScriptEvent>
        requires(std::is_base_of_v<QObject, TScriptEvent>)
    void setupScriptPhase(QString functionName, std::function<std::shared_ptr<TScriptEvent>(LoadedScriptExtension &script)> factory)
    {
        setupScriptPhase(std::move(functionName));
        m_scriptEventFactory = [factory = std::move(factory)](auto &script) -> std::shared_ptr<QObject> {
            return factory(script);
        };
    }

    template<typename TScriptEvent>
        requires(std::is_base_of_v<QObject, TScriptEvent>)
    void setupScriptPhase(QString functionName, std::function<std::shared_ptr<TScriptEvent>(LoadedScriptExtension &script)> factory,
                          std::function<QFuture<void>(LoadedScriptExtension &script, TScriptEvent &event)> postInvocationHandler)
    {
        setupScriptPhase(std::move(functionName), std::move(factory));
        m_scriptPostInvocationHandler = [postInvocationHandler = std::move(postInvocationHandler)](auto &script, auto *event) {
            return postInvocationHandler(script, *static_cast<TScriptEvent *>(event));
        };
    }

    template<typename TScriptEvent>
        requires(std::is_base_of_v<QObject, TScriptEvent>)
    void setupScriptPhase(QString functionName, std::function<std::shared_ptr<TScriptEvent>(LoadedScriptExtension &script)> factory,
                          std::function<void(LoadedScriptExtension &script, TScriptEvent &event)> postInvocationHandler)
    {
        setupScriptPhase(std::move(functionName), std::move(factory));
        m_scriptPostInvocationHandler = [postInvocationHandler = std::move(postInvocationHandler)](auto &script, auto *event) {
            postInvocationHandler(script, *static_cast<TScriptEvent *>(event));
            return QtFuture::makeReadyVoidFuture();
        };
    }

    QFuture<void> execute(bool catchErrors = true)
    {
        std::vector<QFuture<void>> futures;
        std::vector<LoadedExtension *> extensions;

        if (m_pluginEventFactory) {
            for (auto *extension : m_extensionManager.loadedExtensions()) {
                auto *plugin = dynamic_cast<LoadedPluginExtension *>(extension);
                if (!plugin) {
                    continue;
                }

                if (!m_pluginInstanceIsTPlugin(plugin->instance())) {
                    continue;
                }

                auto event = m_pluginEventFactory(*plugin, plugin->instance());
                const auto future = QtFuture::makeReadyVoidFuture()
                                        .then([this, plugin, event]() {
                                            return m_pluginFunctionCaller(plugin->instance(), event.get());
                                        })
                                        .unwrap()
                                        .then([plugin, event, postInvocationHandler = m_pluginPostInvocationHandler]() {
                                            if (postInvocationHandler) {
                                                return postInvocationHandler(*plugin, plugin->instance(), event.get());
                                            }
                                            return QtFuture::makeReadyVoidFuture();
                                        });
                futures.push_back(future);
                extensions.push_back(plugin);
            }
        }

        if (!m_scriptFunctionName.isEmpty()) {
            for (auto *extension : m_extensionManager.loadedExtensions()) {
                auto *script = dynamic_cast<LoadedScriptExtension *>(extension);
                if (!script) {
                    continue;
                }

                const auto function = script->instance().property(m_scriptFunctionName);
                if (!function.isCallable()) {
                    continue;
                }

                QJSValueList args;
                std::shared_ptr<QObject> event;
                if (m_scriptEventFactory) {
                    event = m_scriptEventFactory(*script);
                    QJSEngine::setObjectOwnership(event.get(), QJSEngine::CppOwnership);
                    args.push_back(m_engine.qtEngine().newQObject(event.get()));
                }

                const auto future = Promises::valueToFuture(function.callWithInstance(script->instance(), args), m_engine)
                                        .then([script, event, postInvocationHandler = m_scriptPostInvocationHandler] {
                                            if (postInvocationHandler) {
                                                return postInvocationHandler(*script, event.get());
                                            }
                                            return QtFuture::makeReadyVoidFuture();
                                        })
                                        .unwrap();
                futures.push_back(future);
                extensions.push_back(script);
            }
        }

        if (futures.empty()) {
            return QtFuture::makeReadyVoidFuture();
        }

        return QtFuture::whenAll(futures.begin(), futures.end()).then([name = m_name, catchErrors, extensions](QList<QFuture<void>> futures) {
            if (!catchErrors) {
                return;
            }

            std::vector<ExtensionLifecyclePhaseExceptionEntry> exceptions;
            for (qsizetype i = 0; i < futures.size(); i++) {
                auto &future = futures[i];
                try {
                    future.waitForFinished();
                } catch (const std::exception &e) {
                    exceptions.emplace_back(extensions[i]->metadata().id(), std::current_exception());
                }
            }

            if (!exceptions.empty()) {
                throw ExtensionLifecyclePhaseException(name, exceptions);
            }
        });
    }

private:
    QString m_name;
    ExtensionManager &m_extensionManager;
    Engine &m_engine;

    std::function<bool(QObject &instance)> m_pluginInstanceIsTPlugin;
    std::function<std::shared_ptr<void>(LoadedPluginExtension &plugin, QObject &instance)> m_pluginEventFactory;
    std::function<QFuture<void>(QObject &instance, void *event)> m_pluginFunctionCaller;
    std::function<QFuture<void>(LoadedPluginExtension &plugin, QObject &instance, void *event)> m_pluginPostInvocationHandler;

    QString m_scriptFunctionName;
    std::function<std::shared_ptr<QObject>(LoadedScriptExtension &script)> m_scriptEventFactory;
    std::function<QFuture<void>(LoadedScriptExtension &script, void *event)> m_scriptPostInvocationHandler;
};

}