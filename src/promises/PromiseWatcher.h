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

    Q_INVOKABLE void onFulfilled(QJSValue value);
    Q_INVOKABLE void onRejected(QJSValue value);

    void start();

Q_SIGNALS:
    void fulfilled(QJSValue value);
    void rejected(QJSValue value);

private:
    QJSValue m_promise;
    Engine &m_engine;
};

}