/* Enumeration and character constants are int: the usual conversions with unsigned operands apply. */
#include <stdio.h>
#include <stdbool.h>
#include <stddef.h>
enum { Z = 0, BIG = 0x7fffffff, NEG = -7 };
enum U { UB = 3000000000u };
#define P(e) printf("%d ", (int)(e))
static int va(int n, ...) { return n; }
static void f(unsigned u, unsigned long p, int *q, void (*fp)(void), double d) {
  P(0 - 1 < u); P((p ? 0 : u) - 1 > 5); P(Z - 1 < u); P((p ? Z : u) - 1 > 5); P(false - 1 < u); P(true - 2 < u);
  P(q == Z); P((p ? q : 0) == q); P((p ? q : NULL) == q); P((p ? 0 : q) == NULL); P((q ? q : NULL)[1]); P(*(q ? q : 0)); P(q != 0);
  P(UB > 0); P(UB + UB > 5); P((UB + UB) >> 16); P(UB / 2 > 5); P(-UB > 0); P(UB > -1); P(sizeof(UB)); P(sizeof(Z)); P(sizeof('a')); P(sizeof('a' + 1l)); P(sizeof(p ? Z : p)); P(sizeof(p ? Z : u));
  P((BIG + u) > 5); P(NEG / 2); P(NEG % 4); P(NEG >> 1); P((NEG + u) > 5); P(NEG * d); P(!Z); P(~Z); P(-Z); P(q[Z]); P(*(q + true));
  P(fp == NULL); P(fp == 0); P((NEG, 3)); P((p ? NEG : NEG) < u); P(Z ? 1 : NEG); P(NEG && Z); P(va(1, NEG, 'a', UB)); printf("%d %c %u ", NEG, 'a', UB); long l = NEG; unsigned long ul = NEG; P(l < 0); P(ul > 9); l = UB; P(l > 0); P(l >> 20);
  switch (NEG) { case NEG: P(1); } bool b = NEG; P(b); float ff = NEG; P(ff * 2); P(NEG == -7.0); int *z = Z; P(z == 0); z = NULL; P(!z);
}
int main(void) { int a[2] = {5, 6}; f(3, 7, a, 0, 1.5); printf("\n"); return 0; }
