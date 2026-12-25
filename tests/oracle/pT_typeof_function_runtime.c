/* typeof of a library function, with a star: a pointer to it that converts its arguments. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    char b[64];
    double d = 64.5;
    float half = 0.5f;
    __typeof__(strlen) *len = strlen;
    __typeof__(printf) *out = printf;
    __typeof__(snprintf) *put = snprintf;
    __typeof__(putchar) *letter = putchar;
    __typeof__(malloc) *room = malloc;
    __typeof__(free) *drop = free;
    printf("%d %d\n", (int)len("four"), (int)(*(__typeof__(*strlen) *)strlen)("three"));
    out("%d %g %s\n", 4, 1.5f, "out");
    put(b, sizeof b, "%d %g %s", 5, 2.5, "put");
    puts(b);
    put(b, d - 60, "%s", "seven");
    puts(b);
    printf("%d\n", letter(d + half));
    printf("%d\n", letter(d * half - 22));
    char *p = room(d);
    strcpy(p, "room");
    puts(p);
    drop(p);
    return 0;
}
