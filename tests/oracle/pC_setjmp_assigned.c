/* CX extension, not C99: 7.13.1.1p4 allows setjmp only in the forms of pC_setjmp_standard_forms.c. */
/* v = setjmp(j) for each kind of v, and setjmp as a part of an expression: each longjmp gives its value to v again. A
 * case that would jump for ever counts its jumps and stops. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <setjmp.h>
/* The result goes to an object with a name first: setjmp in a store to an element, a member or through a pointer is refused
 * (tools/check-setjmp-forms.cx). */
#define STORE(x, v) do { int r_ = (v); x = r_; } while (0)

struct pair { int a, b; };
struct bits { unsigned a : 3, b : 5, c : 4; };
struct task { jmp_buf j; int r; };

static jmp_buf j, k;
static int shared, calls, results[2], place[4];
static long wide;
static double real;
static struct task tasks[2];
static volatile int turn, left;

static void begin(void) { turn = 0; left = 20; }
static void again(void) { if (turn < 3) { turn++; longjmp(j, turn + 4); } }
static void limit(void) { if (!left--) { puts("endless"); exit(1); } }
static int next(void) { return calls++; }
static int join(int a, int b) { return a * 100 + b; }
static int far(int a, int b, int c, int d, int e, int f, int g, int h, int i, int l, int m)
{
    return a + b * 2 + c * 3 + d * 4 + e * 5 + f * 6 + g * 7 + h * 8 + i * 9 + l * 10 + m * 11;
}

static void local(void) { begin(); volatile int v = 9; v = setjmp(j); printf("%d ", v); again(); }
static void parameter(int v, long w) { begin(); w = v = setjmp(j); printf("%d,%ld ", v, w); again(); }
static void file_scope(void)
{
    begin(); shared = setjmp(j); printf("%d ", shared); again();
    begin(); wide = setjmp(j); printf("%ld ", wide); again();
}
static void compared(void)
{
    volatile int v;
    if ((v = setjmp(j)) == 0) { printf("first "); longjmp(j, 3); }
    printf("%d ", v);
}
static void member(void)
{
    static struct pair s = {1, 2};
    struct pair *volatile p = &s;
    begin(); STORE(p->b, setjmp(j)); printf("%d,%d ", s.a, s.b); again();
}
static void element(void)
{
    volatile int v[4] = {0}, i = 2;
    begin(); STORE(v[i], setjmp(j)); printf("%d,%d,%d ", v[1], v[2], v[3]); again();
}
static void called_once(void) { begin(); STORE(place[next()], setjmp(j)); printf("%d:%d,%d ", calls, place[0], place[1]); again(); }
static void bit_field(void)
{
    static struct bits s = {1, 2, 3};
    struct bits *volatile p = &s;
    begin(); STORE(s.b, setjmp(j)); printf("%d,%d,%d ", s.a, s.b, s.c); again();
    begin(); STORE(p->c, setjmp(j)); printf("%d,%d,%d ", s.a, s.b, s.c); again();
}
static void floating(void)
{
    volatile double d;
    volatile float f;
    begin(); d = setjmp(j); printf("%g ", d); again();
    begin(); real = setjmp(j); printf("%g ", real); again();
    begin(); f = setjmp(j); printf("%g ", f); again();
}
static void initializers(void)
{
    struct wide { double d; float f; short s; };
    begin(); float f[3] = {1, setjmp(j), 2}; printf("%g,%g,%g ", f[0], f[1], f[2]); again();
    begin(); double d[2] = {-setjmp(j), 2}; printf("%g,%g ", d[0], d[1]); again();
    begin(); short h[3] = {7, setjmp(j), 8}; printf("%d,%d,%d ", h[0], h[1], h[2]); again();
    begin(); _Bool b[3] = {0, setjmp(j), 1}; printf("%d,%d,%d ", b[0], b[1], b[2]); again();
    begin(); double e[2][2] = {{1, setjmp(j)}, {3, 4}}; printf("%g,%g,%g ", e[0][1], e[1][0], e[1][1]); again();
    begin(); struct wide w[2] = {{1, 2, 3}, {4, setjmp(j), 5}}; printf("%g,%g,%d ", w[1].d, w[1].f, w[1].s); again();
    begin(); struct pair o[] = {setjmp(j), 1, 2}; printf("%d,%d,%d ", o[0].a, o[1].a, (int)(sizeof o / sizeof *o)); again();
}
static void plus_one(void) { volatile int v; begin(); v = setjmp(j) + 1; printf("%d ", v); again(); }
static void two_jumps(void)
{
    volatile int v;
    int *volatile p = (int *)&v;
    begin(); STORE(*p, setjmp(j)); printf("%d ", v); limit();
    if (v == 0) longjmp(j, 1);
    if (v == 1) longjmp(j, 2);
}
static void two_buffers(void)
{
    volatile int n = 0, m = 0;
    STORE(results[0], setjmp(j));
    STORE(results[1], setjmp(k));
    printf("%d,%d ", results[0], results[1]);
    if (m < 2) { m++; longjmp(k, m + 6); }
    if (n < 2) { n++; longjmp(j, n + 3); }
}
static void variable_array(int n)
{
    int a[n], v;
    for (int i = 0; i < n; i++) a[i] = i;
    begin(); STORE(a[1], setjmp(j)); printf("%d,%d,%d,%d ", a[0], a[1], a[n - 1], (int)(sizeof a / sizeof *a)); again();
    begin(); v = setjmp(j);
    int b[n + turn];
    b[0] = turn;
    printf("%d,%d,%d ", v, b[0], a[n - 1]); again();
}
static void argument(void)
{
    begin(); int r = join(1, setjmp(j)); printf("%d ", r); again();
    begin(); r = far(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, setjmp(j)); printf("%d ", r); again();
}
static void frame_4096(int x)
{
    char buf[4096];
    int a[3];
    buf[0] = buf[4095] = x;
    begin(); STORE(a[2], setjmp(j)); printf("%d,%d,%d ", a[2], buf[0], buf[4095]); again();
}
static void frame_70000(int x)
{
    char buf[70000];
    struct pair s, *volatile p = &s;
    memset(buf, x, sizeof buf); s.a = x;
    begin(); STORE(p->b, setjmp(j)); printf("%d,%d,%d ", s.a, s.b, buf[69999]); again();
}
static void not_yet(void)
{
    static struct pair s;
    struct pair *volatile p = &s;
    volatile int v;
    begin(); v = setjmp(j); limit(); if (!v) longjmp(j, 1);
    printf("%d ", v);
    begin(); STORE(p->b, setjmp(j)); limit(); if (!p->b) longjmp(j, 1);
    printf("%d ", s.b);
}
static void in_parentheses(void)
{
    int a[3];
    begin(); STORE(a[1], (setjmp)(j)); printf("%d ", a[1]); again();
    begin(); STORE(a[1], ((setjmp))(j)); printf("%d ", a[1]); again();
    begin(); STORE(a[1], (*setjmp)(j)); printf("%d ", a[1]); again();
    begin(); STORE(a[1], /* ( */ setjmp /* ) */ (j)); printf("%d ", a[1]); again();
}
#define TRY(b, x) ((x) = setjmp(b))
#define MARK setjmp
#define CATCH(b) if (setjmp(b) == 0)
static void in_macro(void)
{
    int a[3], v;
    begin(); if (TRY(j, v) == 0) printf("try "); printf("%d ", v); again();
    begin(); STORE(a[2], MARK(j)); printf("%d ", a[2]); again();
    CATCH(j) { printf("in "); longjmp(j, 2); } else printf("out ");
}
static void own_buffer(void)
{
    struct task *volatile p = tasks + 1;
    begin(); STORE(p->r, setjmp(p->j)); printf("%d ", tasks[1].r);
    if (turn < 3) { turn++; longjmp(tasks[1].j, turn + 4); }
}
int main(void)
{
#define CASE(f, ...) printf(#f " "); fflush(stdout); f(__VA_ARGS__); puts(""); fflush(stdout)
    CASE(local); CASE(parameter, 1, 2); CASE(file_scope); CASE(compared); CASE(member); CASE(element); CASE(called_once); CASE(bit_field);
    CASE(floating); CASE(plus_one); CASE(initializers); CASE(two_jumps); CASE(two_buffers); CASE(variable_array, 9); CASE(argument);
    CASE(frame_4096, 6); CASE(frame_70000, 5); CASE(not_yet); CASE(in_parentheses); CASE(in_macro); CASE(own_buffer);
    return 0;
}
