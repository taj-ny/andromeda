#include <andromeda/extensions/LoadedScriptExtension.h>

namespace Andromeda
{

LoadedScriptExtension::LoadedScriptExtension(ExtensionMetadata metadata, QJSValue module)
    : LoadedExtension(metadata)
    , m_module(module)
{
}

}