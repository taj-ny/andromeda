#include <andromeda/Engine.h>
#include <andromeda/Error.h>

namespace Andromeda
{

Error::Error(QJSValue value, Engine &engine)
    : m_value(value)
    , m_handled(std::make_shared<bool>(false))
    , m_emitted(std::make_shared<bool>(false))
    , m_engine(engine)
{
    const auto name = m_value.property("name").toString();
    const auto message = m_value.property("message").toString();
    const auto stackTrace = m_value.property("stack").toString().split('\n').join("\n    ");

    m_message = QString("%1: %2\n    %3").arg(name, message, stackTrace).toStdString();
}

Error::~Error()
{
    if (m_handled.use_count() == 1 && !*m_handled && !*m_emitted) {
        *m_emitted = true;
        Q_EMIT m_engine.unhandledError(*this);
    }
}

void Error::throwInEngine() const
{
    setHandled(true);
    m_engine.qtEngine().throwError(m_value);
}

const char *Error::what() const noexcept
{
    return m_message.c_str();
}

}