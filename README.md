# Andromeda
C++/JavaScript Extension API and other simple quality of life improvements for QJSEngine.

Features:
- extensions can register built-in JS modules
- asynchronous, multi-phase extension initialization with support for custom phases, making it possible for Andromeda's extension system to also provide
  extension support for the consumer project
- manual QFuture<T> <-> JS Promise conversion API

# Extension templates
- Plugin - WIP
- [Script](https://github.com/taj-ny/AndromedaScriptTemplate)

# Used by
- [InputActions](https://github.com/taj-ny/InputActions2)