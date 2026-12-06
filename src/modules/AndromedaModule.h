#pragma once

#include <andromeda/modules/QObjectBuiltinModule.h>

namespace Andromeda
{

class AndromedaModule : public QObjectBuiltinModule
{
    Q_OBJECT

public:
    AndromedaModule(Engine &engine);

    Q_INVOKABLE QJSValue require(QString module);

private:
    Engine &m_engine;
};

}