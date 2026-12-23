#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int sgn(int x) { return x < 0 ? -1 : (x > 0 ? 1 : 0); }

static void check_strcoll_strxfrm(void) {
    printf("sc0:%d\n", sgn(strcoll("", "")));
    printf("sc1:%d\n", sgn(strcoll("abc", "abc")));
    printf("sc2:%d\n", sgn(strcoll("abc", "abd")));
    printf("sc3:%d\n", sgn(strcoll("abd", "abc")));
    printf("sc4:%d\n", sgn(strcoll("ab", "abc")));
    printf("sc5:%d\n", sgn(strcoll("\x7f", "\x80")));

    size_t n0 = strxfrm(0, "hello", 0);
    size_t n1 = strxfrm(0, "", 0);
    printf("xf0:%zu:%zu\n", n0, n1);

    char buf[16];
    memset(buf, 'Z', sizeof buf);
    size_t r1 = strxfrm(buf, "hello", 1);
    printf("xf1:%zu:%c\n", r1, buf[1]);

    memset(buf, 'Z', sizeof buf);
    size_t r2 = strxfrm(buf, "hello", 4);
    printf("xf2:%zu:%c:%c\n", r2, buf[4], buf[5]);

    memset(buf, 'Z', sizeof buf);
    size_t r3 = strxfrm(buf, "hello", 6);
    printf("xf3:%zu:%s:%c\n", r3, buf, buf[6]);

    memset(buf, 'Z', sizeof buf);
    size_t r4 = strxfrm(buf, "hi", 10);
    printf("xf4:%zu:%s:%d\n", r4, buf, (int)(unsigned char)buf[2]);

    memset(buf, 'Z', sizeof buf);
    size_t r5 = strxfrm(buf, "", 5);
    printf("xf5:%zu:%s:%d\n", r5, buf, (int)(unsigned char)buf[0]);
}

static int check_fpos(void) {
    const char *tmp = getenv("TMPDIR");
    if (!tmp || !tmp[0]) tmp = getenv("TEMP");
    if (!tmp || !tmp[0]) tmp = getenv("TMP");
    if (!tmp || !tmp[0]) tmp = "/tmp";

    char path[256];
    FILE *fp = 0;
    for (int attempt = 0; attempt < 64; attempt++) {
        int n = snprintf(path, sizeof path, "%s/cx_fpos_%lx_%d.tmp",
                         tmp, (unsigned long)(size_t)&fp, attempt);
        if (n <= 0 || n >= (int)sizeof path) return 1;
        fp = fopen(path, "w+bx");
        if (fp) break;
    }
    if (!fp) {
        fprintf(stderr, "fpos fixture open failed\n");
        return 1;
    }

    fpos_t p0, p4, p7;
    if (fgetpos(fp, &p0) != 0) { fclose(fp); remove(path); return 1; }
    if (fwrite("0123", 1, 4, fp) != 4) { fclose(fp); remove(path); return 1; }
    if (fgetpos(fp, &p4) != 0) { fclose(fp); remove(path); return 1; }
    if (fwrite("456789", 1, 6, fp) != 6) { fclose(fp); remove(path); return 1; }

    if (fsetpos(fp, &p4) != 0) { fclose(fp); remove(path); return 1; }
    char b3[4] = {0, 0, 0, 0};
    size_t rd1 = fread(b3, 1, 3, fp);
    if (fgetpos(fp, &p7) != 0) { fclose(fp); remove(path); return 1; }

    if (fsetpos(fp, &p4) != 0) { fclose(fp); remove(path); return 1; }
    if (fwrite("XYZ", 1, 3, fp) != 3) { fclose(fp); remove(path); return 1; }

    if (fsetpos(fp, &p7) != 0) { fclose(fp); remove(path); return 1; }
    char b3b[4] = {0, 0, 0, 0};
    size_t rd2 = fread(b3b, 1, 3, fp);

    if (fsetpos(fp, &p0) != 0) { fclose(fp); remove(path); return 1; }
    char all[11];
    memset(all, 0, sizeof all);
    size_t rd3 = fread(all, 1, 10, fp);

    fclose(fp);
    remove(path);

    printf("fp:1:1:1:1:1:1:1:%zu:%s:%zu:%s:%zu:%s\n",
           rd1, b3, rd2, b3b, rd3, all);
    return 0;
}

int main(void) {
    check_strcoll_strxfrm();
    return check_fpos();
}
