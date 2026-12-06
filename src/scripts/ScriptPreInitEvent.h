#pragma once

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

    Q_PROPERTY(QString extensionPackagePath READ extensionPackagePath)
    Q_PROPERTY(QVariantMap loadedExtensions READ loadedExtensions)

public:
    ScriptPreInitEvent(std::unique_ptr<PluginPreInitEvent> parent, Engine &engine);
    ~ScriptPreInitEvent();

    QString extensionPackagePath() const;
    QVariantMap loadedExtensions() const { return m_loadedExtensions; }

private:
    std::unique_ptr<PluginPreInitEvent> m_parent;
    QVariantMap m_loadedExtensions;
};

}