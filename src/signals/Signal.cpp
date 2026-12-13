#include <andromeda/Engine.h>
#include <andromeda/signals/Signal.h>

namespace Andromeda
{

Signal::Signal(QObject *parent)
    : QObject(parent)
    , m_engineSource(parent)
{
}

Signal::Signal(QObject *parent, Engine &engine)
    : QObject(parent)
    , m_engineSource(&engine)
{
}

void Signal::connect(QJSValue handler)
{
    auto *engine = this->engine();
    if (!engine) {
        return;
    }

    if (!handler.isCallable()) {
        engine->qtEngine().throwError(QString("Argument 'handler' is not a function."));
        return;
    }

    m_handlers.push_back(handler);
}

void Signal::disconnect(QJSValue handler)
{
    auto *engine = this->engine();
    if (!engine) {
        return;
    }

    if (!handler.isCallable()) {
        engine->qtEngine().throwError(QString("Argument 'handler' is not a function."));
        return;
    }

    const auto count = std::erase_if(m_handlers, [&handler](const auto &value) {
        return value.strictlyEquals(handler);
    });
    if (!count) {
        engine->qtEngine().throwError(QString("The specified function is not connected to the signal."));
    }
}

void Signal::emit(QVariantList args)
{
    if (m_handlers.empty()) {
        return;
    }

    auto *engine = this->engine();
    if (!engine) {
        return;
    }

    QJSValueList jsArgs;
    for (const auto &arg : args) {
        jsArgs.push_back(engine->qtEngine().toScriptValue(arg));
    }
    emit(jsArgs);
}

void Signal::emit(QJSValueList args)
{
    if (m_handlers.empty()) {
        return;
    }

    auto *engine = this->engine();
    if (!engine) {
        return;
    }

    for (const auto &handler : m_handlers) {
        engine->catchCall(handler, args);
    }
}

template<class... Ts>
struct overloads : Ts...
{
    using Ts::operator()...;
};

Engine *Signal::engine()
{
    // clang-format off
    return std::visit(overloads {
        [](Engine *engine) {
            return engine;
        },
        [](const QObject *object) {
            return Engine::engineForObject(object);
        },
    }, m_engineSource);
    // clang-format on
}

}
