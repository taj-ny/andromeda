#pragma once

#include <QJSValue>
#include <QObject>

namespace Andromeda
{

class Engine;
class MetaQObject;

class AndromedaModule : public QObject
{
    Q_OBJECT

public:
    AndromedaModule(Engine &engine);

    static QJSValue create(Engine &engine);

    Q_INVOKABLE QJSValue js_currentFile(QString stackTrace);
    /**
     * @param currentFile Only provided when module is a relative path.
     */
    Q_INVOKABLE QJSValue js_require(QString module, QString currentFile = {});

private:
    Engine &m_engine;
};

}