# Andromeda
QJSEngine wrapper with a C++/JS extension API and other quality of life improvements. For personal use, not intended to be used by others.

Features:
- asynchronous, multi-phase extension initialization
- extensions can register built-in JS modules
- custom extension lifecycle phases (can be executed inbetween the built-in ones)
- the extension system can also provide extension support for the consumer project
- manual QFuture <-> JS Promise conversion API
- variadic C++ functions (``QJSValueList`` as the last argument)

# Dependencies
- Extra CMake Modules
- Qt 6 (enjoy the ~50 MiB of shared memory usage if you use this in a non-Qt desktop environment)
    - Concurrent
    - Core
    - Qml

# Extension templates
- Plugin - WIP
- [Script](https://github.com/taj-ny/andromeda-script-template)

# Used by
- [InputActions²](https://github.com/taj-ny/inputactions2)
