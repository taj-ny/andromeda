#include <andromeda/extensions/ExtensionLifecyclePhaseException.h>
#include <andromeda/extensions/ExtensionMetadata.h>

namespace Andromeda
{

ExtensionLifecyclePhaseException::ExtensionLifecyclePhaseException(QString phase, std::vector<ExtensionLifecyclePhaseExceptionEntry> entries)
    : m_phase(phase)
    , m_entries(entries)
{
    auto message = QString("Extension lifecycle phase '%1' was failed by the following extension(s):").arg(m_phase);
    for (const auto &entry : m_entries) {
        message += QString("\n[%1] %2").arg(entry.extensionId(), entry.exception().what()).split('\n').join("\n    ");
    }
    m_message = message.toStdString();
}

const char *ExtensionLifecyclePhaseException::what() const noexcept
{
    return m_message.c_str();
}

ExtensionLifecyclePhaseExceptionEntry::ExtensionLifecyclePhaseExceptionEntry(QString extensionId, std::exception_ptr exception)
    : m_extensionId(extensionId)
    , m_exception(exception)
{
}

const std::exception &ExtensionLifecyclePhaseExceptionEntry::exception() const
{
    try {
        std::rethrow_exception(m_exception);
    } catch (const std::exception &e) {
        return e;
    }
}

}