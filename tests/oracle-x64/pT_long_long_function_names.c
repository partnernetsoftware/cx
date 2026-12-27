/* The result of a function is long long also through its name in parentheses or in an expression; so is an element of a
 * row of long long that a pointer reaches. */
#include <stdio.h>
#define K(e) _Generic((e), long: "l", long long: "ll", unsigned long long: "ull", default: "?")
typedef long long wide;
static long long a(void) { return 1; }
static unsigned long long c(int x) { return x; }
static long long (*ga)(void) = a;
int main(void) {
    long long (*la)(void) = a; long long (*row)[3] = 0; long long two[2][3]; wide (*tr)[3] = 0; long (*lrow)[3] = 0; static long long (*sr)[2]; long long (*cube)[2][3] = 0;
    printf("%s %s %s %s %s %s %s\n", K((a)()), K((*a)()), K((**a)()), K((&a)()), K((c)(1)), K((*la)()), K((*ga)()));
    printf("%s %s %s %s\n", K((1 ? a : a)()), K((0, a)()), K((1 ? la : a)()), K(((a))()));
    printf("%s %s %s %s %s %s\n", K((*row)[1]), K(row[0][1]), K(two[1][1]), K((*two)[1]), K((*tr)[1]), K((*lrow)[1]));
    printf("%s %s %s\n", K((*sr)[1]), K((*cube)[1][1]), K(cube[0][1][1]));
    (void)row; (void)two; (void)tr; (void)lrow; (void)cube; return 0;
}
