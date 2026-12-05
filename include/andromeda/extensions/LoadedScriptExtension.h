#pragma once

#include <QJSValue>
#include <andromeda/andromeda_export.h>
#include <andromeda/extensions/LoadedExtension.h>

namespace Andromeda
{

class ANDROMEDA_EXPORT LoadedScriptExtension : public LoadedExtension
{
public:
    LoadedScriptExtension(ExtensionMetadata metadata, QJSValue instance);

    const QJSValue &instance() { return m_instance; }

private:
    QJSValue m_instance;
};

}