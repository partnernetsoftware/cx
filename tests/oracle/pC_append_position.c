// covers: C99-7.19
/* Position of a stream that appends: at the end of the file after the opening, and after each write, wherever
 * fseek left it. */
#include <stdio.h>

static const char *name = "pC_append_position.tmp";

static void fill(void) {
    FILE *f = fopen(name, "wb");
    if (f) { fputs("0123456789", f); fclose(f); }
}

static void show(void) {
    char b[80];
    FILE *f = fopen(name, "rb");
    size_t n = f ? fread(b, 1, 79, f) : 0;
    b[n] = 0;
    printf("  file '%s'\n", b);
    if (f) fclose(f);
}

static void writes(const char *what, FILE *f) {
    printf("%s: %ld", what, ftell(f));
    fputc('A', f);
    printf(" %ld", ftell(f));
    fprintf(f, "%d", 42);
    printf(" %ld", ftell(f));
    printf(" %d", fseek(f, 3, SEEK_SET));
    printf(" %ld", ftell(f));
    fputs("BC", f);
    printf(" %ld", ftell(f));
    fseek(f, -1, SEEK_CUR);
    fwrite("DEF", 1, 3, f);
    printf(" %ld", ftell(f));
    printf(" %d\n", fclose(f));
    show();
}

int main(void) {
    FILE *f;
    fill();
    if ((f = fopen(name, "ab")) != 0) writes("a", f);
    fill();
    if ((f = fopen(name, "a+b")) != 0) {
        printf("a+: %ld", ftell(f));
        printf(" %c", fgetc(f));
        printf(" %ld\n", ftell(f));
        fseek(f, 0, SEEK_CUR);                    /* needed between reading and writing */
        writes("a+", f);
    }
    remove(name);
    if ((f = fopen(name, "ab")) != 0) writes("new", f);
    remove(name);
    return 0;
}
