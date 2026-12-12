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
    JsExtensionMetadata(ExtensionMetadata wrappee);

    QString id() const;
    QString packagePath() const;

private:
    ExtensionMetadata m_wrappee;
};

}

Q_DECLARE_METATYPE(Andromeda::JsExtensionMetadata)