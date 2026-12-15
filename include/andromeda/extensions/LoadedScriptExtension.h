#pragma once

#include <QJSValue>
#include <andromeda/andromeda_export.h>
#include <andromeda/extensions/LoadedExtension.h>

namespace Andromeda
{

class ANDROMEDA_EXPORT LoadedScriptExtension : public LoadedExtension
{
public:
    LoadedScriptExtension(ExtensionMetadata metadata, QJSValue module);

    QJSValue module() { return m_module; }

private:
    QJSValue m_module;
};

}