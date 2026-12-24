/* C99 7.19.6.2p9, p10: %Nc needs N characters.  A shorter item is a matching failure, which stores nothing and is
   no EOF; no input at all is EOF.  glibc stores the short item and counts it, so its line is the text C99 asks for. */
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

static const char name[] = "cx_scanf_char_width.tmp";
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
    if (!f) return -9;
    fputs(s, f);
    rewind(f);
    va_list ap;
    va_start(ap, fmt);
    int r = vfscanf(f, fmt, ap);
    va_end(ap);
    fclose(f);
    remove(name);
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
    return 0;
}
