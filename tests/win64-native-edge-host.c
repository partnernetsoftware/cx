/* Host half of win64edge.dll for tests/win64-native-edge.c, built only by the Windows reference compiler
 * (cl.exe), linked with tests/win64-native-edge.asm.  seh_run calls a CX callback inside __try and catches
 * the exception seh_raise throws, so the exception unwinds through the CX callback, its MS entry and any
 * CX frames between them. */
#include <windows.h>
#include <stdio.h>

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

/* trace_here records the caller chain of the CX frames that called it, as RtlCaptureStackBackTrace walks
 * it (the same .pdata walk a debugger or profiler uses); trace_frame reads it back. */
static void *trace_buf[32];
static int trace_n;

__declspec(dllexport) void trace_here(void) { trace_n = RtlCaptureStackBackTrace(0, 32, trace_buf, 0); }
__declspec(dllexport) int trace_run(SehCb cb, int k) {
    volatile int r = cb(k); /* a real frame, not a tail call */
    return r;
}

static HMODULE module_of(void *p) {
    HMODULE h = 0;
    GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCSTR)p, &h);
    return h;
}

/* the number of frames outside this DLL between trace_here and the return into trace_run, or -1 when the
 * walk stops before trace_run */
__declspec(dllexport) int trace_check(void) {
    HMODULE me = module_of((void *)trace_here);
    int i = 0;
    while (i < trace_n && module_of(trace_buf[i]) == me) i++;
    int start = i;
    while (i < trace_n && module_of(trace_buf[i]) != me) i++;
    if (i >= trace_n || i == start) return -1;
    char *p = (char *)trace_buf[i];
    return p > (char *)trace_run && p < (char *)trace_run + 256 ? i - start : -1;
}

/* Crash report for the native run: an exception nobody handles prints its code, address, the module that
 * holds the address (base and offset) and the faulting RIP, RSP and RSP & 15 on stderr, then lets the
 * process die with the same status.  Installed when the CX program loads this DLL; no product bytes. */
static LONG WINAPI edge_crash_report(EXCEPTION_POINTERS *ep) {
    char buf[MAX_PATH + 256];
    HMODULE m = 0;
    void *at = ep->ExceptionRecord->ExceptionAddress;
    GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCSTR)at, &m);
    char name[MAX_PATH] = "?";
    if (m) GetModuleFileNameA(m, name, sizeof name);
    int n = _snprintf_s(buf, sizeof buf, _TRUNCATE,
                        "crash code=0x%08lx addr=%p module=%s base=%p off=0x%llx rip=%p rsp=%p rsp_mod16=%llu\n",
                        (unsigned long)ep->ExceptionRecord->ExceptionCode, at, name, (void *)m,
                        m ? (unsigned long long)((char *)at - (char *)m) : 0ull, (void *)ep->ContextRecord->Rip,
                        (void *)ep->ContextRecord->Rsp, (unsigned long long)(ep->ContextRecord->Rsp & 15));
    DWORD w;
    if (n > 0) WriteFile(GetStdHandle(STD_ERROR_HANDLE), buf, (DWORD)n, &w, 0);
    return EXCEPTION_CONTINUE_SEARCH;
}

BOOL WINAPI DllMain(HINSTANCE h, DWORD reason, LPVOID r) {
    (void)h;
    (void)r;
    if (reason == DLL_PROCESS_ATTACH) SetUnhandledExceptionFilter(edge_crash_report);
    return TRUE;
}
