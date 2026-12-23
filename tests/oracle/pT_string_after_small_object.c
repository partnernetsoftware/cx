/* A string literal that starts in the padding behind an object of fewer than 8 bytes keeps all its characters, also
 * after the object is written.  The objects are writable, constant or zero, and the strings of several lengths. */
#include <stdio.h>
#include <string.h>

struct S3 { char c[3]; };
struct S6 { short a, b, c; };

#define AFTER(ID, DECL, SET) \
    DECL; \
    static const char *s##ID = "<" #ID ">"; \
    static const char *l##ID = "a longer string of number " #ID; \
    static void set##ID(void) { SET; }
#define SHOW(ID) set##ID(); printf("%s %s %d\n", s##ID, l##ID, (int)(strlen(s##ID) + strlen(l##ID)));

AFTER(1, static char a1[1] = "", a1[0] = -1)
AFTER(2, static char a2[2] = "", memset(a2, -1, 2))
AFTER(3, static char a3[3] = "z", memset(a3, -1, 3))
AFTER(4, static char a4[4] = "", memset(a4, -1, 4))
AFTER(5, static char a5[5] = "yy", memset(a5, -1, 5))
AFTER(6, static char a6[6] = "", memset(a6, -1, 6))
AFTER(7, static char a7[7] = "xxx", memset(a7, -1, 7))
AFTER(8, static signed char b8 = 1, b8 = -1)
AFTER(9, static short b9 = 1, b9 = -1)
AFTER(10, static int b10 = 1, b10 = -1)
AFTER(11, static float b11 = 1, b11 = -1)
AFTER(12, static _Bool b12 = 0, b12 = 1)
AFTER(13, static struct S3 c13 = {{1}}, memset(&c13, -1, 3))
AFTER(14, static struct S6 c14 = {1}, memset(&c14, -1, 6))
AFTER(15, static short d15[3] = {1}, memset(d15, -1, 6))
AFTER(16, static const char e16[5] = "cons", if (e16[1] != 'o') s16 = 0)
AFTER(17, static const int e17 = 5, if (e17 != 5) s17 = 0)
AFTER(18, static const struct S3 e18 = {{7}}, if (e18.c[0] != 7) s18 = 0)
AFTER(19, char g19[6] = "", memset(g19, -1, 6))
AFTER(20, static unsigned char h20[13] = {1}, memset(h20, -1, 13))

int main(void) {
    static char in[6] = "loc";
    static const char *local = "a literal of a static local";
    in[5] = -1;
    SHOW(1) SHOW(2) SHOW(3) SHOW(4) SHOW(5) SHOW(6) SHOW(7) SHOW(8) SHOW(9) SHOW(10)
    SHOW(11) SHOW(12) SHOW(13) SHOW(14) SHOW(15) SHOW(16) SHOW(17) SHOW(18) SHOW(19) SHOW(20)
    printf("%s %s %d\n", in[0] == 'l' ? "l" : "?", local, (signed char)a1[0] + (signed char)a7[6] + b8 + b9 + b10 + (int)b11 + b12);
    printf("%d %d %d %d %d\n", (signed char)c13.c[2], c14.c, d15[2], h20[12], (signed char)g19[5]);
    return 0;
}
