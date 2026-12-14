#include "AndromedaModule.h"
#include <QDir>
#include <QFileInfo>
#include <andromeda/EmbeddedScript.h>
#include <andromeda/Engine.h>

namespace Andromeda
{

AndromedaModule::AndromedaModule(Engine &engine)
    : QObjectBuiltinModule("andromeda")
    , m_engine(engine)
{
}

void AndromedaModule::initialize(QJSValue &self)
{
    BuiltinModule::initialize(self);

    const auto patchFunc = m_engine.evaluate(ANDROMEDA_EMBEDDED_SCRIPT(R"(
        self => {
            self.require = function(module) {
                if (module.startsWith(".")) {
                    return self.js_require(module, self.js_currentFile(new Error().stack));
                }

                return self.js_require(module);
            };
        }
    )"));
    m_engine.call(patchFunc, {self});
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
    if (module.startsWith(".")) {
        module = QFileInfo(currentFile).absoluteDir().path() + "/" + module;
    }

    const auto result = m_engine.importModule(module);
    if (result.isError()) {
        m_engine.qtEngine().throwError(result);
        return {};
    }
    return result;
}

}