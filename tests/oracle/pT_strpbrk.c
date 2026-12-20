#include <stdio.h>
#include <string.h>

int main(void) {
    const char *s = "hello, world!";
    const char *p1 = strpbrk(s, ",!");
    const char *p2 = strpbrk(s, "xyz");
    const char *p3 = strpbrk(s, "");
    const char *p4 = strpbrk("", "abc");
    const char *p5 = strpbrk(s, "h");
    const char *p6 = strpbrk(s, "!");
    printf("%d %d %d %d %d %d\n",
           p1 ? (int)(p1 - s) : -1,
           p2 ? (int)(p2 - s) : -1,
           p3 ? (int)(p3 - s) : -1,
           p4 ? (int)(p4 - "") : -1,
           p5 ? (int)(p5 - s) : -1,
           p6 ? (int)(p6 - s) : -1);
    return 0;
}
