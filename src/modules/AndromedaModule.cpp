#include "AndromedaModule.h"
#include "andromeda/type-builders/QMetaObjectBuilder.h"
#include <QDir>
#include <QFileInfo>
#include <andromeda/EmbeddedScript.h>
#include <andromeda/Engine.h>
#include <andromeda/Error.h>

namespace Andromeda
{

AndromedaModule::AndromedaModule(Engine &engine)
    : m_engine(engine)
{
}

QJSValue AndromedaModule::create(Engine &engine)
{
    auto *self = new AndromedaModule(engine);
    auto jsSelf = QMetaObjectBuilder::create<AndromedaModule>().patchInstance(self, engine);

    const auto patchFunc = engine.evaluate(ANDROMEDA_EMBEDDED_SCRIPT(R"(
        self => {
            Object.defineProperty(self, "currentFile", {
                get() {
                    return self.js_currentFile(new Error().stack);
                }
            });

            require = function(module) {
                if (module.startsWith(".")) {
                    return self.js_require(module, self.js_currentFile(new Error().stack));
                }

                return self.js_require(module);
            };
        }
    )"));
    engine.call(patchFunc, {jsSelf});

    return jsSelf;
}

QJSValue AndromedaModule::js_currentFile(QString stackTrace)
{
    const auto lines = stackTrace.split('\n');
    if (lines.size() == 1) {
        m_engine.qtEngine().throwError(QString("Failed to get the location of the current file. This is a bug in Andromeda."));
        return {};
    }

    const auto line = lines[1]; // [0] is the JS wrapper
    auto path = line.split("file://")[1];
    if (path.contains("#module")) {
        path = path.split("#module")[0];
    } else {
        path = path.split(":")[0];
    }

    QFileInfo file(path);
    if (!file.exists()) {
        m_engine.qtEngine().throwError(QString("Failed to get the location of the current file. This is a bug in Andromeda. Invalid path: '%1'.").arg(path));
        return {};
    }

    return path;
}

QJSValue AndromedaModule::js_require(QString module, QString currentFile)
{
    if (!currentFile.isEmpty()) {
        // Relative
        module = QFileInfo(currentFile).absoluteDir().path() + "/" + module;
        module = QDir::cleanPath(module);
    }

    try {
        return m_engine.importModule(module);
    } catch (const Error &e) {
        e.throwInEngine();
        return {};
    }
}

}