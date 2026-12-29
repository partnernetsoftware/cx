/* The MSVC invoke_callback frame must remain between the two Tape callers. */
extern void *LoadLibraryA(const char *);
extern void *GetProcAddress(void *, const char *);
extern void *SetUnhandledExceptionFilter(long (*)(void *));
extern void ExitProcess(unsigned);
typedef int (*Callback)(int);
typedef int (*Run)(Callback, int);
static volatile int entered;

static long filter(void *p) {
    unsigned code = **(unsigned **)p;
    ExitProcess(entered == 73 && code == 0xC00000FDu ? 42 : 43);
    return 1;
}

static int descend(int n) {
    volatile int keep = n;
    if (n < 0) return 0;
    return descend(n + 1) + keep;
}

static int callback(int token) {
    entered = token;
    return descend(1);
}

int main(void) {
    void *dll = LoadLibraryA("callback-host.dll");
    if (!dll) return 2;
    Run run = (Run)GetProcAddress(dll, "invoke_callback");
    if (!run) return 3;
    SetUnhandledExceptionFilter(filter);
    run(callback, 73);
    return 4;
}
