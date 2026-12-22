/* Regression test: x86_64 default backend callback parameters of function type
 * taking a function-pointer typedef (T (Step) / T p(Step)) and doubly-parenthesized
 * abstract void parameter lists (T ((void))). */
#include <stdio.h>
#include <stddef.h>
#include <stdint.h>

typedef int (*Step)(int);
typedef int IntTd;

static int inc1(int x) { return x + 1; }
static int f_step(int p(Step), int x) { return p(inc1) + x; }
static int g_step(Step s) { return s(20); }
static int f_void(int p(void), int x) { return p() + x; }
static int g_void(void) { return 30; }
static double fd_step(double p(Step), int x) { return p(inc1) + x; }
static double gd_step(Step s) { return (double)s(10) + 0.5; }
static double fd_void(double p(void), int x) { return p() + x; }
static double gd_void(void) { return 12.5; }

static int c_step_anon(int (*h)(int (Step), int), int x) { return h(g_step, x); }
static int c_step_named(int (*h)(int p(Step), int), int x) { return h(g_step, x); }
static int c_void_dbl(int (*h)(int ((void)), int), int x) { return h(g_void, x); }
static double cd_step_anon(double (*h)(double (Step), int), int x) { return h(gd_step, x); }
static double cd_void_dbl(double (*h)(double ((void)), int), int x) { return h(gd_void, x); }

static double f_dsz(double fn(size_t), float x) { return fn(4) + x; }
static double g_dsz(size_t n) { return (double)n * 2.0; }
static int f_fip(float fn(intptr_t), float x) { return (int)(fn(3) * 10.0f + x * 2.0f); }
static float g_fip(intptr_t n) { return (float)n * 0.5f; }
static int f_dti(double fn(IntTd), float x) { return (int)(fn(5) + x * 2.0f); }
static double g_dti(IntTd n) { return (double)n * 2.0; }
static double c_dsz(double (*h)(double (size_t), float), float x) { return h(g_dsz, x); }
static int c_fip(int (*h)(float (intptr_t), float), float x) { return h(g_fip, x); }
static int c_dti(int (*h)(double ((IntTd)), float), float x) { return h(g_dti, x); }

struct Box {
    int (*m_step)(int (Step), int);
    int (*m_void)(int ((void)), int);
};

int main(void) {
    int (*p1)(int (Step), int) = f_step;
    int (*p2)(int p(Step), int) = f_step;
    int (*p3)(int ((void)), int) = f_void;
    struct Box b;
    b.m_step = f_step;
    b.m_void = f_void;
    printf("%d %d %d %d %d %d %d %d %.1f %.1f %.1f %d %d\n",
        c_step_anon(f_step, 21),
        c_step_named(f_step, 21),
        c_void_dbl(f_void, 12),
        p1(g_step, 21),
        p2(g_step, 21),
        p3(g_void, 12),
        b.m_step(g_step, 21),
        b.m_void(g_void, 12),
        cd_step_anon(fd_step, 10),
        cd_void_dbl(fd_void, 10),
        c_dsz(f_dsz, 2.5f),
        c_fip(f_fip, 2.5f),
        c_dti(f_dti, 2.5f));
    return 0;
}
