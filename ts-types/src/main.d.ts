export interface Extension {
    readonly metadata: ExtensionMetadata;
    readonly instance: object;
}

export interface ExtensionMetadata {
    readonly id: string;
}

export interface Script {
    preInit?(event: ScriptPreInitEvent): Promise<void> | void;
    init?(event: ScriptInitEvent): Promise<void> | void;
    postInit?(event: ScriptPostInitEvent): Promise<void> | void;

    unload?(event: ScriptUnloadEvent): Promise<void> | void;
}

export interface RuntimeScript {
    runtimePreInit?(event: RuntimeScriptPreInitEvent): Promise<void> | void;
    runtimeInit?(event: RuntimeScriptInitEvent): Promise<void> | void;
}

export interface ScriptPreInitEvent {
    readonly extensions: Extension[];
}
export interface ScriptInitEvent {
}
export interface ScriptPostInitEvent {
}
export interface ScriptUnloadEvent {
}

export interface RuntimeScriptPreInitEvent {
    addModule(name: string, value: any): void;
}
export interface RuntimeScriptInitEvent {
    addBuiltinModule(name: string, value: any): void;
}