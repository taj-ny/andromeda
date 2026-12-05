#include <andromeda/extensions/InstalledExtension.h>

namespace Andromeda
{

InstalledExtension::InstalledExtension(ExtensionMetadata metadata)
    : m_metadata(std::move(metadata))
{
}

}