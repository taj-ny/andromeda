#include <andromeda/extensions/ExtensionDependency.h>

namespace Andromeda
{

ExtensionDependency::ExtensionDependency(QString id, bool optional)
    : m_id(id)
    , m_optional(optional)
{
}

}