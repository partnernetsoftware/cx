/* What ftell, fseek and the next read or write see while a byte is pushed back with ungetc.  All files are
 * binary.  FGETC_FIRST is the workaround: the byte is read again before ftell or fseek. */
#include <stdio.h>
#include <string.h>
#define DATA "history-ungetc.dat"
#ifdef FGETC_FIRST
#define BACK(f) fgetc(f)
#else
#define BACK(f) (void)0
#endif

static FILE *start(const char *mode) {
    FILE *f = fopen(DATA, "wb");
    if (!f || fwrite("abcdef", 1, 6, f) != 6 || fclose(f)) return 0;
    f = fopen(DATA, mode);
    if (!f || fgetc(f) != 'a' || fgetc(f) != 'b' || ungetc('b', f) != 'b') return 0;
    BACK(f);
    return f;
}

static int whole(const char *what) {
    char got[16];
    size_t n;
    FILE *f = fopen(DATA, "rb");
    if (!f) return 1;
    n = fread(got, 1, sizeof got - 1, f);
    got[n] = 0;
    printf(" %s=%s", what, got);
    return fclose(f);
}

int main(void) {
    FILE *f = start("rb");
    if (!f) return 1;
    printf("ftell=%ld", ftell(f));
    if (fclose(f) || !(f = start("rb")) || fseek(f, 4, SEEK_SET)) return 2;
    printf(" read_set=%c", fgetc(f));
    if (fclose(f) || !(f = start("rb")) || fseek(f, 1, SEEK_CUR)) return 3;
    printf(" read_cur=%c", fgetc(f));
    if (fclose(f) || !(f = start("r+b")) || fseek(f, 4, SEEK_SET) || fwrite("X", 1, 1, f) != 1 || fclose(f)) return 4;
    if (whole("write_set") || !(f = start("r+b")) || fseek(f, 0, SEEK_CUR) || fwrite("X", 1, 1, f) != 1 || fclose(f)) return 5;
    if (whole("write_cur")) return 6;
    printf("\n");
    remove(DATA);
    return 0;
}
