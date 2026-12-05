#pragma once

#include <QJSValue>
#include <QObject>

namespace Andromeda
{

class BuiltinModule;
class Engine;

class RuntimeScriptInitEvent : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QJSValue builtinModules READ jsBuiltinModules)

public:
    RuntimeScriptInitEvent(Engine &engine);

    QJSValue &jsBuiltinModules() { return m_builtinModules; }
    std::vector<std::unique_ptr<BuiltinModule>> builtinModules();

private:
    QJSValue m_builtinModules;
};

}