#pragma once

#include <QJSValue>
#include <QObject>
#include <andromeda/plugins/runtime/RuntimePluginInitEvent.h>

namespace Andromeda
{

class Engine;

class RuntimeScriptInitEvent : public QObject
{
    Q_OBJECT

public:
    RuntimeScriptInitEvent(Engine &engine);

    RuntimePluginInitEvent &parent() { return m_parent; }

    Q_INVOKABLE void addBuiltinModule(QString name, QJSValue value);

private:
    RuntimePluginInitEvent m_parent;
};

}