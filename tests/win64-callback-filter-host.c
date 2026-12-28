/* No first-chance logging on an exhausted stack. Keep an MSVC caller live. */
__declspec(dllexport) int invoke_callback(int (*callback)(int), int token) {
    volatile int result = callback(token);
    return result;
}
