#define _POSIX_C_SOURCE 200809L
#include <setjmp.h>
#include <stdio.h>

/* Exercise the public header and both non-local jump return paths. */
static jmp_buf env;
static void back(int n) { _longjmp(env, n); }

int main(void) {
    char name[L_tmpnam];
    if (sizeof name < 20) return 1;
    volatile int step = 0;
    int resumed = _setjmp(env);
    if (!step++) back(0);
    if (step == 2) {
        if (resumed != 1) return 2;
        back(47);
    }
    if (resumed != 47) return 3;
    FILE *f = tmpfile();
    if (!f || fputs("AB", f) < 0 || fseek(f, 0, SEEK_SET)) return 4;
    int (*read_byte)(FILE *) = getc_unlocked;
    void (*take)(FILE *) = flockfile, (*give)(FILE *) = funlockfile;
    take(f);
    take(f);
    if (read_byte(f) != 'A' || ungetc(255, f) != 255 || read_byte(f) != 255) return 5;
    give(f);
    if (read_byte(f) != 'B' || read_byte(f) != EOF || !feof(f)) return 6;
    give(f);
#ifdef __linux__
    const long offset = 1L << 33;
    if (fseeko(f, offset, SEEK_SET) || ftello(f) != offset) return 7;
#endif
    if (fclose(f)) return 8;
    puts("POSIX_STDIO_NAMES PASS");
    return 0;
}
