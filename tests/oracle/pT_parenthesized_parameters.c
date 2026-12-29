/* Parentheses in a parameter without a name (C99 6.7.5.3p11), an array type in _Generic, alignment in a type name, and a format that is an expression. */
#include <stdio.h>
typedef int four[4];
int a(four, int); int a(int ([4]), int); int a(int (([4])), int); int a(int *, int);
int a(int y[4], int i) { return y[i]; }
int b(int (*)(int), int); int b(int (int), int); int b(int ((int)), int);
int b(int f(int), int i) { return f(i); }
int c(int (int()), int);
int c(int f(int()), int i) { return f(0) + i; }
static int id(int k) { return k + 1; }
static int null(int g()) { return !g; }
int _Alignas(int __attribute__((aligned(16)))) object;
struct R { int a; } records[2];
int main(void) {
    int x[4] = {1, 2, 3, 4}, one = 1;
    char text[16];
    printf("%d %d %d\n", a(x, 2), b(id, 4), c(null, 10));
    printf("%d %d\n", _Generic(x, char: 1, int[4]: 2, default: 5), _Generic(records, struct R[2]: 1, struct R *: 3));
    printf("%d %d %d\n", (int)_Alignof(int __attribute__((aligned(16)))), (int)_Alignof(__attribute__((aligned(32))) long const), (int)_Alignof(int __attribute__((aligned(16))) *));
    printf("%d %d %d\n", (int)__alignof__(object), (int)((unsigned long)&object % 16), (int)_Alignof(int __attribute__((aligned(2)))));
    printf("\n\n" + 2 * one);
    printf("%%d %s\n" + one, 4, "k");
    fprintf(stdout, "xyz\n" + one);
    sprintf(text, "%%d" + one, 5);
    puts(text);
    snprintf(text, sizeof text, "%d" "%c" + 2 * one, 'q');
    puts(text);
    return 0;
}
