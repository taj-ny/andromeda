#pragma once

#include <QJSValue>
#include <QString>
#include <andromeda/andromeda_export.h>

namespace Andromeda
{

class BuiltinModule;
class Engine;

class ANDROMEDA_EXPORT RuntimePluginInitEvent
{
public:
    RuntimePluginInitEvent(QString id, Engine &engine);
    ~RuntimePluginInitEvent();

    Engine &engine() const { return m_engine; }

    void registerBuiltinModule(QString name, QJSValue value);
    void registerBuiltinModule(QString name, QObject *value);

private:
    Q_DISABLE_COPY_MOVE(RuntimePluginInitEvent)

    QString m_id;
    Engine &m_engine;
};

}