#include "JsExtensionMetadata.h"

namespace Andromeda
{

JsExtensionMetadata::JsExtensionMetadata()
    : m_wrappee("")
{
}

JsExtensionMetadata::JsExtensionMetadata(ExtensionMetadata wrappee)
    : m_wrappee(wrappee)
{
}

QString JsExtensionMetadata::id() const
{
    return m_wrappee.id();
}

QString JsExtensionMetadata::packagePath() const
{
    return m_wrappee.packagePath();
}

}