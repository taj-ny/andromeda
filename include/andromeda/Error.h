#pragma once

#include <QJSValue>
#include <andromeda/andromeda_export.h>

namespace Andromeda
{

class Engine;

class ANDROMEDA_EXPORT Error : public std::exception
{
public:
    Error(QJSValue value, Engine &engine);
    ~Error();

    QJSValue value() const { return m_value; }

    /**
     * Whether the error has been handled. When this property is false and the last copy of this error is destroyed, the Engine::uncaughtError signal is
     * emitted.
     *
     * This property is shared by all copies of this object.
     *
     * Default: false
     */
    bool handled() const { return *m_handled; }
    void setHandled(bool value) const { *m_handled = value; }

    /**
     * Sets handled to true and throws this error in the engine it originated from.
     */
    void throwInEngine() const;

    const char *what() const noexcept override;

private:
    QJSValue m_value;
    std::string m_message;

    std::shared_ptr<bool> m_handled;
    std::shared_ptr<bool> m_emitted;

    Engine &m_engine;
};

}