#pragma once

#include <QJSValue>
#include <QMetaType>
#include <QObject>
#include <andromeda/andromeda_export.h>

namespace Andromeda
{

class Engine;

class ANDROMEDA_EXPORT MetaObject : public QObject
{
    Q_OBJECT

public:
    QMetaObject qMetaObject() const { return m_qMetaObject; }
    QJSValue jsValue();

protected:
    MetaObject(const QMetaObject &metaObject, Engine &engine);

    bool allConstructorsHaveEngineParam();
    void setCustomConstructor(QJSValue value) { m_customConstructor = value; }

    QJSValue jsQMetaObject() { return m_jsQMetaObject; }

    void patch();
    void patch(QJSValue object);

private:
    void wrapVariadicMethods();

    const QMetaObject &m_qMetaObject;
    QJSValue m_jsQMetaObject;

    QJSValue m_customConstructor;
    std::map<QString, QJSValue> m_customMethods;

    Engine &m_engine;
};

}