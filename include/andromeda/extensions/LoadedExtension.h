#pragma once

#include <andromeda/andromeda_export.h>
#include <andromeda/extensions/ExtensionMetadata.h>

namespace Andromeda
{

/**
 * An extension that has been loaded into memory but may be yet to be initialized.
 */
class ANDROMEDA_EXPORT LoadedExtension
{
public:
    virtual ~LoadedExtension() = default;

    const ExtensionMetadata &metadata() const { return m_metadata; }

protected:
    LoadedExtension(ExtensionMetadata metadata);

private:
    ExtensionMetadata m_metadata;
};

}