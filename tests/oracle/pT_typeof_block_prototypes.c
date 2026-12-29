/* A block declares a function whose result is a __typeof__, also of a call that gives nothing. */
#include <stdio.h>
static int calls;
void nothing(void) { calls++; }
void take(int n) { calls += n; }
int number(void) { return -3; }
unsigned char byte(void) { return 200; }
char *text(void) { return "text"; }
double real(void) { return 1.5; }
float single(void) { return 2.5f; }
long long wide(void) { return 5000000000; }
int main(void) {
    __typeof__(nothing()) a(void);
    __typeof__(nothing()) b(int);
    __typeof__(take(1)) c(int, char *);
    __typeof__(number()) d(void);
    __typeof__(byte()) e(void);
    __typeof__(text()) f(void);
    __typeof__(real()) g(int);
    __typeof__(single()) h(void);
    __typeof__(wide()) i(void);
    a(); b(4); c(2, "xyz");
    printf("%d\n", calls);
    printf("%d %d %s\n", d(), e(), f());
    printf("%.2f %.2f %lld\n", g(3), h(), i());
    printf("%d %d %d\n", (int)sizeof d(), (int)sizeof e(), (int)sizeof g(1));
    return 0;
}
void a(void) { calls += 10; }
void b(int n) { calls += n * 100; }
void c(int n, char *s) { calls += n * 1000 + s[0]; }
int d(void) { return -7; }
unsigned char e(void) { return 201; }
char *f(void) { return "other"; }
double g(int n) { return n * 1.25; }
float h(void) { return 0.5f; }
long long i(void) { return -5000000001; }
