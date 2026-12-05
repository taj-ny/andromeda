#include <andromeda/extensions/LoadedExtension.h>

namespace Andromeda
{

LoadedExtension::LoadedExtension(ExtensionMetadata metadata)
    : m_metadata(std::move(metadata))
{
}

}