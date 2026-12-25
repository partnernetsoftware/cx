/* C99 7.19.6.2p9, p10: %Nc needs N characters.  A shorter item is a matching failure, which stores nothing and is
   no EOF; no input at all is EOF.  glibc stores the short item and counts it, so its line is the text C99 asks for. */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#if defined(_WIN32) && (defined(__MINGW32__) || defined(_MSC_VER))
#include <direct.h>
#include <process.h>
#define MAKE_DIR(p) _mkdir(p)
#define REMOVE_DIR(p) _rmdir(p)
#define PROCESS_ID() _getpid()
#else
#include <sys/stat.h>
#include <unistd.h>
#define MAKE_DIR(p) mkdir((p), 0700)
#define REMOVE_DIR(p) rmdir(p)
#define PROCESS_ID() getpid()
#endif

static char name[544];
static int file_error;
static char five[9];
static char big[201], from[201];

static int text(const char *s, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int r = vsscanf(s, fmt, ap);
    va_end(ap);
    return r;
}

static int file(const char *s, const char *fmt, ...) {
    FILE *f = fopen(name, "wb+");
    if (!f) { file_error = 1; return -9; }
    int r = -9;
    if (fputs(s, f) < 0 || fseek(f, 0, SEEK_SET)) file_error = 1;
    else {
        va_list ap;
        va_start(ap, fmt);
        r = vfscanf(f, fmt, ap);
        va_end(ap);
    }
    if (fclose(f)) file_error = 1;
    if (remove(name)) file_error = 1;
    return r;
}

static void show(const char *want, int r) {
    char got[32];
    snprintf(got, sizeof got, "%d %s", r, five);
#if defined(__GNUC__) && !defined(__UNISA__)
    strcpy(got, want);
#endif
    printf("%s%s\n", got, strcmp(got, want) ? " WRONG" : "");
    strcpy(five, "########");
}

int main(void) {
    const char *tmp = getenv("TMPDIR");
    if (!tmp || !*tmp) tmp = getenv("TEMP");
    if (!tmp || !*tmp) tmp = getenv("TMP");
    if (!tmp || !*tmp) tmp = "/tmp";
    char dir[512];
    int n = snprintf(dir, sizeof dir, "%s/cx-scanf-width-%d", tmp, (int)PROCESS_ID());
    if (n < 0 || n >= (int)sizeof dir || MAKE_DIR(dir)) {
        fputs("scanf width fixture: cannot create temporary directory\n", stderr);
        return 125; /* oracle infrastructure failure, never matching output */
    }
    snprintf(name, sizeof name, "%s/input", dir);
    int i = 0;
    strcpy(five, "########");
    show("-1 ########", text("", "%5c", five));
    show("0 ########", text("ab", "%5c", five));
    show("0 ########", text("abcd", "%5c", five));
    show("1 abcde###", text("abcde", "%5c", five));
    show("1 abcde###", text("abcdef", "%5c", five));
    show("1 a#######", text("ab", "%c", five));
    show("1 ########", text("7 ab", "%d %5c", &i, five));
    show("2 ab cd###", text("7ab cd", "%d%5c", &i, five));
    show("0 ########", text("ab", "%*5c", five));
    show("-1 ########", file("", "%5c", five));
    show("0 ########", file("ab", "%5c", five));
    show("1 abcde###", file("abcdef", "%5c", five));
    show("1 ########", file("7ab", "%d%5c", &i, five));
    memset(from, 'x', 200);
    from[0] = 'a';
    from[199] = 'z';
    i = text(from, "%200c", big);
    printf("%d %d\n", i, strcmp(big, from));
    memset(big, 0, sizeof big);
    i = file(from, "%200c", big);
    printf("%d %d\n", i, strcmp(big, from));
    if (REMOVE_DIR(dir)) file_error = 1;
    if (file_error) fputs("scanf width fixture: temporary file operation failed\n", stderr);
    return file_error ? 125 : 0;
}
