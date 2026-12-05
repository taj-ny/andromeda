# Andromeda
C++/JavaScript extension API and other simple quality of life improvements for QJSEngine.

Features:
- extensions can register built-in JS modules
- asynchronous, multi-phase extension initialization with support for custom phases, making it possible for Andromeda's extension system to also provide
  extension support for the consumer project
- manual QFuture<T> <-> JS Promise conversion API

# Dependencies
- Extra CMake Modules
- Qt 6 (enjoy the ~50 MiB of shared memory usage)
    - Concurrent
    - Core
    - Qml

# Extension templates
- Plugin - WIP
- [Script](https://codeberg.org/taj_ny/andromeda-script-template)

# Used by
- [InputActions²](https://codeberg.org/taj_ny/inputactions2)