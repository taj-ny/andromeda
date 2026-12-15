declare module "andromeda" {
    /**
     * The absolute path to the current .js file.
     */
    const currentFile: string;

    /**
     * Notifies its subscribers when an event occurs.
     */
    interface Signal<TArgs extends any[] = []> {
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
}