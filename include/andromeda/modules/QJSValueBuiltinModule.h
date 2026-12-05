#pragma once

#include <QJSValue>
#include <QObject>
#include <andromeda/andromeda_export.h>
#include <andromeda/modules/BuiltinModule.h>

namespace Andromeda
{

class ANDROMEDA_EXPORT QJSValueBuiltinModule : public BuiltinModule
{
public:
    QJSValueBuiltinModule(QString name);
    /**
     * @param value See setValue().
     */
    QJSValueBuiltinModule(QString name, QJSValue value);

    /**
     * Sets the module that will be registered. If not called, an empty object will be registered.
     */
    void setValue(QJSValue value) { m_value = std::move(value); }

private:
    void registerAndInitialize(Engine &engine) override final;

    std::optional<QJSValue> m_value;
};

}