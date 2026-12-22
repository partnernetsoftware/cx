/* Regression test: rewind() works on both default and Tape backends (clears EOF/ungetc, resets pos). */
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main(void) {
    char path[64];
    snprintf(path, sizeof path, "cx_oracle_rewind_%d.dat", (int)getpid());
    FILE *f = fopen(path, "w+");
    if (!f) { puts("OPEN_FAIL"); return 1; }
    fputs("ab\ncd\n", f);
    rewind(f);
    char b[16];
    if (!fgets(b, sizeof b, f)) { fclose(f); remove(path); return 2; }
    printf("1:%s", b);
    while (fgetc(f) != EOF) {}
    int eof_before = feof(f) != 0;
    rewind(f);
    int eof_after = feof(f) != 0;
    int c1 = fgetc(f);
    ungetc('Z', f);
    rewind(f);
    int c2 = fgetc(f);
    printf("2:%d %d %c %c\n", eof_before, eof_after, c1, c2);
    fclose(f);
    remove(path);
    return 0;
}
