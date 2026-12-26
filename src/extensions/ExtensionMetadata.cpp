#include <QJsonArray>
#include <andromeda/extensions/ExtensionMetadata.h>

namespace Andromeda
{

ExtensionMetadata::ExtensionMetadata(QString id)
    : m_id(id)
{
}

ExtensionMetadata::ExtensionMetadata(QJsonObject json)
{
    // TODO error handling
    m_id = json["id"].toString();
    m_file = json["file"].toString();

    if (const auto dependencies = json["dependencies"]; !dependencies.isUndefined()) {
        for (const auto dependency : dependencies.toArray()) {
            const auto dependencyObject = dependency.toObject();
            m_dependencies.push_back(dependencyObject["id"].toString());
        }
    }
}

}