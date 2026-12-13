/* Native x64 and ARM64: CX -> kernel32 -> CX -> kernel32. */
#include <windows.h>

typedef int (WINAPI *Convert)(unsigned int, unsigned int, const char *, int, unsigned short *, int);
typedef int (CALLBACK *LocaleProc)(unsigned short *, unsigned int, long long);
typedef int (APIENTRY *EnumLocales)(LocaleProc, unsigned int, long long, void *);
typedef long long (*Plain)(long long, int);

#define CONTEXT_VALUE 0x1234567887654321LL
static Convert convert;
static int seen;
static int failed;

static long long subtract(long long a, int b) { return a - b; }
static long long apply(Plain fn, long long value) { return fn(value, 7); }

typedef long long (CALLBACK *Native)(long long, int);
static long long CALLBACK native_subtract(long long a, int b) { return a - b; }
static long long invoke(int n, long long value, Native fn) { return fn(value, n); }

static int check_conversion(void) {
    const char *input = "\x41\xe2\x82\xac";
    unsigned short out[3] = {0, 0x5a5a, 0xa55a};
    if (convert(65001, 0, input, 4, out, 1) != 0 || out[1] != 0x5a5a || out[2] != 0xa55a) return 0;
    out[0] = 0;
    return convert(65001, 0, input, 4, out, 2) == 2 &&
           out[0] == 0x0041 && out[1] == 0x20ac && out[2] == 0xa55a;
}

static int CALLBACK on_locale(unsigned short *name, unsigned int flags, long long context) {
    if (!name || !name[0] || context != CONTEXT_VALUE || !check_conversion() ||
        apply(subtract, context) != CONTEXT_VALUE - 7) {
        failed = 1;
        return 0;
    }
    seen = 1;
    return 1;
}

int main(void) {
    extern void *LoadLibraryA(const char *);
    extern void *GetProcAddress(void *, const char *);
    void *kernel = LoadLibraryA("kernel32.dll");
    if (!kernel) return 1;
    FARPROC address = GetProcAddress(kernel, "MultiByteToWideChar");
    convert = (Convert)address;
    EnumLocales enumerate = (EnumLocales)GetProcAddress(kernel, "EnumSystemLocalesEx");
    if (!convert || !enumerate) return 2;
    if (!check_conversion()) return 3;
    LocaleProc callback = on_locale;
    /* LOCALE_SPECIFICDATA avoids the empty invariant locale name. */
    int ok = enumerate(callback, 0x20, CONTEXT_VALUE, (void *)0);
    if (failed) return 4;
    if (!ok || !seen) return 5;
    if (apply(subtract, 19) != 12) return 6;
    if (invoke(7, CONTEXT_VALUE, native_subtract) != CONTEXT_VALUE - 7) return 7;
#ifdef CX_BAD_NATIVE
    return invoke(7, 19, subtract);
#endif
#ifdef CX_BAD_PLAIN
    return apply(native_subtract, 19);
#endif
    puts("WIN_FNPTR PASS");
    return 0;
}
