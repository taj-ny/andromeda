#pragma once

#include <QJSValue>
#include <QMetaType>
#include <QObject>
#include <andromeda/andromeda_export.h>
#include <andromeda/meta-types/MetaObject.h>
#include <set>

namespace Andromeda
{

class Engine;

class ANDROMEDA_EXPORT MetaQObject : public MetaObject
{
    Q_OBJECT

public:
    MetaQObject(const QMetaObject &metaObject, Engine &engine);

    QJSValue qObjectToJsValue(QObject *instance);
    QObject *jsValueToQObject(QJSValue value);

    void registerInstance(QObject *instance);
    Q_INVOKABLE void registerInstance(QObject *instance, QJSValue jsValue);

private:
    void onInstanceDestroyed(QObject *instance);

    std::map<QObject *, QJSValue> m_instances;

    Engine &m_engine;
};

}