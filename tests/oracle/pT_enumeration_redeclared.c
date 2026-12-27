/* An object or a function may be declared with an enumeration and with its integer type (C99 6.7.2.2p4). */
#include <stdio.h>
enum kind { K0, K1 }; typedef enum kind T; typedef enum kind T; enum neg { N = -1 };
extern enum kind a; unsigned a = 5; extern unsigned b; enum kind b = K1; extern enum kind c[]; extern unsigned c[2]; unsigned c[2] = {1, 2};
extern enum kind *p; unsigned *p = c; extern unsigned (*fp)(enum kind); enum kind (*fp)(unsigned); extern enum neg n; int n = -7; extern enum kind d[3]; unsigned d[] = {7, 8, 9};
unsigned f(unsigned); enum kind f(enum kind x) { return x; } static enum kind s(enum kind); static unsigned s(unsigned x) { return x + 1; } unsigned g(); enum kind g() { return K1; }
unsigned late = 3, w[2] = {3, 4};
int main(void) { extern enum kind a; extern unsigned b, c[]; extern enum kind late; extern enum kind w[]; { extern unsigned late; extern unsigned w[2]; late++; w[1]++; }
  fp = f; enum kind l = c[1]; unsigned *q = &l; l = 3000000000u; printf("%u %u %u %u %u %u %d %u %u %u %u %u %u %u %d\n", a, b, c[1], *p, fp(4), s(1), n, d[2], g(), late, w[1], *q, 1 ? l : a, l > n, _Generic(&a, enum kind *: 1, default: 0)); return 0; }
