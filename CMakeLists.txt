cmake_minimum_required(VERSION 3.23)

project(andromeda VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Choose Release or Debug" FORCE)
endif()
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O2 -DQT_NO_DEBUG_OUTPUT")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Bsymbolic-functions -Wall -Wextra -Wpedantic -Wno-unused-parameter -Wno-missing-field-initializers -Wno-switch -Wl,--no-undefined")

find_package(ECM REQUIRED NO_MODULE)
set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} ${ECM_MODULE_PATH} ${ECM_KDE_MODULE_DIR})

include(KDEInstallDirs)
include(KDECMakeSettings)

find_package(Qt6 CONFIG REQUIRED COMPONENTS
    Concurrent
    Core
    Qml
)

# The following is AI-generated with minor changes

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
include(GenerateExportHeader)

option(BUILD_SHARED_LIBS "Build as a shared library" ON)

set(CMAKE_CXX_VISIBILITY_PRESET hidden)
set(CMAKE_VISIBILITY_INLINES_HIDDEN ON)
set(CMAKE_INSTALL_RPATH "$ORIGIN/../${CMAKE_INSTALL_LIBDIR}")

add_library(Andromeda)
add_library(Andromeda::Andromeda ALIAS Andromeda)
target_sources(Andromeda
    PRIVATE
        src/extensions/ExtensionDependency.cpp
        src/extensions/ExtensionLifecyclePhaseException.cpp
        src/extensions/ExtensionManager.cpp
        src/extensions/ExtensionMetadata.cpp
        src/extensions/InstalledExtension.cpp
        src/extensions/LoadedExtension.cpp
        src/extensions/LoadedPluginExtension.cpp
        src/extensions/LoadedScriptExtension.cpp
        src/meta-types/MetaEnum.cpp
        src/meta-types/MetaObject.cpp
        src/meta-types/MetaQEnum.cpp
        src/meta-types/MetaQGadget.cpp
        src/meta-types/MetaQObject.cpp
        src/modules/AndromedaModule.cpp
        src/plugins/runtime/RuntimePluginInitEvent.cpp
        src/plugins/PluginPreInitEvent.cpp
        src/promises/Promises.cpp
        src/promises/PromiseWatcher.cpp
        src/scripts/runtime/RuntimeScriptInitEvent.cpp
        src/scripts/JsExtensionMetadata.cpp
        src/scripts/JsLoadedExtension.cpp
        src/scripts/ScriptPreInitEvent.cpp
        src/signals/Signal.cpp
        src/EmbeddedScript.cpp
        src/Engine.cpp
        src/Error.cpp
    PUBLIC
        FILE_SET public_headers
        TYPE HEADERS
        BASE_DIRS include
        FILES
            include/andromeda/extensions/ExtensionDependency.h
            include/andromeda/extensions/ExtensionLifecyclePhaseException.h
            include/andromeda/extensions/ExtensionLifecyclePhaseExecutor.h
            include/andromeda/extensions/ExtensionManager.h
            include/andromeda/extensions/ExtensionMetadata.h
            include/andromeda/extensions/InstalledExtension.h
            include/andromeda/extensions/LoadedExtension.h
            include/andromeda/extensions/LoadedPluginExtension.h
            include/andromeda/extensions/LoadedScriptExtension.h
            include/andromeda/memory/CopyOnDeleteRef.h
            include/andromeda/meta-types/MetaEnum.h
            include/andromeda/meta-types/MetaObject.h
            include/andromeda/meta-types/MetaQEnum.h
            include/andromeda/meta-types/MetaQGadget.h
            include/andromeda/meta-types/MetaQGadgetT.h
            include/andromeda/meta-types/MetaQObject.h
            include/andromeda/meta-types/MetaQObjectT.h
            include/andromeda/plugins/runtime/RuntimePlugin.h
            include/andromeda/plugins/runtime/RuntimePluginInitEvent.h
            include/andromeda/plugins/Plugin.h
            include/andromeda/plugins/PluginFactory.h
            include/andromeda/plugins/PluginInitEvent.h
            include/andromeda/plugins/PluginPostInitEvent.h
            include/andromeda/plugins/PluginPreInitEvent.h
            include/andromeda/plugins/PluginUnloadEvent.h
            include/andromeda/promises/Promises.h
            include/andromeda/signals/Signal.h
            include/andromeda/EmbeddedScript.h
            include/andromeda/Engine.h
            include/andromeda/Error.h
)
target_include_directories(Andromeda
    PRIVATE
        src
)
target_compile_definitions(Andromeda
    PUBLIC
        QT_NO_EMIT
)

target_link_libraries(Andromeda
    PUBLIC
        Qt6::Core
        Qt6::Qml
    PRIVATE
        Qt6::Concurrent
)
generate_export_header(Andromeda
    BASE_NAME ANDROMEDA
    EXPORT_FILE_NAME ${CMAKE_CURRENT_BINARY_DIR}/include/andromeda/andromeda_export.h
)
target_sources(Andromeda
    PUBLIC
        FILE_SET generated_headers
        TYPE HEADERS
        BASE_DIRS ${CMAKE_CURRENT_BINARY_DIR}/include
        FILES ${CMAKE_CURRENT_BINARY_DIR}/include/andromeda/andromeda_export.h
)

set_target_properties(Andromeda PROPERTIES
    VERSION   ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR}
)

install(TARGETS Andromeda
    EXPORT AndromedaTargets
    LIBRARY  DESTINATION ${CMAKE_INSTALL_LIBDIR}
             COMPONENT Runtime NAMELINK_COMPONENT Development
    ARCHIVE  DESTINATION ${CMAKE_INSTALL_LIBDIR}   COMPONENT Development
    RUNTIME  DESTINATION ${CMAKE_INSTALL_BINDIR}   COMPONENT Runtime
    FILE_SET public_headers    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR} COMPONENT Development
    FILE_SET generated_headers DESTINATION ${CMAKE_INSTALL_INCLUDEDIR} COMPONENT Development
)

export(EXPORT AndromedaTargets
    FILE ${CMAKE_CURRENT_BINARY_DIR}/AndromedaTargets.cmake
    NAMESPACE Andromeda::
)

install(EXPORT AndromedaTargets
    FILE AndromedaTargets.cmake
    NAMESPACE Andromeda::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Andromeda
    COMPONENT Development
)

configure_package_config_file(
    cmake/AndromedaConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/AndromedaConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Andromeda
)
write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/AndromedaConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/AndromedaConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/AndromedaConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Andromeda
    COMPONENT Development
)