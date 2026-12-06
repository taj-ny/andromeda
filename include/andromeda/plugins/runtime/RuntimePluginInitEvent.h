#pragma once

#include <QString>
#include <andromeda/andromeda_export.h>

namespace Andromeda
{

class BuiltinModule;
class Engine;

class ANDROMEDA_EXPORT RuntimePluginInitEvent
{
public:
    RuntimePluginInitEvent(Engine &engine);
    ~RuntimePluginInitEvent();

    Engine &engine() const { return m_engine; }

    std::vector<std::unique_ptr<BuiltinModule>> &builtinModulesRef() { return m_builtinModules; }
    void setBuiltinModules(std::vector<std::unique_ptr<BuiltinModule>> value);

private:
    Q_DISABLE_COPY_MOVE(RuntimePluginInitEvent)

    std::vector<std::unique_ptr<BuiltinModule>> m_builtinModules;
    Engine &m_engine;
};

}