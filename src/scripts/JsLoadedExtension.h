#pragma once

#include "JsExtensionMetadata.h"
#include <QJSValue>
#include <QObject>

namespace Andromeda
{

class Engine;
class LoadedExtension;

class JsLoadedExtension
{
    Q_GADGET

    Q_PROPERTY(QJSValue instance READ instance)
    Q_PROPERTY(JsExtensionMetadata metadata READ metadata)

public:
    /**
     * For QVariant only. Constructs an invalid object.
     */
    JsLoadedExtension() = default;
    JsLoadedExtension(LoadedExtension *wrappee, Engine &engine);

    QJSValue instance() const { return m_instance; }
    JsExtensionMetadata metadata() const;

private:
    LoadedExtension *m_wrappee{};
    QJSValue m_instance;
};

}

Q_DECLARE_METATYPE(Andromeda::JsLoadedExtension)