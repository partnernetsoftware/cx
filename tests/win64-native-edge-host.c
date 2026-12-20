/* Host half of win64edge.dll for tests/win64-native-edge.c, built only by the Windows reference compiler
 * (cl.exe), linked with tests/win64-native-edge.asm.  seh_run calls a CX callback inside __try and catches
 * the exception seh_raise throws, so the exception unwinds through the CX callback, its MS entry and any
 * CX frames between them. */
#include <windows.h>

typedef int (*SehCb)(int);

__declspec(dllexport) int seh_run(SehCb cb, int k) {
    __try {
        return cb(k);
    } __except (GetExceptionCode() == (DWORD)(0xE0C50000u | (unsigned)k) ? EXCEPTION_EXECUTE_HANDLER
                                                                         : EXCEPTION_CONTINUE_SEARCH) {
        return -k;
    }
}

__declspec(dllexport) void seh_raise(int k) { RaiseException(0xE0C50000u | (unsigned)k, 0, 0, 0); }
