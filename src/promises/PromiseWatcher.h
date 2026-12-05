#pragma once

#include <QJSValue>
#include <QObject>

namespace Andromeda
{

class Engine;

class PromiseWatcher : public QObject
{
    Q_OBJECT

public:
    PromiseWatcher(QJSValue promise, Engine &engine);

    Q_INVOKABLE void onFulfilled(const QJSValue &value);
    Q_INVOKABLE void onRejected(const QJSValue &value);

    void start();

Q_SIGNALS:
    void fulfilled(const QJSValue &value);
    void rejected(const QJSValue &value);

private:
    QJSValue m_promise;
    Engine &m_engine;
};

}