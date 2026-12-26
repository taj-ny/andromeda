#pragma once

#include <QJSValue>
#include <QMetaType>
#include <QObject>
#include <andromeda/andromeda_export.h>
#include <andromeda/meta-types/MetaEnum.h>

namespace Andromeda
{

class Engine;

class ANDROMEDA_EXPORT MetaQEnum : public MetaEnum
{
    Q_OBJECT

public:
    MetaQEnum(QMetaEnum qMetaEnum, Engine &engine);
};

}