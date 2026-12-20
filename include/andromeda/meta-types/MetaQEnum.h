#pragma once

#include <QJSValue>
#include <QMetaType>
#include <QObject>
#include <andromeda/andromeda_export.h>

namespace Andromeda
{

class Engine;

class ANDROMEDA_EXPORT MetaQEnum : public QObject
{
    Q_OBJECT

public:
    MetaQEnum(QMetaEnum qMetaEnum, Engine &engine);

    QJSValue jsValue() { return m_jsValue; }

private:
    Engine &m_engine;
    QJSValue m_jsValue;
};

}