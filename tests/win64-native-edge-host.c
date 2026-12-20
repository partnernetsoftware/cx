/* Host half of win64edge.dll for tests/win64-native-edge.c, built only by the Windows reference compiler
 * (cl.exe), linked with tests/win64-native-edge.asm.  seh_run calls a CX callback inside __try and catches
 * the exception seh_raise throws, so the exception unwinds through the CX callback, its MS entry and any
 * CX frames between them. */
#include <windows.h>
#include <stdio.h>
#include <string.h>

typedef int (*SehCb)(int);

__declspec(dllexport) int seh_run(SehCb cb, int k) {
    __try {
        return cb(k);
    } __except (GetExceptionCode() == (DWORD)(0xE0C50000u | (unsigned)k) ? EXCEPTION_EXECUTE_HANDLER
                                                                         : EXCEPTION_CONTINUE_SEARCH) {
        return -k;
    }
}

static void edge_walk(int k);

__declspec(dllexport) void seh_raise(int k) {
    edge_walk(k);
    RaiseException(0xE0C50000u | (unsigned)k, 0, 0, 0);
}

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

static LONG CALLBACK edge_first_chance(EXCEPTION_POINTERS *ep);

BOOL WINAPI DllMain(HINSTANCE h, DWORD reason, LPVOID r) {
    (void)h;
    (void)r;
    if (reason == DLL_PROCESS_ATTACH) {
        SetUnhandledExceptionFilter(edge_crash_report);
        AddVectoredExceptionHandler(1, edge_first_chance);
    }
    return TRUE;
}

/* Native diagnostics on stderr only; stdout and the exit status stay the test's.  edge_where names the
 * module holding an address and its offset there. */
static void edge_say(const char *s, int n) {
    DWORD w;
    if (n > 0) WriteFile(GetStdHandle(STD_ERROR_HANDLE), s, (DWORD)n, &w, 0);
}

static void edge_where(DWORD64 a, char *out, size_t cap) {
    HMODULE m = 0;
    char name[MAX_PATH] = "?";
    if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCSTR)a, &m) && m)
        GetModuleFileNameA(m, name, sizeof name);
    const char *b = strrchr(name, '\\');
    _snprintf_s(out, cap, _TRUNCATE, "%s+0x%llx", b ? b + 1 : name, m ? (unsigned long long)(a - (DWORD64)m) : a);
}

/* Before each raise, walk the stack with RtlLookupFunctionEntry and RtlVirtualUnwind exactly as the
 * dispatcher does and print every frame (module+offset, rsp, rbp, r9) until the walk leaves the stack or
 * hits a frame it cannot read, so a broken unwind names the frame it breaks at. */
static void edge_walk(int k) {
    CONTEXT c;
    char line[MAX_PATH + 160], at[MAX_PATH + 32];
    ULONG_PTR lo, hi;
    GetCurrentThreadStackLimits(&lo, &hi);
    RtlCaptureContext(&c);
    for (int i = 0; i < 24; i++) {
        edge_where(c.Rip, at, sizeof at);
        DWORD64 ib = 0;
        PRUNTIME_FUNCTION f = RtlLookupFunctionEntry(c.Rip, &ib, 0);
        edge_say(line, _snprintf_s(line, sizeof line, _TRUNCATE, "walk k=%d #%d %s rsp=%p rbp=%p r9=%p pdata=%d\n", k, i, at,
                                   (void *)c.Rsp, (void *)c.Rbp, (void *)c.R9, f != 0));
        __try {
            if (f) {
                void *hd;
                DWORD64 est;
                RtlVirtualUnwind(UNW_FLAG_NHANDLER, ib, c.Rip, f, &c, &hd, &est, 0);
            } else {
                c.Rip = *(DWORD64 *)c.Rsp;
                c.Rsp += 8;
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            edge_say(line, _snprintf_s(line, sizeof line, _TRUNCATE, "walk k=%d #%d fault 0x%08lx\n", k, i,
                                       (unsigned long)GetExceptionCode()));
            return;
        }
        if (!c.Rip || c.Rsp < lo || c.Rsp >= hi) {
            edge_say(line, _snprintf_s(line, sizeof line, _TRUNCATE, "walk k=%d end rip=%p rsp=%p stack=[%p,%p)\n", k,
                                       (void *)c.Rip, (void *)c.Rsp, (void *)lo, (void *)hi));
            return;
        }
    }
}

/* First-chance report: every exception (up to 8) before any frame-based handler runs, so an access
 * violation inside the dispatcher's own walk is still reported. */
static volatile LONG edge_seen;
static LONG CALLBACK edge_first_chance(EXCEPTION_POINTERS *ep) {
    if (InterlockedIncrement(&edge_seen) > 8) return EXCEPTION_CONTINUE_SEARCH;
    char line[MAX_PATH + 200], at[MAX_PATH + 32];
    CONTEXT *c = ep->ContextRecord;
    edge_where((DWORD64)ep->ExceptionRecord->ExceptionAddress, at, sizeof at);
    edge_say(line, _snprintf_s(line, sizeof line, _TRUNCATE,
                               "first-chance code=0x%08lx at=%s rsp=%p rbp=%p r9=%p rcx=%p rdx=%p info1=%p\n",
                               (unsigned long)ep->ExceptionRecord->ExceptionCode, at, (void *)c->Rsp, (void *)c->Rbp,
                               (void *)c->R9, (void *)c->Rcx, (void *)c->Rdx,
                               ep->ExceptionRecord->NumberParameters > 1 ? (void *)ep->ExceptionRecord->ExceptionInformation[1] : 0));
    return EXCEPTION_CONTINUE_SEARCH;
}
