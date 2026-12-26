#include <andromeda/Engine.h>
#include <andromeda/meta-types/MetaEnum.h>

namespace Andromeda
{

MetaEnum::MetaEnum(Engine &engine)
    : m_engine(engine)
    , m_jsValue(engine.qtEngine().newObject())
{
}

MetaEnum &MetaEnum::addEntry(QString key, int32_t value)
{
    m_jsValue.setProperty(key, value);
    m_jsValue.setProperty(value, key);
    return *this;
}

MetaEnum &MetaEnum::addEntries(std::map<QString, int32_t> entries)
{
    for (const auto &[key, value] : entries) {
        addEntry(key, value);
    }
    return *this;
}

}