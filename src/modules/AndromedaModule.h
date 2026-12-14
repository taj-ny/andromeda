#pragma once

#include <andromeda/modules/QObjectBuiltinModule.h>

namespace Andromeda
{

class AndromedaModule : public QObjectBuiltinModule
{
    Q_OBJECT

public:
    AndromedaModule(Engine &engine);

    Q_INVOKABLE QJSValue js_currentFile(QString stackTrace);
    /**
     * @param currentFile Only provided when module is a relative path.
     */
    Q_INVOKABLE QJSValue js_require(QString module, QString currentFile = {});

    void initialize(QJSValue &self) override;

private:
    Engine &m_engine;
};

}