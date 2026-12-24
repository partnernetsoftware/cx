/* The arithmetic and the conditional operator on enumeration and character constants. */
#include <stdio.h>
enum { M = 4 };
#define P(e) printf("%d ", (int)(e))
static void g(unsigned u, unsigned long p, int i) {
  enum { K = 4 };
  P(K - 5 < u); P(M - 5 < u); P(4 - 5 < u); P(u > K - 5); P(-K < u); P(~K < u); P('a' - 98 < u); P(-'a' < u); P((K, -K) < u); P(K - i < u); P(i - K < u);
  P(K - 5 < p); P(-K < p); P((K - 5) / 2 + u > 9); P((K - 5) / u > 9); P(u / (K - 5)); P((K - 5) % u); P((K - 5) * p > 9); P((-K >> 1) < 0); P((K - 5 + u) >> 28); P((K - 5) >> 28 == -1);
  P((K - 5 | u) > 9); P((K - 5) / p > 9); P((K << 29) < 0); P(-K / 2); P((K - u) >> 28); P((K - 5) == 4294967295u);
}
static void f(unsigned long p, unsigned u, long s, unsigned char c, double d) {
  enum { K = 4 }; long m = -1;
  P((p ? p : K) <= m); P((p ? p : M) <= m); P((p ? p : 4) <= m); P((p ? K : p) > m); P((p ? 4 : p) > m); P((p ? 'a' : p) > m);
  P((u ? u : K) > -1); P((u ? u : 4) > -1); P((u ? K : u) > -1); P((c ? u : c) > -1); P((c ? c : u) > -1); P((s ? p : s) > m); P((s ? s : p) > m); P((s ? s : u) > m);
  P((p ? p : (1 < 2)) > m); P((p ? !p : p) > m); P((p ? p : !p) > m); P((p ? p : sizeof(int)) > m); P(sizeof(p ? c : c));
  P((p ? K : d) / 8 * 100); P((p ? d : K) * 10); P((p ? 1 : d) / 2 * 100);
  P((p ? -1 : u) / 2 > 5); P((u ? -1 : p) > 5); P((p ? K - 5 : u) > 5); P((p + K) > m); P((K + p) > m); P((K - u) > 5); P(K - 5 < u);
}
int main(void) { g(3, 7, 9); f(796, 3, 7, 200, 2.5); printf("\n"); return 0; }
