// covers: C99-7.19
/* More than one ungetc in a row: a parser that looks ahead by two or three characters pushes them all back.
 * The characters come back in reverse order, before the rest of the file, and ftell counts them. */
#include <stdio.h>
#include <string.h>

static const char *name = "pC_ungetc_many.tmp";

static void rest(const char *what, FILE *f) {
    char b[40];
    long at = ftell(f);
    size_t n = fread(b, 1, 12, f);
    b[n] = 0;
    printf("%s: at %ld '%s' then %ld eof %d\n", what, at, b, ftell(f), feof(f) != 0);
}

int main(void) {
    char b[40];
    int n = 0;
    FILE *f = fopen(name, "w+b");
    if (!f) return 1;
    fputs("0123456789 77 abc\nsecond line\n", f);

    rewind(f);
    for (int i = 0; i < 5; i++) fgetc(f);
    printf("%d", ungetc('z', f));
    printf(" %d", ungetc('y', f));
    printf(" %d\n", ungetc('x', f));
    rest("three", f);

    rewind(f);
    fgets(b, sizeof b, f);                        /* the text up to the end of the line goes back whole */
    for (int i = (int)strlen(b); i-- > 0; ) n += ungetc(b[i], f) == b[i];
    printf("%d back\n", n);
    n = fscanf(f, "%s %d", b, &n) == 2 ? n : -1;
    printf("%s %d\n", b, n);
    rest("scan", f);

    fseek(f, 0, SEEK_END);
    fgetc(f);
    printf("%d", ungetc('B', f));
    printf(" %d", ungetc('A', f));
    printf(" %d\n", feof(f) != 0);
    fgets(b, sizeof b, f);
    printf("end '%s' %d\n", b, feof(f) != 0);

    fseek(f, 6, SEEK_SET);
    ungetc('q', f), ungetc('p', f);               /* nothing was read yet */
    rest("seek", f);
    ungetc('q', f), ungetc('p', f);
    fseek(f, 0, SEEK_CUR);                        /* forgets the characters, not the position */
    rest("cur", f);
    fclose(f);

    f = fopen(name, "w+b");                       /* two characters, the first of them from the block before */
    if (!f) return 1;
    for (int i = 0; i < 20000; i++) fputc('a' + i % 26, f);
    int bad = 0;
    rewind(f);
    for (int i = 0; i + 1 < 20000; i++) {
        int c = fgetc(f), d = fgetc(f);
        if (c != 'a' + i % 26 || d != 'a' + (i + 1) % 26) bad++;
        if (ungetc(d, f) != d || ungetc(c, f) != c) bad++;
        if (fgetc(f) != c) bad++;
        if (ftell(f) != i + 1) bad++;
    }
    printf("blocks: %d bad\n", bad);
    fclose(f);
    remove(name);
    return 0;
}
