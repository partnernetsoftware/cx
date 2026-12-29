/* freopen, setvbuf and setbuf with C99 names only, so that every target runs it: a stream of the program, standard input and
 * standard error (standard output carries the result). */
#include <stdio.h>
#include <string.h>

static int cases, bad;

static void check(const char *what, int ok) {
    cases++;
    if (!ok) {
        bad++;
        printf("STDIO_MODES BAD %s\n", what);
    }
}

static void put(const char *name, const char *text) {
    FILE *f = fopen(name, "wb");
    if (f) {
        fputs(text, f);
        fclose(f);
    }
}

static int holds(const char *name, const char *text) {
    char b[64];
    FILE *f = fopen(name, "rb");
    size_t n = f ? fread(b, 1, sizeof b, f) : 0;
    if (f) fclose(f);
    return n == strlen(text) && !memcmp(b, text, n);
}

int main(int argc, char **argv) {
    char a[384], b[384];
    const char *base = (argc > 1 && argv[1][0]) ? argv[1] : "cx_stdio_modes";
    snprintf(a, sizeof a, "%s_a.tmp", base);
    snprintf(b, sizeof b, "%s_b.tmp", base);
    static char own[BUFSIZ];
    char line[8];
    int c;
    FILE *f;
    put(a, "abcdef");
    put(b, "123456");

    f = fopen(a, "rb");
    check("open", f != 0);
    if (!f) return 1;
    while (fgetc(f) != EOF) {}
    check("same pointer", freopen(b, "rb", f) == f);
    check("status cleared", !feof(f) && !ferror(f));
    c = fgetc(f);
    check("new file", c == '1');
    ungetc('x', f);
    check("read to append", freopen(a, "ab", f) == f && fputs("gh", f) >= 0);
    check("closed", fclose(f) == 0 && holds(a, "abcdefgh"));

    f = fopen(b, "rb");
    check("no buffer", setvbuf(f, 0, _IONBF, 0) == 0);
    c = fgetc(f);
    ungetc('z', f);
    check("one back", c == '1' && fgetc(f) == 'z' && ftell(f) == 1);
    check("line", fgets(line, 3, f) == line && !strcmp(line, "23") && ftell(f) == 3);
    clearerr(f);
    check("block", fread(line, 1, sizeof line, f) == 3 && !memcmp(line, "456", 3) && feof(f));
    fclose(f);
    f = fopen(b, "rb");
    check("own buffer", setvbuf(f, own, _IOFBF, sizeof own) == 0 && fgetc(f) == '1');
    fclose(f);
    f = fopen(b, "rb");
    setbuf(f, 0);
    check("setbuf", fgetc(f) == '1' && fgetc(f) == '2');
    fclose(f);
    f = fopen(b, "rb");
    check("bad mode", setvbuf(f, 0, 77, 0) != 0);
    check("line mode", setvbuf(f, 0, _IOLBF, 64) == 0 && fgetc(f) == '1');
    check("no file", freopen("cx_stdio_modes_none/x", "rb", f) == 0);

    check("standard input", freopen(b, "rb", stdin) == stdin && getchar() == '1' && getchar() == '2');
    check("again", freopen(a, "rb", stdin) == stdin && getchar() == 'a');
    fclose(stdin);
    check("standard error", freopen(b, "wb", stderr) == stderr && fprintf(stderr, "%d", 789) == 3 && fclose(stderr) == 0);
    check("its file", holds(b, "789"));
    remove(a);
    remove(b);
    printf("STDIO_MODES %s cases=%d bad=%d\n", bad ? "FAIL" : "PASS", cases, bad);
    return bad != 0;
}
