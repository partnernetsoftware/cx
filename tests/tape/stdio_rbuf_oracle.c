/* Adversarial glibc oracle test for buffered stdio read semantics:
 * fgets, fgetc, getc, fread (small & >=8192), ungetc (incl. after EOF),
 * ftell, fseek (SET/CUR/END), fflush on read stream, r+ mixed read/write,
 * and redirected non-tty stdin. */
#include <stdio.h>
#include <string.h>

static int fail(const char *msg, long got, long want) {
    fprintf(stderr, "STDIO_RBUF FAIL %s got=%ld want=%ld\n", msg, got, want);
    return 1;
}

int main(int argc, char **argv) {
    const char *path = argc > 1 ? argv[1] : "/tmp/cx_stdio_rbuf_test.dat";
    FILE *f = fopen(path, "wb");
    if (!f) return fail("open-wb", 0, 1);

    /* Write 20000 bytes (> 2 x 8192 buffer) with deterministic pattern and newlines every 40 bytes. */
    char line[41];
    for (int i = 0; i < 500; i++) {
        for (int j = 0; j < 39; j++) line[j] = (char)('A' + ((i + j) % 26));
        line[39] = '\n';
        if (fwrite(line, 1, 40, f) != 40) return fail("write-init", i, 40);
    }
    if (fclose(f) != 0) return fail("close-wb", 1, 0);

    /* 1. Interleaved fgetc / getc / fgets / fread / ftell / ungetc */
    f = fopen(path, "rb");
    if (!f) return fail("open-rb", 0, 1);

    int c0 = fgetc(f);
    if (c0 != 'A') return fail("fgetc-0", c0, 'A');
    if (ftell(f) != 1) return fail("ftell-1", ftell(f), 1);

    if (ungetc('Z', f) != 'Z') return fail("ungetc-Z", 0, 'Z');
    if (ftell(f) != 0) return fail("ftell-after-ungetc", ftell(f), 0);

    int c1 = getc(f);
    if (c1 != 'Z') return fail("getc-unget", c1, 'Z');
    if (ftell(f) != 1) return fail("ftell-after-getc-unget", ftell(f), 1);

    char buf[64];
    if (!fgets(buf, sizeof buf, f)) return fail("fgets-line0", 0, 1);
    if (strlen(buf) != 39 || buf[38] != '\n') return fail("fgets-len0", (long)strlen(buf), 39);
    if (ftell(f) != 40) return fail("ftell-40", ftell(f), 40);

    /* 2. fseek SEEK_CUR forward & backward while read buffer is hot */
    if (fseek(f, 40, SEEK_CUR) != 0) return fail("fseek-cur+40", 1, 0);
    if (ftell(f) != 80) return fail("ftell-80", ftell(f), 80);
    int c80 = fgetc(f);
    if (c80 != 'C') return fail("fgetc-80", c80, 'C'); /* line 2 starts with 'A'+2='C' */

    if (fseek(f, -41, SEEK_CUR) != 0) return fail("fseek-cur-41", 1, 0);
    if (ftell(f) != 40) return fail("ftell-back-40", ftell(f), 40);
    int c40 = fgetc(f);
    if (c40 != 'B') return fail("fgetc-40", c40, 'B'); /* line 1 starts with 'A'+1='B' */

    /* 3. Large fread (>= 8192) crossing buffer boundary */
    if (fseek(f, 100, SEEK_SET) != 0) return fail("fseek-100", 1, 0);
    static char big[10000];
    if (fread(big, 1, sizeof big, f) != sizeof big) return fail("fread-10000", 0, 10000);
    if (ftell(f) != 10100) return fail("ftell-10100", ftell(f), 10100);
    /* Verify byte at offset 100 (line 2, col 20): 'A' + (2+20)%26 = 'W' */
    if (big[0] != 'W') return fail("big-0", big[0], 'W');

    /* 4. SEEK_END -> EOF -> ungetc clears EOF */
    if (fseek(f, -1, SEEK_END) != 0) return fail("fseek-end-1", 1, 0);
    if (fgetc(f) != '\n') return fail("fgetc-last", 0, '\n');
    if (fgetc(f) != EOF) return fail("fgetc-eof", 0, EOF);
    if (!feof(f)) return fail("feof-set", 0, 1);
    if (ungetc('Q', f) != 'Q') return fail("ungetc-after-eof", 0, 'Q');
    if (feof(f)) return fail("feof-cleared", 1, 0);
    if (fgetc(f) != 'Q') return fail("fgetc-Q", 0, 'Q');
    fclose(f);

    /* 5. r+ mixed read/write with buffered read active */
    f = fopen(path, "r+b");
    if (!f) return fail("open-r+b", 0, 1);
    if (!fgets(buf, sizeof buf, f)) return fail("r+-fgets0", 0, 1);
    if (ftell(f) != 40) return fail("r+-ftell40", ftell(f), 40);
    if (fflush(f) != 0) return fail("r+-fflush", 1, 0);
    if (fwrite("HELLO", 1, 5, f) != 5) return fail("r+-fwrite", 0, 5);
    if (fseek(f, 40, SEEK_SET) != 0) return fail("r+-fseek40", 1, 0);
    char check5[6];
    check5[5] = 0;
    if (fread(check5, 1, 5, f) != 5) return fail("r+-fread5", 0, 5);
    if (strcmp(check5, "HELLO") != 0) return fail("r+-verify", check5[0], 'H');
    fclose(f);

    /* 6. Non-tty stdin if "--stdin" passed */
    if (argc > 2 && strcmp(argv[2], "--stdin") == 0) {
        char sbuf[64];
        int sc = getchar();
        if (sc != 'X') return fail("stdin-getchar", sc, 'X');
        if (ungetc('Y', stdin) != 'Y') return fail("stdin-ungetc", 0, 'Y');
        if (!fgets(sbuf, sizeof sbuf, stdin)) return fail("stdin-fgets", 0, 1);
        if (strcmp(sbuf, "Y123\n") != 0) return fail("stdin-val", sbuf[0], 'Y');
    }

    remove(path);
    puts("STDIO_RBUF_ORACLE PASS");
    return 0;
}
