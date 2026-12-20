#include <andromeda/Engine.h>
#include <andromeda/meta-types/MetaQEnum.h>

namespace Andromeda
{

MetaQEnum::MetaQEnum(QMetaEnum qMetaEnum, Engine &engine)
    : m_engine(engine)
    , m_jsValue(engine.qtEngine().newObject())
{
    for (int i = 0; i < qMetaEnum.keyCount(); i++) {
        const auto key = qMetaEnum.key(i);
        const auto value = qMetaEnum.value(i);

        m_jsValue.setProperty(key, value);
        m_jsValue.setProperty(value, key);
    }
}

}