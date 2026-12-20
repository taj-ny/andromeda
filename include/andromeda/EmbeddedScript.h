#pragma once

#include <QString>
#include <andromeda/andromeda_export.h>

#define ANDROMEDA_EMBEDDED_SCRIPT(script)                         \
    ([line = __LINE__]() {                                        \
        return Andromeda::EmbeddedScript(script, __FILE__, line); \
    })()

namespace Andromeda
{

/**
 * A script embedded in a C++ source file. Use the ANDROMEDA_EMBEDDED_SCRIPT macro to create an instance.
 */
class ANDROMEDA_EXPORT EmbeddedScript
{
public:
    EmbeddedScript(QString script, QString file, uint32_t line);

    QString script() const { return m_script; }
    QString file() const { return m_file; }
    uint32_t line() const { return m_line; }

private:
    QString m_script;
    QString m_file;
    uint32_t m_line;
};

}