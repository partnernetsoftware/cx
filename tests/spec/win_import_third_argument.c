/* A function of the Windows C library or of kernel32 with three arguments, one for each program: a program that also
 * uses the string functions of the runtime would not import it.  Exits with 0 when the third argument arrived. */
#include <stdio.h>
#include <string.h>

static unsigned char a[64];
static const char *volatile text = "abcdef";

int main(void) {
    volatile int none = 0, three = 3;
    int bad = 0;
    for (int i = 0; i < 64; i++) a[i] = (unsigned char)i;
#if defined USE_memmove
    memmove(a + 10, a + 30, none);
    bad += a[10] != 10;
    memmove(a + 10, a + 30, three);
    bad += (a[12] != 32 || a[13] != 13) * 2;
    memmove(a + 40, a + 1, 3);
    bad += (a[42] != 3 || a[43] != 43) * 4;
#elif defined USE_strncmp
    bad += strncmp(text, "abcxyz", three) != 0;
    bad += (strncmp(text, "abcxyz", 4) >= 0) * 2;
    bad += (strncmp(text, "xyz", none) != 0) * 4;
    bad += (!strncmp(text, "abcq", 3) != 1) * 8;
#elif defined USE_rename /* MoveFileExW */
    FILE *f = fopen("third-argument.a", "w");
    fputs("x", f);
    fclose(f);
    fclose(fopen("third-argument.b", "w"));
    bad += rename("third-argument.a", "third-argument.b") != 0;
    f = fopen("third-argument.b", "r");
    bad += (!f || fgetc(f) != 'x') * 2;
    if (f) fclose(f);
    remove("third-argument.b");
#elif defined USE_memset
    memset(a + 10, 7, none);
    bad += a[10] != 10;
    memset(a + 10, 7, three);
    bad += (a[12] != 7 || a[13] != 13) * 2;
#elif defined USE_memcmp
    bad += memcmp(text, "abcxyz", three) != 0;
    bad += (memcmp(text, "abcxyz", 4) >= 0) * 2;
    bad += (memcmp(text, "xyz", none) != 0) * 4;
#elif defined USE_memcpy
    memcpy(a + 10, a + 30, none);
    bad += a[10] != 10;
    memcpy(a + 10, a + 30, three);
    bad += (a[12] != 32 || a[13] != 13) * 2;
#else
#error name a function
#endif
    return bad;
}
