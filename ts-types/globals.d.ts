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