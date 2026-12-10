#pragma once

#include <QObject>
#include <andromeda/extensions/ExtensionMetadata.h>

namespace Andromeda
{

class JsExtensionMetadata
{
    Q_GADGET

    Q_PROPERTY(QString id READ id)
    Q_PROPERTY(QString packagePath READ packagePath)

public:
    /**
     * For QVariant only. Constructs an invalid object.
     */
    JsExtensionMetadata();
    JsExtensionMetadata(ExtensionMetadata parent);

    QString id() const;
    QString packagePath() const;

private:
    ExtensionMetadata m_parent;
};

}

Q_DECLARE_METATYPE(Andromeda::JsExtensionMetadata)