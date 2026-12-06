#include <andromeda/extensions/LoadedScriptExtension.h>

namespace Andromeda
{

LoadedScriptExtension::LoadedScriptExtension(ExtensionMetadata metadata, QJSValue instance)
    : LoadedExtension(metadata)
    , m_instance(instance)
{
}

}