#include <QMetaMethod>
#include <andromeda/EmbeddedScript.h>
#include <andromeda/Engine.h>
#include <andromeda/meta-types/MetaQGadget.h>

namespace Andromeda
{

MetaQGadget::MetaQGadget(const QMetaObject &metaObject, Engine &engine)
    : MetaObject(metaObject, engine)
    , m_engine(engine)
{
    if (allConstructorsHaveEngineParam()) {
        const auto createConstructorFunc = engine.evaluateOnce(ANDROMEDA_EMBEDDED_SCRIPT(R"(
            (metaObject, qMetaObject, engine) => {
                return function(...args) {
                    return new qMetaObject(...args, engine);
                };
            };
        )"));
        const auto constructor = engine.call(createConstructorFunc,
                                             {m_engine.qtEngine().newQObject(this), jsQMetaObject(), engine.qtEngine().newQObject(&engine)});
        setCustomConstructor(constructor);
    }

    patch();
}

}