#pragma once

#include <QJSValue>
#include <andromeda/andromeda_export.h>

namespace Andromeda
{

class ANDROMEDA_EXPORT JSException : public std::exception
{
public:
    JSException(QJSValue value);

    const QJSValue &value() const { return m_value; }

    const char *what() const noexcept override;

private:
    QJSValue m_value;
    std::string m_message;
};

}