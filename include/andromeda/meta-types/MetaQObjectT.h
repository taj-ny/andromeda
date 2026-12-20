#pragma once

#include <QJSEngine>
#include <andromeda/andromeda_export.h>
#include <andromeda/meta-types/MetaQObject.h>

namespace Andromeda
{

template<typename T>
    requires(std::is_base_of_v<QObject, T>)
class ANDROMEDA_EXPORT MetaQObjectT
{
public:
    MetaQObjectT(MetaQObject *metaObject)
        : m_metaObject(metaObject)
    {
    }

    template<typename... Args>
    T *createInstance(Args &&...args) const
    {
        auto *instance = new T(std::forward<Args &&>(args)...);
        m_metaObject->registerInstance(instance);
        return instance;
    }

    template<typename... Args>
    T *createCppOwnedInstance(Args &&...args) const
    {
        auto *instance = createInstance(std::forward<Args &&>(args)...);
        QJSEngine::setObjectOwnership(instance, QJSEngine::CppOwnership);
        return instance;
    }

    template<typename... Args>
    QJSValue createJsInstance(Args &&...args) const
    {
        auto *instance = new T(std::forward<Args &&>(args)...);
        m_metaObject->registerInstance(instance);
        return qObjectToJsValue(instance);
    }

    QJSValue qObjectToJsValue(T *instance) const { return m_metaObject->qObjectToJsValue(instance); }

    T *jsValueToQObject(QJSValue value) const { return m_metaObject->jsValueToQObject(value); }

    MetaQObject *operator->() { return m_metaObject; }

private:
    MetaQObject *m_metaObject;
};

}