#include <andromeda/extensions/LoadedScriptExtension.h>

namespace Andromeda
{

LoadedScriptExtension::LoadedScriptExtension(ExtensionMetadata metadata, QJSValue instance)
    : LoadedExtension(std::move(metadata))
    , m_instance(std::move(instance))
{
}

}