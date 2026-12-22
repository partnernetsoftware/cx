/* fprintf and vfprintf to a stream of fopen write what they write to a string: with widths, padding on both sides
 * and precisions, one call after another, behind other writing functions, and after reading. Every expected text
 * is spelled out, the file is compared whole after fclose, and the results of the calls are checked too.
 * Usage: stdio_file_format SCRATCH_FILE */
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

enum { ROUNDS = 1200 };
static char want[ROUNDS * 32], got[ROUNDS * 32 + 64];
static int ran, bad;

static int vput(FILE *f, const char *format, ...) {
    va_list ap;
    int n;
    va_start(ap, format);
    n = vfprintf(f, format, ap);
    va_end(ap);
    return n;
}

static void check(const char *path, const char *name, int ok, const char *text) {
    FILE *f = fopen(path, "rb");
    int n = f ? (int)fread(got, 1, sizeof got - 1, f) : -1;
    if (f) fclose(f);
    ran++;
    if (ok && n == (int)strlen(text) && !memcmp(got, text, n)) return;
    bad++;
    printf("STDIO_FILE_FORMAT FAIL %s results=%d size=%d\n", name, ok, n);
}

/* one conversion alone in a new file, by fprintf and by vfprintf; then behind text, with text behind it */
#define ONE(text, ...) do { \
    FILE *f = fopen(path, "wb"); \
    int n = fprintf(f, __VA_ARGS__), c = fclose(f); \
    check(path, "fprintf " text, n == (int)strlen(text) && !c, text); \
    f = fopen(path, "wb"); \
    n = vput(f, __VA_ARGS__), c = fclose(f); \
    check(path, "vfprintf " text, n == (int)strlen(text) && !c, text); \
    f = fopen(path, "wb"); \
    fputs("abc", f); \
    n = fprintf(f, __VA_ARGS__); \
    int m = fprintf(f, "|%d %s\n", 5, "end"); \
    c = fclose(f); \
    check(path, "between " text, n == (int)strlen(text) && m == 7 && !c, "abc" text "|5 end\n"); \
} while (0)

#define S10 "          "
#define S50 S10 S10 S10 S10 S10

static void conversions(const char *path) {
    ONE("7", "%d", 7);
    ONE("   7", "%4d", 7);
    ONE("0007", "%04d", 7);
    ONE("-007", "%04d", -7);
    ONE("7     ", "%-6d", 7);
    ONE("    7", "%*d", 5, 7);
    ONE("7    ", "%*d", -5, 7);
    ONE("007", "%.3d", 7);
    ONE("   007", "%6.3d", 7);
    ONE("  +7", "%+4d", 7);
    ONE("        ab", "%10s", "ab");
    ONE("ab   ", "%-5s", "ab");
    ONE("   ", "%*s", 3, "");
    ONE("    ab", "%6.2s", "abcd");
    ONE(" z", "%2c", 'z');
    ONE("z ", "%-2c", 'z');
    ONE("00000abc", "%08lx", 0xabcUL);
    ONE("     abc", "%8x", 0xabc);
    ONE("                   7", "%20lld", 7LL);
    ONE("18446744073709551615", "%20llu", 18446744073709551615ULL);
    ONE("3.14", "%.2f", 3.14159);
    ONE("    3.14", "%8.2f", 3.14159);
    ONE("00003.14", "%08.2f", 3.14159);
    ONE("3.14    ", "%-8.2f", 3.14159);
    ONE("   7|ab  |007|z", "%4d|%-4s|%03d|%c", 7, "ab", 7, 'z');
    ONE(S50 S50 S50 S10 S10 S10 S10 "         7", "%200d", 7);
    ONE("7" S50 S50 "|", "%-101d|", 7);
}

/* many calls on one stream, past its buffer; locals of the caller stay as they are */
static void repeated(const char *path) {
    long a = 11, b = 22, c = 33, d = 44, e = 55, g = 66;
    int ok = 1, at = 0;
    FILE *f = fopen(path, "wb");
    for (int i = 0; i < ROUNDS; i++) {
        char number[8];
        if (fprintf(f, "%6d|%-6d|%06d\n", i, i, i) != 21) ok = 0;
        for (int k = 0, v = i; k < 6; k++, v /= 10) number[5 - k] = (char)('0' + v % 10);
        number[6] = 0;
        int zero = 0;
        while (zero < 5 && number[zero] == '0') zero++;
        memset(want + at, ' ', 21);
        memcpy(want + at + zero, number + zero, 6 - zero);
        want[at + 6] = '|';
        memcpy(want + at + 7, number + zero, 6 - zero);
        want[at + 13] = '|';
        memcpy(want + at + 14, number, 6);
        want[at + 20] = '\n';
        at += 21;
    }
    want[at] = 0;
    if (fclose(f) || a != 11 || b != 22 || c != 33 || d != 44 || e != 55 || g != 66) ok = 0;
    check(path, "repeated", ok, want);
}

static void with_other_writes(const char *path) {
    FILE *f = fopen(path, "wb");
    int ok = fwrite("12", 1, 2, f) == 2 && fputc('3', f) == '3' && fprintf(f, "%4d", 4) == 4 && fputs("5", f) >= 0 &&
             fprintf(f, "%-3d", 6) == 3 && fwrite("7", 1, 1, f) == 1 && !fflush(f) && fprintf(f, "%03d", 8) == 3;
    ok = !fclose(f) && ok;
    check(path, "other writes", ok, "123   456  7008");
    f = fopen(path, "ab");
    ok = fprintf(f, "%5s", "end") == 5;
    ok = !fclose(f) && ok;
    check(path, "append", ok, "123   456  7008  end");
}

/* a read stream that has read ahead: the write starts where the program is, as it does for fwrite */
static void after_reading(const char *path, const char *mode) {
    char line[16];
    FILE *f = fopen(path, "wb");
    int ok = fputs("one\ntwo\nthree\nfour\n", f) >= 0;
    ok = !fclose(f) && ok;
    f = fopen(path, mode);
    ok = ok && fgets(line, sizeof line, f) && !strcmp(line, "one\n") && !fseek(f, 0, SEEK_CUR) && fprintf(f, "%3d", 7) == 3 &&
         !fseek(f, 0, SEEK_CUR) && fgets(line, sizeof line, f) && !strcmp(line, "\n") && fgets(line, sizeof line, f) &&
         !strcmp(line, "three\n") && !fseek(f, 0, SEEK_CUR) && fprintf(f, "%-4d", 8) == 4 && fprintf(f, "%c", '!') == 1;
    ok = !fclose(f) && ok;
    check(path, "after reading", ok, "one\n  7\nthree\n8   !");
}

static void two_streams(const char *path) {
    char other[512];
    snprintf(other, sizeof other, "%s.2", path);
    FILE *f = fopen(path, "wb"), *g = fopen(other, "wb");
    int ok = fprintf(f, "%4d", 1) == 4 && fprintf(g, "%-4d|", 2) == 5 && fprintf(f, "%4s", "x") == 4 && fprintf(g, "%04d", 3) == 4;
    ok = !fclose(f) && ok;
    ok = !fclose(g) && ok;
    check(path, "first of two", ok, "   1   x");
    check(other, "second of two", ok, "2   |0003");
    remove(other);
}

int main(int argc, char **argv) {
    if (argc < 2) return 2;
    conversions(argv[1]);
    repeated(argv[1]);
    with_other_writes(argv[1]);
    after_reading(argv[1], "r+b");
    two_streams(argv[1]);
    remove(argv[1]);
    printf("STDIO_FILE_FORMAT %s cases=%d bad=%d\n", bad ? "FAIL" : "PASS", ran, bad);
    return bad != 0;
}
