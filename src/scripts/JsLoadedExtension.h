#pragma once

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

public:
    JsLoadedExtension(LoadedExtension &extension, Engine &engine);

    const QJSValue &instance() const { return m_instance; }

private:
    QJSValue m_instance;
};

}