#pragma once

#include <QJSValue>
#include <QMetaType>
#include <andromeda/andromeda_export.h>
#include <set>

namespace Andromeda
{

class Engine;

/**
 * If all Q_INVOKABLE constructors accept 'Engine *' as the last argument, the JavaScript constructor will be patched to provide the engine.
 *
 * If a Q_INVOKABLE method is named 'js_[name]' and its last argument is a QJSValueList named 'varargs', the method will become a variadic method named
 * '[name]' in JavaScript.
 */
class ANDROMEDA_EXPORT QMetaObjectBuilder
{
public:
    template<typename T>
    static QMetaObjectBuilder create()
    {
        return {&T::staticMetaObject};
    }

    QJSValue build(Engine &engine);
    /**
     * Builds the meta object and sets in on object[name].
     * @see setName
     */
    void buildAndSetOn(QJSValue object, Engine &engine);

    /**
     * Defaults to the class name without the namespace.
     */
    QMetaObjectBuilder &setName(QString name);

private:
    QMetaObjectBuilder(const QMetaObject *metaObject);

    const QMetaObject *m_metaObject;
    QString m_name;
    std::set<QString> m_constMethods;
};

}