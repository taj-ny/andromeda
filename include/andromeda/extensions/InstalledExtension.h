#pragma once

#include <andromeda/andromeda_export.h>
#include <andromeda/extensions/ExtensionMetadata.h>

namespace Andromeda
{

class ANDROMEDA_EXPORT InstalledExtension
{
public:
    InstalledExtension(ExtensionMetadata metadata);

    const ExtensionMetadata &metadata() const { return m_metadata; }

private:
    ExtensionMetadata m_metadata;
};

}