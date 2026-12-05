#pragma once

#include <QJSValue>
#include <QObject>
#include <andromeda/andromeda_export.h>
#include <andromeda/modules/BuiltinModule.h>

namespace Andromeda
{

class ANDROMEDA_EXPORT QObjectBuiltinModule
    : public QObject
    , public BuiltinModule
{
    Q_OBJECT

protected:
    QObjectBuiltinModule(QString name);

private:
    void registerAndInitialize(Engine &engine) override final;
};

}