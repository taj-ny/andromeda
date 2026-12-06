#pragma once

#include <QJsonObject>
#include <QString>
#include <andromeda/andromeda_export.h>
#include <andromeda/extensions/ExtensionDependency.h>

namespace Andromeda
{

class ANDROMEDA_EXPORT ExtensionMetadata
{
public:
    ExtensionMetadata(QString id);
    ExtensionMetadata(QJsonObject json);

    static ExtensionMetadata fromJson();

    QString id() const { return m_id; }

    /**
     * Whether the extension is built-in and not installed as an extension package. This is called automatically by ExtensionManager::addBuiltinExtension.
     */
    bool builtin() const { return m_builtin; }
    void setBuiltin(bool value) { m_builtin = value; }

    QString packagePath() const { return m_packagePath; }
    void setPackagePath(QString value) { m_packagePath = value; }

    const QString &file() const { return m_file; }
    void setFile(QString value) { m_file = value; }

    std::vector<ExtensionDependency> dependencies() const { return m_dependencies; }
    std::vector<ExtensionDependency> &dependenciesRef() { return m_dependencies; }
    void setDependencies(std::vector<ExtensionDependency> value) { m_dependencies = value; }

private:
    QString m_id;
    bool m_builtin{};
    QString m_packagePath;
    QString m_file;
    std::vector<ExtensionDependency> m_dependencies;
};

}