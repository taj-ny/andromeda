#pragma once

#include <QtClassHelperMacros>
#include <memory>
#include <variant>

namespace Andromeda
{

/**
 * Holds one of:
 *  - T,
 *  - T & - when CopyOnDeleteRefRoot is deleted, this is replaced with T.
 *
 * Intended for C++ objects that wrap other objects and expose them to JavaScript, which get deleted (e.g. right after a function call) but need to remain
 * usable in JavaScript afterwards.
 */
template<typename T>
class CopyOnDeleteRef
{
public:
    CopyOnDeleteRef(T value)
        : m_value(std::make_shared<std::variant<T, T *>>(value))
    {
    }

    CopyOnDeleteRef(std::shared_ptr<std::variant<T, T *>> value)
        : m_value(value)
    {
    }

    T &value()
    {
        if (std::holds_alternative<T>(*m_value)) {
            return std::get<T>(*m_value);
        } else {
            return *std::get<T *>(*m_value);
        }
    }

    const T &value() const
    {
        if (std::holds_alternative<T>(*m_value)) {
            return std::get<T>(*m_value);
        } else {
            return *std::get<T *>(*m_value);
        }
    }

    T *operator->() { return &value(); }

    const T *operator->() const { return &value(); }

private:
    CopyOnDeleteRef() = default;

    std::shared_ptr<std::variant<T, T *>> m_value;
};

/**
 * Used to create individual CopyOnDeleteRef instances.
 */
template<typename T>
class CopyOnDeleteRefRoot
{
public:
    CopyOnDeleteRefRoot(T &value)
        : m_value(std::make_shared<std::variant<T, T *>>(&value))
    {
    }

    ~CopyOnDeleteRefRoot() { *m_value = *std::get<T *>(*m_value); }

    operator CopyOnDeleteRef<T>() { return {m_value}; }

private:
    CopyOnDeleteRefRoot() = default;

    Q_DISABLE_COPY_MOVE(CopyOnDeleteRefRoot)

    std::shared_ptr<std::variant<T, T *>> m_value;
};

}