#include <andromeda/EmbeddedScript.h>

namespace Andromeda
{

EmbeddedScript::EmbeddedScript(QString script, QString file, uint32_t line)
    : m_script(script)
    , m_file(file)
    , m_line(line)
{
}

}