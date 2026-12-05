#include <andromeda/JSException.h>

namespace Andromeda
{

JSException::JSException(QJSValue value)
    : m_value(std::move(value))
{
    const auto name = m_value.property("name").toString();
    const auto message = m_value.property("message").toString();
    const auto stackTrace = m_value.property("stack").toString().split('\n').join("\n    ");

    m_message = QString("%1: %2\n    %3").arg(name, message, stackTrace).toStdString();
}

const char *JSException::what() const noexcept
{
    return m_message.c_str();
}

}