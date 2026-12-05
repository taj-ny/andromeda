#pragma once

#include <QString>
#include <andromeda/andromeda_export.h>

namespace Andromeda
{

class ANDROMEDA_EXPORT ExtensionDependency
{
public:
    ExtensionDependency(QString id, bool optional = false);

    const QString &id() const { return m_id; }

    bool optional() const { return m_optional; }
    void setOptional(bool value) { m_optional = value; }

private:
    QString m_id;
    bool m_optional{};
};

}