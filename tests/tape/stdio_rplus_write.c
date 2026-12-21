/* A write on an "r+" stream that has read ahead lands where the program stopped reading, whichever function
 * writes. The whole file is compared after fclose, with no ftell or fflush before, which could hide a
 * misplaced write.
 * SEEK 1 calls fseek(f, 0, SEEK_CUR) first, as C asks for. SEEK 0 writes at once, which C leaves undefined;
 * cx's policy for Tape is that every writing function then writes where the program stopped reading.
 * Usage: stdio_rplus_write SCRATCH_FILE [standard|extension|report]
 * standard: only SEEK 1; extension: only SEEK 0; report: as extension, but status 0 whatever the results are */
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

enum { LINES = 2500, SIZE = LINES * 8 };   /* over two read blocks of 8192 bytes */
static char before[SIZE + 1], want[SIZE + 16], got[SIZE + 32];

static int vput(FILE *f, const char *format, ...) {
    va_list ap;
    int n;
    va_start(ap, format);
    n = vfprintf(f, format, ap);
    va_end(ap);
    return n;
}

static int put(FILE *f, int how) {
    const char *text = "written\n";
    if (how == 0) return fputs(text, f) >= 0;
    if (how == 1) return fprintf(f, "%s-%d\n", "write", 7) == 8;
    if (how == 2) return vput(f, "%s-%d\n", "write", 7) == 8;
    if (how == 3) return fwrite(text, 1, 8, f) == 8;
    for (int i = 0; i < 8; i++)
        if ((how == 4 ? fputc(text[i], f) : putc(text[i], f)) != text[i]) return 0;
    return 1;
}

/* Read LINE lines, push back a byte when BACK is set, write, and read on when the file has more. */
static int check(const char *path, int how, int seek, int line, int back) {
    char b[16];
    int at = line * 8 - back, n;
    FILE *f = fopen(path, "wb");
    if (!f || fwrite(before, 1, SIZE, f) != SIZE || fclose(f)) return 1;
    f = fopen(path, "r+b");
    if (!f) return 2;
    for (int i = 0; i < line; i++) if (!fgets(b, sizeof b, f)) return 3;
    if (back && ungetc('\n', f) != '\n') return 4;
    if (seek && fseek(f, 0, SEEK_CUR)) return 5;
    if (!put(f, how)) return 6;
    if (fclose(f)) return 7;
    memcpy(want, before, SIZE);
    memcpy(want + at, how == 1 || how == 2 ? "write-7\n" : "written\n", 8);
    f = fopen(path, "rb");
    if (!f) return 8;
    n = (int)fread(got, 1, sizeof got, f);
    fclose(f);
    if (n != (at + 8 > SIZE ? at + 8 : SIZE)) return 9;
    return memcmp(got, want, n) ? 10 : 0;
}

/* ftell gives the end of the line that was read, not where the descriptor is after reading ahead. */
static int check_tell(const char *path) {
    char b[16];
    FILE *f = fopen(path, "wb");
    if (!f || fwrite(before, 1, SIZE, f) != SIZE || fclose(f)) return 1;
    f = fopen(path, "r+b");
    if (!f || ftell(f) != 0) return 2;
    for (int i = 1; i <= LINES; i++)
        if (!fgets(b, sizeof b, f) || ftell(f) != i * 8) return 3;
    if (fseek(f, 0, SEEK_SET) || !fgets(b, sizeof b, f)) return 4;
    if (ungetc('\n', f) != '\n' || ftell(f) != 7) return 5;
    return fclose(f) ? 6 : 0;
}

int main(int argc, char **argv) {
    static const char *names[] = { "fputs", "fprintf", "vfprintf", "fwrite", "fputc", "putc" };
    /* read ahead; the block used up; nothing read; the end of the file */
    static const int lines[] = { 1, 1024, 0, LINES };
    int bad = 0, ran = 1, rc;
    if (argc < 2) return 2;
    int report = argc > 2 && !strcmp(argv[2], "report");
    int first = argc > 2 && !strcmp(argv[2], "standard"), last = argc > 2 && !first ? 0 : 1;
    for (int i = 0; i < LINES; i++) snprintf(before + i * 8, 9, "%07d\n", i);
    rc = check_tell(argv[1]);
    if (rc) { bad = 1; printf("STDIO_RPLUS FAIL ftell step=%d\n", rc); }
    for (int how = 0; how < 6; how++)
        for (int seek = first; seek <= last; seek++)
            for (int k = 0; k < 4; k++)
                for (int back = 0; back <= (lines[k] > 0); back++) {
                    rc = check(argv[1], how, seek, lines[k], back);
                    ran++;
                    if (!rc) continue;
                    bad++;
                    printf("STDIO_RPLUS FAIL %s seek=%d lines=%d ungetc=%d step=%d\n", names[how], seek, lines[k], back, rc);
                }
    remove(argv[1]);
    printf("STDIO_RPLUS %s cases=%d bad=%d\n", bad ? "FAIL" : "PASS", ran, bad);
    return bad && !report;
}
