/* One block declares an extern object more than once, with one type, also the length of an array in the second place. */
#include <stdio.h>
extern int x;
static void add(void) { extern int x; extern int x; x++; { extern int x; extern int x; x += 10; } }
int main(void) {
    extern int x; extern int x;
    extern double d, d; extern const char *text; extern const char *text;
    extern unsigned char bytes[]; extern unsigned char bytes[3];
    extern long long wide[2]; extern long long wide[]; extern long long wide[2];
    add();
    printf("%d %.2f %s\n", x, d, text);
    printf("%d %d %lld\n", bytes[2], (int)sizeof bytes, wide[1]);
    { int x = 1; printf("%d ", x); { extern int x; extern int x; x -= 3; printf("%d\n", x); } }
    for (int i = 0; i < 2; i++) { extern int x; extern int x; x *= 2; }
    printf("%d\n", x);
    return 0;
}
int x = 5; double d = 1.5; const char *text = "text"; unsigned char bytes[3] = {1, 2, 203}; long long wide[2] = {1, 5000000000};
