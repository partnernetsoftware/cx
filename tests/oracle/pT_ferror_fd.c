#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/* ferror and feof on files: a failed read or write sets the error indicator, end of file
   does not, clearerr resets both, and the indicator is per stream. (cx also sets it on a
   short write, which glibc does not; that case is not compared here.) */
static void show(const char *what, FILE *f) {
    printf("%s err=%d eof=%d\n", what, ferror(f) != 0, feof(f) != 0);
}

int main(void) {
    char path[512];
    FILE *w, *r, *d, *e;
    const char *dir = getenv("TMPDIR");
    if (!dir) dir = getenv("TEMP");
    if (!dir) dir = "/tmp";
    snprintf(path, sizeof path, "%s/cx-pT-ferror-%d", dir, (int)getpid());
    w = fopen(path, "w");
    if (!w) return 2;
    show("fresh-w", w);
    /* reading a write-only stream fails */
    printf("getc-on-w=%d\n", fgetc(w) == EOF);
    show("after-getc-w", w);
    clearerr(w);
    show("cleared-w", w);
    if (fputs("ab", w) < 0 || fclose(w) != 0) return 3;

    r = fopen(path, "r");
    e = fopen(path, "r");
    if (!r || !e) return 4;
    /* writing a read-only stream fails; the other stream on the same file is untouched */
    /* buffered stdio may fail at fputc or only at the flush: compare the indicator after it */
    fputc('x', r);
    fflush(r);
    show("after-putc-r", r);
    show("other-r", e);
    clearerr(r);
    show("cleared-r", r);
    /* end of file is not an error */
    {
        int a = fgetc(e), b = fgetc(e), end = fgetc(e) == EOF;
        printf("read=%c%c end=%d\n", a, b, end);
    }
    show("at-eof", e);
    clearerr(e);
    show("cleared-eof", e);
    fclose(r);
    fclose(e);

    /* reading a directory fails (EISDIR) */
    d = fopen("/", "r");
    if (d) {
        printf("getc-on-dir=%d\n", fgetc(d) == EOF);
        show("after-getc-dir", d);
        clearerr(d);
        show("cleared-dir", d);
        fclose(d);
    }
    remove(path);
    return 0;
}
