#pragma once

#include <andromeda/andromeda_export.h>
#include <andromeda/extensions/ExtensionMetadata.h>

namespace Andromeda
{

class Extension;

class ANDROMEDA_EXPORT ExtensionLifecyclePhaseExceptionEntry
{
public:
    ExtensionLifecyclePhaseExceptionEntry(QString extensionId, std::exception_ptr exception);

    const QString &extensionId() const { return m_extensionId; }
    /**
     * For script extensions, this is always a JsException.
     */
    const std::exception &exception() const;

private:
    QString m_extensionId;
    std::exception_ptr m_exception;
};

class ANDROMEDA_EXPORT ExtensionLifecyclePhaseException : public std::exception
{
public:
    ExtensionLifecyclePhaseException(QString phase, std::vector<ExtensionLifecyclePhaseExceptionEntry> entries);

    const std::vector<ExtensionLifecyclePhaseExceptionEntry> &entries() const { return m_entries; }
    const QString &phase() const { return m_phase; }

    const char *what() const noexcept override;

private:
    QString m_phase;
    std::vector<ExtensionLifecyclePhaseExceptionEntry> m_entries;
    std::string m_message;
};

}