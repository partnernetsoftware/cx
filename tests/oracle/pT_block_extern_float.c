/* C99 6.2.2p4: a float or double read through an extern declaration in a block is a floating value. */
#include <stdio.h>
float a = 9; double d = 2.5; float arr[2] = {1, 2}; unsigned char uc = 200; unsigned u = 4000000000u;
static void P(long long v) { printf("%lld ", v); }
static void f0(void) { P((long long)(a * 2)); P((long long)((a) - 1)); P((long long)(d * 2)); P((long long)a); P((long long)(a > 3)); P(a ? 4 : 5); printf("A\n"); }
static void f1(void) { extern float a; P((long long)(a * 2)); P((long long)((a) - 1)); P((long long)a); printf("B\n"); }
static void f2(void) { char a = 1; { extern float a; P((long long)(a * 2)); P((long long)((a) - 1)); P((long long)a); P((long long)(a)); P((long long)(a > 3)); P(a ? 4 : 5); } P(a); printf("C\n"); }
static void f3(void) { typedef char a; { extern float a; P((long long)(a * 2)); P((long long)((a) - 1)); } P(sizeof(a)); printf("D\n"); }
static void f4(void) { enum { a = 1, d = 2, uc = 3, u = 4 }; { extern float a; extern double d; extern unsigned char uc; extern unsigned u; P((long long)(a * 2)); P((long long)((a) - 1)); P((long long)(d * 2)); P(uc + 1); P((long long)u + 1); P(u > 5); a = 3; d = 1; P((long long)(a + d)); a += 1; P((long long)a); } P(a + d); printf("E\n"); }
static void f5(void) { enum { a = 1 }; { extern float a; { P((long long)(a * 2)); } } { typedef int a; { extern float a; P((long long)(-a)); } } printf("F\n"); }
static void f6(void) { long d = 1; { extern double d; P((long long)(d * 2)); P((long long)((d) * 2)); P((long long)-d); d = d + 1; P((long long)d); } printf("G\n"); }
int main(void) { f0(); f1(); f2(); f3(); f4(); f5(); f6(); return 0; }
