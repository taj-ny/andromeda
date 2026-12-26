#include <andromeda/Engine.h>
#include <andromeda/meta-types/MetaQEnum.h>

namespace Andromeda
{

MetaQEnum::MetaQEnum(QMetaEnum qMetaEnum, Engine &engine)
    : MetaEnum(engine)
{
    for (int i = 0; i < qMetaEnum.keyCount(); i++) {
        addEntry(qMetaEnum.key(i), qMetaEnum.value(i));
    }
}

}