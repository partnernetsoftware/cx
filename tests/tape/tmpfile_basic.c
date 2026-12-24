#include <stdio.h>
#include <string.h>

int main(void) {
    int cases = 0;

    /* 1. write, rewind, read back, fclose */
    FILE *f1 = tmpfile();
    if (!f1) return 1;
    if (fputs("hello tmpfile\n", f1) < 0) return 2;
    fseek(f1, 0, SEEK_SET);
    char buf[64];
    if (!fgets(buf, sizeof buf, f1) || strcmp(buf, "hello tmpfile\n") != 0) return 3;
    cases++;

    /* 2. two concurrent tmpfiles are independent */
    FILE *f2 = tmpfile();
    if (!f2 || f2 == f1) return 4;
    if (fputs("second", f2) < 0) return 5;
    fseek(f2, 0, SEEK_SET);
    memset(buf, 0, sizeof buf);
    if (fread(buf, 1, 6, f2) != 6 || strcmp(buf, "second") != 0) return 6;
    cases++;

    /* 3. seek + overwrite + read back */
    if (fseek(f1, 6, SEEK_SET) != 0) return 7;
    if (fwrite("WORLD", 1, 5, f1) != 5) return 8;
    fseek(f1, 0, SEEK_SET);
    memset(buf, 0, sizeof buf);
    if (fread(buf, 1, 11, f1) != 11 || memcmp(buf, "hello WORLD", 11) != 0) return 9;
    if (fclose(f1) != 0 || fclose(f2) != 0) return 10;
    cases++;

    /* 4. unevaluated sizeof(tmpfile()) */
    if (sizeof(tmpfile()) != sizeof(FILE *)) return 11;
    cases++;

    printf("TAPE_TMPFILE PASS cases=%d\n", cases);
    return 0;
}
