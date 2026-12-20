#pragma once

#include <QJSEngine>
#include <andromeda/andromeda_export.h>
#include <andromeda/meta-types/MetaQGadget.h>

namespace Andromeda
{

template<class T>
concept IsQGadget = requires {
    { T::staticMetaObject } -> std::convertible_to<const QMetaObject &>;
} && !std::is_base_of_v<QObject, T>;

template<typename T>
    requires(IsQGadget<T>)
class ANDROMEDA_EXPORT MetaQGadgetT
{
public:
    MetaQGadgetT(MetaQGadget *metaQGadget)
        : m_metaQGadget(metaQGadget)
    {
    }

    MetaQGadget *operator->() { return m_metaQGadget; }

private:
    MetaQGadget *m_metaQGadget;
};

}