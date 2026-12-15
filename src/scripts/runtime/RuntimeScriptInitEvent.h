#pragma once

#include <QJSValue>
#include <QObject>

namespace Andromeda
{

class Engine;
class RuntimePluginInitEvent;

class RuntimeScriptInitEvent : public QObject
{
    Q_OBJECT

public:
    RuntimeScriptInitEvent(std::unique_ptr<RuntimePluginInitEvent> wrappee);
    ~RuntimeScriptInitEvent() override;

    Q_INVOKABLE void registerBuiltinModule(QString name, QJSValue module);

private:
    std::unique_ptr<RuntimePluginInitEvent> m_wrappee;
};

}