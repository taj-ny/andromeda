#pragma once

#include <QJSValue>
#include <QObject>
#include <andromeda/andromeda_export.h>

namespace Andromeda
{

class Engine;

class ANDROMEDA_EXPORT BuiltinModule
{
public:
    virtual ~BuiltinModule() = default;

    virtual void initialize(QJSValue &self);
    virtual void registerAndInitialize(Engine &engine) {}

    const QString &name() const { return m_name; }
    QJSValue value() { return m_value; }

protected:
    BuiltinModule(QString name);

private:
    Q_DISABLE_COPY_MOVE(BuiltinModule)

    QString m_name;
    QJSValue m_value;
};

}