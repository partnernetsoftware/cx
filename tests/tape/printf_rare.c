/* %a, %A, %n, %ls and %lc (C99 7.19.6.1) in a literal format, a format of run time and a va_list. Run by
 * tools/check-tape-stdio-rbuf.cx; the expected text and the sum over 12000 hexadecimal values are those of GCC with
 * glibc in the locale C.UTF-8. */
#include <errno.h>
#include <locale.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>

static char out[1400];
static int cases, bad;
static unsigned long long state = 88172645463325252ULL, sum;

static int va(const char *format, ...) {
    va_list ap;
    va_start(ap, format);
    int n = vsnprintf(out, sizeof out, format, ap);
    va_end(ap);
    return n;
}

static void want(int line, int n, const char *text) {
    cases++;
    if (n == (int)strlen(text) && !strcmp(out, text)) return;
    bad++;
    printf("PRINTF_RARE FAIL line=%d n=%d '%s' want '%s'\n", line, n, out, text);
}

static void want_int(int line, long long value, long long expected) {
    cases++;
    if (value == expected) return;
    bad++;
    printf("PRINTF_RARE FAIL line=%d %lld want %lld\n", line, value, expected);
}

#define LITERAL(text, ...) want(__LINE__, snprintf(out, sizeof out, __VA_ARGS__), text)
#define LIST(text, ...) want(__LINE__, va(__VA_ARGS__), text)

static double from_bits(unsigned long long u) { double d; memcpy(&d, &u, sizeof d); return d; }

static void hex(void) {
    double low = from_bits(1), below = from_bits(0xfffffffffffffULL), high = from_bits(0x7fefffffffffffffULL);
    double inf = from_bits(0x7ff0000000000000ULL), zero = 0.0;
    LITERAL("0x1.8p+0 0X1.8P+0 0x0p+0 -0x0p+0", "%a %A %a %a", 1.5, 1.5, zero, -zero);
    LITERAL("0x0.0000000000001p-1022 0x0.fffffffffffffp-1022 0x1.fffffffffffffp+1023", "%a %a %a", low, below, high);
    LITERAL("0x2p+0 0x1.p+0 0x1p+0 0x2p+0 0x2.00p+7 0x2p+1023", "%.0a %#.0a %.0a %.0a %.2a %.0a", 1.5, 1.0, 1.03125, 1.75, 255.9999, high);
    LITERAL("+0x1.8p+0  0x1.8p+0 0x1.800p+0 0x1.80000000000000000p+0", "%+a % a %.3a %.17a", 1.5, 1.5, 1.5, 1.5);
    LITERAL("[    0x1.8p+0] [0x1.8p+0    ] [0x00001.8p+0] [-0X0001.8P+0]", "[%12a] [%-12a] [%012a] [%012A]", 1.5, 1.5, 1.5, -1.5);
    LITERAL("[   inf] [-INF] [   inf]", "[%6a] [%A] [%06a]", inf, -inf, inf);
    LITERAL("0x1.99999ap-4 0x1p+0", "%a %la", 0.1f, 1.0);
    LIST("7 0x1p-1 x 0x1.8p+1", "%d %a %s %.1a", 7, 0.5, "x", 3.0);
    LIST("[  0x1.4p+1] [0x1.40p+1   ]", "[%*a] [%-*.*a]", 10, 2.5, 12, 2, 2.5);
    static const char *const flags[] = {"", "-", "0", "+", " ", "#", "-#", "0+", "0#", "+-"};
    for (int i = 0; i < 4000; i++) {
        char f[32];
        state = state * 6364136223846793005ULL + 1442695040888963407ULL;
        unsigned long long u = state;
        if (i & 1) u &= ~0ULL << (state >> 58) % 52; /* few digits, so ties */
        double d = from_bits(u);
        if (d != d) continue;
        if (i % 5) sprintf(f, "%%%s%d.%d%c", flags[i % 10], i % 40, i % 17, i & 2 ? 'a' : 'A');
        else sprintf(f, "%%%s%d%c", flags[i % 10], i % 40, i & 2 ? 'a' : 'A');
        for (int k = 0; k < 3; k++) {
            int n = k == 0 ? va(f, d) : k == 1 ? snprintf(out, sizeof out, f, d) :
                    snprintf(out, sizeof out, "%.*a|%*A", i % 17, d, i % 30, d);
            sum = sum * 31 + (unsigned)n;
            for (char *p = out; *p; p++) sum = sum * 31 + (unsigned char)*p;
        }
    }
    cases++;
    if (sum != 17735403576200872368ULL) { bad++; printf("PRINTF_RARE FAIL sum=%llu\n", sum); }
}

static void count(void) {
    struct { signed char before, c, after; } b = {1, 2, 3};
    struct { short before, s, after; } h = {1, 2, 3};
    int i[3] = {1, 2, 3};
    long l = -1;
    long long q = -1;
    size_t z = 9;
    LITERAL("abcd", "ab%ncd", &i[1]);
    want_int(__LINE__, i[0] * 100 + i[1] * 10 + i[2], 123);
    for (int k = 0; k < 2; k++) {
        b.c = 99; h.s = 99; l = q = -1; z = 9; i[1] = 99;
        if (k) LIST("7-xyz|", "%d%hhn-%hn%s%ln|%lln%zn%n", 7, &b.c, &h.s, "xyz", &l, &q, &z, &i[1]);
        else LITERAL("7-xyz|", "%d%hhn-%hn%s%ln|%lln%zn%n", 7, &b.c, &h.s, "xyz", &l, &q, &z, &i[1]);
        want_int(__LINE__, b.before * 100 + b.c * 10 + b.after, 113);
        want_int(__LINE__, h.before * 100 + h.s * 10 + h.after, 123);
        want_int(__LINE__, l, 5);
        want_int(__LINE__, q, 6);
        want_int(__LINE__, (long long)z, 6);
        want_int(__LINE__, i[0] * 100 + i[1] * 10 + i[2], 163);
    }
    want_int(__LINE__, snprintf(out, 3, "abcdef%n", &i[1]), 6); /* what does not fit counts */
    want_int(__LINE__, i[1], 6);
    want_int(__LINE__, strcmp(out, "ab"), 0);
}

static void wide(const char *path) {
    wchar_t text[80], open[3] = {L'x', L'y', L'z'}; /* no end: the precision keeps the call inside */
    wint_t k = L'k';
    static const wchar_t broken[] = {L'x', 0xdfff, 0}; /* half of a pair */
    for (int i = 0; i < 79; i++) text[i] = L'a' + i % 26;
    text[79] = 0;
    LITERAL("[abc][     hey][wx    ][][k][   k][k   ]", "[%ls][%8ls][%-6.2ls][%.0ls][%lc][%4lc][%-4lc]", L"abc", L"hey", L"wxyz", L"none", k, k, k);
    LITERAL("[left   ][pre      ][xyz]", "[%*ls][%-*.*ls][%.3ls]", -7, L"left", 9, 3, L"precision", open);
    LIST("[abc][q][     abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyzabcdefghijklm]5", "[%ls][%lc][%70.65ls]%d", L"abc", (wint_t)L'q', text, 5);
    const char *format = "%5ls|%lc|%s|%-5ls|";
    want(__LINE__, snprintf(out, sizeof out, format, L"ab", k, "narrow", L"cd"), "   ab|k|narrow|cd   |");
    want_int(__LINE__, snprintf(out, 4, "%ls", L"abcdefgh"), 8);
    want_int(__LINE__, strcmp(out, "abc"), 0);
    /* UTF-8 of two, three and four bytes; the width counts bytes and the precision keeps a character whole */
    LITERAL("[\xc3\xa9][  \xe4\xb8\xad][\xf0\x9f\x98\x80  ]", "[%lc][%5lc][%-6lc]", (wint_t)0xe9, (wint_t)0x4e2d, (wint_t)0x1f600);
    static const wchar_t mixed[] = {L'a', 0xe9, 0x4e2d, 0x1f600, L'z', 0};
    LITERAL("[  a\xc3\xa9\xe4\xb8\xad\xf0\x9f\x98\x80z][a\xc3\xa9     ]", "[%13ls][%-8.5ls]", mixed, mixed);
    LITERAL("[a][a\xc3\xa9][a\xc3\xa9\xe4\xb8\xad][]", "[%.2ls][%.3ls][%.9ls][%.0ls]", mixed, mixed, mixed, mixed);
    LIST("[  a\xc3\xa9\xe4\xb8\xad][\xf0\x9f\x98\x80]", "[%*.*ls][%lc]", 8, 7, mixed, (wint_t)0x1f600);
    want_int(__LINE__, snprintf(out, 5, "%ls", mixed), 11);
    want_int(__LINE__, strcmp(out, "a\xc3\xa9\xe4"), 0); /* the end of the buffer does not keep it whole */
    LITERAL("\x7f\xc2\x80\xdf\xbf\xe0\xa0\x80\xef\xbf\xbf\xf0\x90\x80\x80\xf4\x8f\xbf\xbf", "%lc%lc%lc%lc%lc%lc%lc", (wint_t)0x7f, (wint_t)0x80,
            (wint_t)0x7ff, (wint_t)0x800, (wint_t)0xffff, (wint_t)0x10000, (wint_t)0x10ffff);
    errno = 0;
    want_int(__LINE__, snprintf(out, sizeof out, "a%lcb", (wint_t)0xd800), -1);
    want_int(__LINE__, errno, EILSEQ);
    errno = 0;
    /* past Unicode: glibc 2.35 writes four bytes here */
    want_int(__LINE__, snprintf(out, sizeof out, "%lc", (wint_t)0x110000), -1);
    want_int(__LINE__, errno, EILSEQ);
    errno = 0;
    want_int(__LINE__, va("a%lsb", broken), -1);
    want_int(__LINE__, errno, EILSEQ);
    LITERAL("axb", "a%.1lsb", broken); /* the precision ends before the other one */
    /* a stream has what is in front of the character, as with glibc */
    FILE *f = fopen(path, "w+");
    want_int(__LINE__, f != 0, 1);
    if (!f) return;
    errno = 0;
    want_int(__LINE__, fprintf(f, "%d%2000s%ls!", 42, "x", broken), -1);
    want_int(__LINE__, errno, EILSEQ);
    want_int(__LINE__, fprintf(f, "[%s]", "y"), 3);
    want_int(__LINE__, (int)ftell(f), 2005);
    fclose(f);
    remove(path);
}

int main(int argc, char **argv) {
    if (argc < 2) return 2; /* the file it writes: the working directory may be read-only */
    setlocale(LC_ALL, "C.UTF-8"); /* for a C library that converts by the locale */
    hex();
    count();
    wide(argv[1]);
    want_int(__LINE__, printf("[%ls]", L"yz"), 4);
    printf("PRINTF_RARE %s cases=%d bad=%d\n", bad ? "FAIL" : "PASS", cases, bad);
    return bad != 0;
}
