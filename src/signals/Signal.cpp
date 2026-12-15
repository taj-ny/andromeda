#include <andromeda/Engine.h>
#include <andromeda/signals/Signal.h>

namespace Andromeda
{

Signal::Signal(QObject *parent, Engine &engine)
    : QObject(parent)
    , m_engine(engine)
{
}

void Signal::connect(QJSValue handler)
{
    if (!handler.isCallable()) {
        m_engine.qtEngine().throwError(QString("Argument 'handler' is not a function."));
        return;
    }

    m_handlers.push_back(handler);
}

void Signal::disconnect(QJSValue handler)
{
    if (!handler.isCallable()) {
        m_engine.qtEngine().throwError(QString("Argument 'handler' is not a function."));
        return;
    }

    const auto count = std::erase_if(m_handlers, [&handler](const auto &value) {
        return value.strictlyEquals(handler);
    });
    if (!count) {
        m_engine.qtEngine().throwError(QString("The specified function is not connected to the signal."));
    }
}

void Signal::emit(QVariantList args)
{
    if (m_handlers.empty()) {
        return;
    }

    QJSValueList jsArgs;
    for (const auto &arg : args) {
        jsArgs.push_back(m_engine.qtEngine().toScriptValue(arg));
    }
    emit(jsArgs);
}

void Signal::emit(QJSValueList args)
{
    if (m_handlers.empty()) {
        return;
    }

    for (const auto &handler : m_handlers) {
        m_engine.catchCall(handler, args);
    }
}

}
