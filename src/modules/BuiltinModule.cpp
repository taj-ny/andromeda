#include <andromeda/modules/BuiltinModule.h>

namespace Andromeda
{

BuiltinModule::BuiltinModule(QString name)
    : m_name(std::move(name))
{
}

void BuiltinModule::initialize(QJSValue &self)
{
    m_value = self;
}

}