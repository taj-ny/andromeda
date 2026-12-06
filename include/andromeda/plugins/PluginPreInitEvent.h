#pragma once

#include <QString>
#include <QtClassHelperMacros>
#include <andromeda/andromeda_export.h>
#include <map>

namespace Andromeda
{

class LoadedExtension;

class ANDROMEDA_EXPORT PluginPreInitEvent
{
public:
    PluginPreInitEvent(QString extensionPackagePath, std::vector<LoadedExtension *> loadedExtensions);

    QString extensionPackagePath() const { return m_extensionPackagePath; }
    /**
     * Key - extension ID
     */
    std::map<QString, LoadedExtension *> loadedExtensions() { return m_loadedExtensions; }

private:
    Q_DISABLE_COPY_MOVE(PluginPreInitEvent)

    QString m_extensionPackagePath;
    std::map<QString, LoadedExtension *> m_loadedExtensions;
};

}