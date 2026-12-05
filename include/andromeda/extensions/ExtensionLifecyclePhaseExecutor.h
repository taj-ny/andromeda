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

template<typename TPlugin, auto TPluginFunction, typename TPluginEvent, typename TScriptEvent = QJSValue>
class ANDROMEDA_EXPORT ExtensionLifecyclePhaseExecutor
{
    using PluginEventFactory = std::function<std::unique_ptr<TPluginEvent>(LoadedPluginExtension &plugin, TPlugin &instance)>;
    using ScriptEventFactory = std::function<std::unique_ptr<TScriptEvent>(LoadedScriptExtension &script)>;

    using PluginFuturePostInvocationHandler = std::function<QFuture<void>(TPluginEvent &event, LoadedPluginExtension &plugin, TPlugin &instance)>;
    using PluginVoidPostInvocationHandler = std::function<void(TPluginEvent &event, LoadedPluginExtension &plugin, TPlugin &instance)>;

public:
    ExtensionLifecyclePhaseExecutor(QString name, ExtensionManager &extensionManager, Engine &engine)
        : m_name(std::move(name))
        , m_extensionManager(extensionManager)
        , m_engine(engine)
    {
    }

    void setupPlugin(PluginEventFactory eventFactory) { m_pluginEventFactory = std::move(eventFactory); }

    void setupPlugin(PluginEventFactory eventFactory, PluginFuturePostInvocationHandler postInvocationHandler)
    {
        m_pluginEventFactory = std::move(eventFactory);
        m_pluginPostInvocationHandler = std::move(postInvocationHandler);
    }

    void setupPlugin(PluginEventFactory eventFactory, PluginVoidPostInvocationHandler postInvocationHandler)
    {
        setupPlugin(
            std::move(eventFactory),
            (PluginFuturePostInvocationHandler)[postInvocationHandler = std::move(postInvocationHandler)](auto &event, auto &plugin, auto &instance) {
                postInvocationHandler(event, plugin, instance);
                return QtFuture::makeReadyVoidFuture();
            });
    }

    void setupScript(QString functionName) { m_scriptFunctionName = std::move(functionName); }

    void setupScript(QString functionName, ScriptEventFactory eventFactory,
                     std::function<QFuture<void>(TScriptEvent &event, LoadedScriptExtension &script)> postInvocationHandler)
    {
        setupScript(std::move(functionName));
        m_scriptEventFactory = std::move(eventFactory);
        m_scriptPostInvocationHandler = std::move(postInvocationHandler);
    }

    void setupScript(QString functionName, ScriptEventFactory eventFactory,
                     std::function<void(TScriptEvent &event, LoadedScriptExtension &script)> postInvocationHandler)
    {
        setupScript(
            std::move(functionName),
            std::move(eventFactory),
            (std::function<QFuture<void>(TScriptEvent & event, LoadedScriptExtension & script)>)
                [postInvocationHandler = std::move(postInvocationHandler)](auto &event, auto &script) -> QFuture<void> {
                    postInvocationHandler(event, script);
                    return QtFuture::makeReadyVoidFuture();
                });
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

                auto *instance = dynamic_cast<TPlugin *>(&plugin->instance());
                if (!instance) {
                    continue;
                }

                auto event = m_pluginEventFactory(*plugin, *instance);
                const auto future = QtFuture::makeReadyVoidFuture()
                                        .then([this, plugin, instance, event = event.get()]() {
                                            return (instance->*TPluginFunction)(*event);
                                        })
                                        .unwrap()
                                        .then([this, plugin, instance, event = std::move(event)]() {
                                            if (m_pluginPostInvocationHandler) {
                                                return m_pluginPostInvocationHandler(*event, *plugin, *instance);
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

                std::unique_ptr<TScriptEvent> event;
                QJSValueList args;
                if constexpr (std::is_same_v<TScriptEvent, QJSValue>) {
                    event = std::make_unique<QJSValue>(QJSValue::UndefinedValue);
                } else {
                    event = m_scriptEventFactory(*script);
                    QJSEngine::setObjectOwnership(event.get(), QJSEngine::CppOwnership);
                    args.push_back(m_engine.qtEngine().newQObject(event.get()));
                }

                const auto future = Promises::valueToFuture(function.callWithInstance(script->instance(), args), m_engine)
                                        .then([this, script, event = std::move(event)] {
                                            if (m_scriptPostInvocationHandler) {
                                                return m_scriptPostInvocationHandler(*event, *script);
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

        return QtFuture::whenAll(futures.begin(), futures.end()).then([this, catchErrors, extensions](QList<QFuture<void>> futures) {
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
                throw ExtensionLifecyclePhaseException(m_name, exceptions);
            }
        });
    }

private:
    QString m_name;
    ExtensionManager &m_extensionManager;
    Engine &m_engine;

    PluginEventFactory m_pluginEventFactory;
    PluginFuturePostInvocationHandler m_pluginPostInvocationHandler;

    QString m_scriptFunctionName;
    std::function<std::unique_ptr<TScriptEvent>(LoadedScriptExtension &extension)> m_scriptEventFactory;
    std::function<QFuture<void>(TScriptEvent &event, LoadedScriptExtension &script)> m_scriptPostInvocationHandler;
};

}