#pragma once

#include <QJSValue>
#include <QMetaType>
#include <QObject>
#include <andromeda/andromeda_export.h>
#include <andromeda/meta-types/MetaObject.h>

namespace Andromeda
{

class Engine;

class ANDROMEDA_EXPORT MetaQGadget : public MetaObject
{
    Q_OBJECT

public:
    MetaQGadget(const QMetaObject &metaObject, Engine &engine);

private:
    Engine &m_engine;
};

}