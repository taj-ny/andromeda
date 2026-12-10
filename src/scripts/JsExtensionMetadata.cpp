#include "JsExtensionMetadata.h"

namespace Andromeda
{

JsExtensionMetadata::JsExtensionMetadata()
    : m_parent("")
{
}

JsExtensionMetadata::JsExtensionMetadata(ExtensionMetadata parent)
    : m_parent(parent)
{
}

QString JsExtensionMetadata::id() const
{
    return m_parent.id();
}

QString JsExtensionMetadata::packagePath() const
{
    return m_parent.packagePath();
}

}