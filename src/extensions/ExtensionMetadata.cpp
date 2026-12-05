#include <QJsonArray>
#include <andromeda/extensions/ExtensionMetadata.h>

namespace Andromeda
{

ExtensionMetadata::ExtensionMetadata(QString id)
    : m_id(std::move(id))
{
}

ExtensionMetadata::ExtensionMetadata(QJsonObject json)
{
    if (const auto id = json["id"]; !id.isUndefined()) {
        m_id = id.toString();
    }
    if (const auto file = json["file"]; !file.isUndefined()) {
        m_file = file.toString();
    }
    if (const auto dependencies = json["dependencies"]; !dependencies.isUndefined()) {
        if (!dependencies.isArray()) {
            // TODO
            return;
        }

        for (const auto &dependency : dependencies.toArray()) {
            m_dependencies.push_back(dependency.toString());
        }
    }
}

}