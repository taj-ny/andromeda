/**
 * Imports a built-in module or an external ES/CommonJS module.
 * @param module The name of a built-in module, an absolute or a relative path (must start with . or ..) to a .js file.
 * @throws {Error} The module does not exist.
 *
 * @example
 * require("andromeda");
 * require("./main.js");
 */
declare function require(module: string): any;

declare const console: Console;

interface Console {
    assert(condition?: boolean, ...data: any[]): void;
    count(label?: string): void;
    debug(...data: any[]): void;
    error(...data: any[]): void;
    exception(...data: any[]): void;
    info(...data: any[]): void;
    log(...data: any[]): void;
    time(label?: string): void;
    timeEnd(label?: string): void;
    trace(...data: any[]): void;
    warn(...data: any[]): void;
}