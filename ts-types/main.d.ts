/**
 * A script must default-export a class instance that optionally implements the Script, RuntimeScript and possibly other interfaces provided by the
 * Andromeda consumers.
 *
 * Extensions are initialized in multiple phases, the order in which extensions are processed in a phase is undefined and must not be relied upon. A lifecycle
 * phase can be subscribed to by adding a method matching its name to the exported class. Throwing an error inside a phase handler will cause the extension to
 * fail the phase. The next phase occurs when all extensions have successfully completed the current phase.
 *
 * Andromeda provides the following lifecycle phases, executed in order as specified:
 *     - Script.preInit
 *     - RuntimeScript.init
 *     - Script.init
 *     - Script.postInit
 *     - Script.unload (executed right before the engine is destroyed)
 *
 * Projects using Andromeda may also provide custom phases and execute them at any time, including inbetween the built-in ones.
 *
 * @code
 * import { Script } from "andromeda";
 *
 * class ExampleScript implements Script {
 *     postInit(event: ScriptPostInitEvent): void {
 *         console.log("Hello world!");
 *     }
 * }
 * export default new ExampleScript();
 */

export function require(module: string): any;

export interface Extension {
    /**
     * For C++ extensions, this is the QObject plugin instance. Methods annotated with Q_INVOKABLE as well as properties created with Q_PROPERTY can be
     * accessed from JavaScript.
     *
     * For JavaScript extensions, this is the default export of the main module.
     */
    readonly instance: object;
    readonly metadata: ExtensionMetadata;
}

export interface ExtensionMetadata {
    readonly id: string;
    /**
     * The absolute path to the extension package.
     */
    readonly packagePath: string;
}

/**
 * A script that extends the Andromeda runtime.
 */
export interface RuntimeScript {
    /**
     * Intended for built-in module registration.
     */
    runtimeInit?(event: RuntimeScriptInitEvent): Promise<void> | void;
}

export interface RuntimeScriptInitEvent {
    /**
     * Built-in modules to add once all extensions finish this phase. If a module with a given name already exists, the extension will fail the phase.
     *
     * IMPORTANT: QJSEngine caches top-level properties of built-in modules. Export functions instead or wrap the properties in objects.
     */
    builtinModules: { [id: string]: any | undefined };
}

/**
 * A generic script.
 */
export interface Script {
    /**
     * Intended for checking which extensions are loaded and communicating with them, as well as for initialization tasks that do not depend on any phases.
     */
    preInit?(event: ScriptPreInitEvent): Promise<void> | void;
    /**
     * Intended for initialization tasks that depend on the preInit phases.
     */
    init?(event: ScriptInitEvent): Promise<void> | void;
    /**
     * Intended for initialization tasks that depend on the preInit and postInit phases.
     */
    postInit?(event: ScriptPostInitEvent): Promise<void> | void;

    unload?(event: ScriptUnloadEvent): Promise<void> | void;
}

export interface ScriptPreInitEvent {
    /**
     * Metadata for this script.
     */
    readonly metadata: string;
    /**
     * Loaded extensions. Map keys are the IDs.
     */
    readonly loadedExtensions: { [id: string]: Extension | undefined };
}
export interface ScriptInitEvent {
}
export interface ScriptPostInitEvent {
}
export interface ScriptUnloadEvent {
}

/**
 * Notifies its subscribers when an event occurs.
 */
export interface Signal<TArgs extends any[] = []> {
    /**
     * Connects a function to the signal.
     * @param func Will be called when the signal is emitted. Anonymous functions cannot be disconnected.
     * @see {@link disconnect}
     */
    connect(handler: (...args: TArgs) => void): void;
    /**
     * Disconnects a function from the signal.
     * @param func Must be the same function that was passed to {@link connect}.
     * @see {@link connect}
     */
    disconnect(handler: (...args: TArgs) => void): void;
}