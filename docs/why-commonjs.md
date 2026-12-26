# Why CommonJS?
From [Qt's documentation](https://doc.qt.io/qt-6/qjsengine.html#registerModule):

> Warning: When a module is registered, the engine evaluates and snapshots the properties of value to determine what will be exported. For a wrapped QObject, this means its properties are only read once, and subsequent modifications to those properties will not be reflected when accessed from JavaScript. [...]

Oh, you wanted a nice ``activeWindow`` top-level property in a module that changes whenever the active window does? Too bad. Unless...

While it is not possible to intercept ES module imports and just return the actual module object instead of Qt's dumb wrapper, there are also CommonJS modules,
which import using the ``require`` function, and that *can* be intercepted.

Andromeda imports a CommonJS module by wrapping it in a function,
```js
exports => { /* the module /* }
```

which is then called with an empty object (``exports``) that is saved. The ``require`` implementation will return that object, if it exists, and only call ``QJSEngine::importModule`` if it does not.