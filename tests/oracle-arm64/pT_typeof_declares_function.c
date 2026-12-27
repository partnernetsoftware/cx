/* A name without a star after typeof of a function declares a function, with the parameters of that function. */
#include <stdio.h>
static int two(int a, int b) { return a * 10 + b; }
static double half(double a, float b) { return a / 2 + b; }
static const char *word(int n) { return n ? "yes" : "no"; }
static unsigned char low(int v) { return (unsigned char)v; }
static __typeof__(two) later;
static __typeof__(half) half_later;
static __typeof__(word) word_later;
typedef __typeof__(half) half_fn;
typedef __typeof__(*word) word_fn;
static int use(void) { return later(3, 8); }
#define KIND(e) _Generic((e), char *: 1, const char *: 2, unsigned char: 3, default: 9)
int main(void) {
    __typeof__(low) low_later, *pl = low;
    int (*q)(int, int) = two;
    __typeof__(*q) last, *pq = q;
    half_fn *h = half;
    word_fn *w = word;
    __typeof__(two) *t = two;
    printf("%d %d %d %d\n", use(), later(4, 3), last(6, 5), (*pq)(2, 1));
    printf("%.2f %.2f %.2f\n", half_later(3, 1), h(5, 1), (*h)(7, 1));
    printf("%s %s %s\n", word_later(1), w(0), (*w)(1));
    printf("%d %d %d %d\n", low_later(300), pl(301), KIND(low_later(1)), t(1, 2));
    printf("%d %d %d\n", KIND(word_later(1)), KIND(w(1)), KIND((*w)(1)));
    return 0;
}
static int later(int a, int b) { return a - b; }
static double half_later(double a, float b) { return a * 2 + b; }
static const char *word_later(int n) { return n ? "later" : "never"; }
unsigned char low_later(int v) { return (unsigned char)(v + 1); }
int last(int a, int b) { return a * b; }
