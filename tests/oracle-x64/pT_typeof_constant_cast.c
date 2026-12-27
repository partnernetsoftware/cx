/* A cast to __typeof__ of an integer keeps an integer constant expression (C99 6.6p6). */
#include <stdio.h>
static int n = 1;
static unsigned int word;
static unsigned char byte;
static signed char small;
static _Bool flag;
static long long wide;
static int from_byte = (__typeof__(byte))300, from_flag = (__typeof__(flag))300, from_small = (__typeof__(small))200;
static int from_real = (__typeof__(n))3.9;
static long long from_word = (__typeof__(word))-1, from_wide = (__typeof__(wide))-1;
static int none = (__typeof__(n))0;
static int row[(__typeof__(n))3];
enum { LOW = (__typeof__(byte))260 };
struct bits { int m : (const __typeof__(n))3; };
static int pick(int value) {
    switch (value) {
    case (__typeof__(byte))261: return 9;
    default: return 1;
    }
}
int main(void) {
    static int local = (__typeof__(byte))257;
    struct bits b = { 3 };
    int block[(__typeof__(n))2] = { 1 };
    printf("%d %d %d %d\n", from_byte, from_flag, from_small, from_real);
    printf("%lld %lld %d %d\n", from_word, from_wide, none == 0, (int)(sizeof row / sizeof row[0]));
    printf("%d %d %d %d %d %d\n", LOW, b.m, pick(5), pick(6), local, (int)(sizeof block / sizeof block[0]) + block[0]);
    return n - 1;
}
