#pragma once

#include "JsExtensionMetadata.h"
#include <QJSValue>
#include <QObject>
#include <QVariantMap>
#include <andromeda/plugins/PluginPreInitEvent.h>

namespace Andromeda
{

class Engine;

class ScriptPreInitEvent : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QVariantMap loadedExtensions READ loadedExtensions)
    Q_PROPERTY(JsExtensionMetadata metadata READ metadata)

public:
    ScriptPreInitEvent(std::unique_ptr<PluginPreInitEvent> wrappee, Engine &engine);
    ~ScriptPreInitEvent();

    QVariantMap loadedExtensions() const { return m_loadedExtensions; }
    JsExtensionMetadata metadata() const;

private:
    std::unique_ptr<PluginPreInitEvent> m_wrappee;
    QVariantMap m_loadedExtensions;
};

}