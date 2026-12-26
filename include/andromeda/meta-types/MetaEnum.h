#pragma once

#include <QJSValue>
#include <QMetaType>
#include <QObject>
#include <andromeda/andromeda_export.h>

namespace Andromeda
{

class Engine;

class ANDROMEDA_EXPORT MetaEnum : public QObject
{
    Q_OBJECT

public:
    MetaEnum(Engine &engine);

    QJSValue jsValue() { return m_jsValue; }

    MetaEnum &addEntry(QString key, int32_t value);
    MetaEnum &addEntries(std::map<QString, int32_t> entries);

private:
    Engine &m_engine;
    QJSValue m_jsValue;
};

}