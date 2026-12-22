#include <stdio.h>

/* The signedness of a result is that of the return type, whatever the parameters and the arguments are: converted
 * to a floating type, compared with one and in arithmetic, called directly, through a pointer, a typedef, a member
 * and an array. The statements in KEEP keep the functions from being taken for trivial ones. */

static int on = 1;
#define KEEP if (on) { if (on) { } }
static unsigned u = 1;
static unsigned long long ull = 1;
static _Bool b = 1;
static unsigned char uc = 1;
static int i = 1;
static long long ll = 1;
static float f = 1;
static unsigned long long wide(void) { KEEP return 1; }
static double as_double(double d) { return d; }

#define SHOW(CALL) do { \
    double x = CALL; \
    float y; \
    y = CALL; \
    printf(" %g/%g/%g/%d%d%d/%g/%g", x, y, as_double(CALL), CALL < 0.5, CALL < 0, x < 0, CALL * 2.0, CALL / 5 + 0.5); \
} while (0)

static long long s_b(_Bool a) { KEEP return -5; }
static long long s_b2(int z, _Bool a) { KEEP return -5; }
typedef long long (*T_s_b)(_Bool);
static long long (*g_s_b)(_Bool) = s_b;
static struct { int pad; long long (*f)(_Bool); } m_s_b = {0, s_b};
static T_s_b a_s_b[2] = {s_b, s_b};
static void run_s_b(T_s_b cb, long long (*in)(_Bool)) {
    T_s_b t = s_b;
    printf("long long (_Bool):");
    SHOW(s_b(1)); SHOW(s_b2(1, 1)); SHOW(g_s_b(1));
    SHOW(s_b(2u)); SHOW(s_b2(1, 2u)); SHOW(g_s_b(2u));
    SHOW(s_b(3ULL)); SHOW(s_b2(1, 3ULL)); SHOW(g_s_b(3ULL));
    SHOW(s_b(u)); SHOW(s_b2(1, u)); SHOW(g_s_b(u));
    SHOW(s_b(ull)); SHOW(s_b2(1, ull)); SHOW(g_s_b(ull));
    SHOW(s_b(b)); SHOW(s_b2(1, b)); SHOW(g_s_b(b));
    SHOW(s_b(uc)); SHOW(s_b2(1, uc)); SHOW(g_s_b(uc));
    SHOW(s_b(i)); SHOW(s_b2(1, i)); SHOW(g_s_b(i));
    SHOW(s_b(ll)); SHOW(s_b2(1, ll)); SHOW(g_s_b(ll));
    SHOW(s_b(f)); SHOW(s_b2(1, f)); SHOW(g_s_b(f));
    SHOW(s_b((_Bool)1)); SHOW(s_b2(1, (_Bool)1)); SHOW(g_s_b((_Bool)1));
    SHOW(s_b(u > 0)); SHOW(s_b2(1, u > 0)); SHOW(g_s_b(u > 0));
    SHOW(s_b(-1)); SHOW(s_b2(1, -1)); SHOW(g_s_b(-1));
    SHOW(s_b(wide())); SHOW(s_b2(1, wide())); SHOW(g_s_b(wide()));
    SHOW(t(1)); SHOW((*t)(1)); SHOW(m_s_b.f(1)); SHOW(a_s_b[1](1)); SHOW(cb(1)); SHOW(in(1));
    SHOW(t(ull)); SHOW((*t)(ull)); SHOW(m_s_b.f(ull)); SHOW(a_s_b[1](ull)); SHOW(cb(ull)); SHOW(in(ull));
    SHOW(t(b)); SHOW((*t)(b)); SHOW(m_s_b.f(b)); SHOW(a_s_b[1](b)); SHOW(cb(b)); SHOW(in(b));
    SHOW(t(i)); SHOW((*t)(i)); SHOW(m_s_b.f(i)); SHOW(a_s_b[1](i)); SHOW(cb(i)); SHOW(in(i));
    printf("\n");
}

static long long s_ull(unsigned long long a) { KEEP return -5; }
static long long s_ull2(int z, unsigned long long a) { KEEP return -5; }
typedef long long (*T_s_ull)(unsigned long long);
static long long (*g_s_ull)(unsigned long long) = s_ull;
static struct { int pad; long long (*f)(unsigned long long); } m_s_ull = {0, s_ull};
static T_s_ull a_s_ull[2] = {s_ull, s_ull};
static void run_s_ull(T_s_ull cb, long long (*in)(unsigned long long)) {
    T_s_ull t = s_ull;
    printf("long long (unsigned long long):");
    SHOW(s_ull(1)); SHOW(s_ull2(1, 1)); SHOW(g_s_ull(1));
    SHOW(s_ull(2u)); SHOW(s_ull2(1, 2u)); SHOW(g_s_ull(2u));
    SHOW(s_ull(3ULL)); SHOW(s_ull2(1, 3ULL)); SHOW(g_s_ull(3ULL));
    SHOW(s_ull(u)); SHOW(s_ull2(1, u)); SHOW(g_s_ull(u));
    SHOW(s_ull(ull)); SHOW(s_ull2(1, ull)); SHOW(g_s_ull(ull));
    SHOW(s_ull(b)); SHOW(s_ull2(1, b)); SHOW(g_s_ull(b));
    SHOW(s_ull(uc)); SHOW(s_ull2(1, uc)); SHOW(g_s_ull(uc));
    SHOW(s_ull(i)); SHOW(s_ull2(1, i)); SHOW(g_s_ull(i));
    SHOW(s_ull(ll)); SHOW(s_ull2(1, ll)); SHOW(g_s_ull(ll));
    SHOW(s_ull(f)); SHOW(s_ull2(1, f)); SHOW(g_s_ull(f));
    SHOW(s_ull((_Bool)1)); SHOW(s_ull2(1, (_Bool)1)); SHOW(g_s_ull((_Bool)1));
    SHOW(s_ull(u > 0)); SHOW(s_ull2(1, u > 0)); SHOW(g_s_ull(u > 0));
    SHOW(s_ull(-1)); SHOW(s_ull2(1, -1)); SHOW(g_s_ull(-1));
    SHOW(s_ull(wide())); SHOW(s_ull2(1, wide())); SHOW(g_s_ull(wide()));
    SHOW(t(1)); SHOW((*t)(1)); SHOW(m_s_ull.f(1)); SHOW(a_s_ull[1](1)); SHOW(cb(1)); SHOW(in(1));
    SHOW(t(ull)); SHOW((*t)(ull)); SHOW(m_s_ull.f(ull)); SHOW(a_s_ull[1](ull)); SHOW(cb(ull)); SHOW(in(ull));
    SHOW(t(b)); SHOW((*t)(b)); SHOW(m_s_ull.f(b)); SHOW(a_s_ull[1](b)); SHOW(cb(b)); SHOW(in(b));
    SHOW(t(i)); SHOW((*t)(i)); SHOW(m_s_ull.f(i)); SHOW(a_s_ull[1](i)); SHOW(cb(i)); SHOW(in(i));
    printf("\n");
}

static long long s_u(unsigned a) { KEEP return -5; }
static long long s_u2(int z, unsigned a) { KEEP return -5; }
typedef long long (*T_s_u)(unsigned);
static long long (*g_s_u)(unsigned) = s_u;
static struct { int pad; long long (*f)(unsigned); } m_s_u = {0, s_u};
static T_s_u a_s_u[2] = {s_u, s_u};
static void run_s_u(T_s_u cb, long long (*in)(unsigned)) {
    T_s_u t = s_u;
    printf("long long (unsigned):");
    SHOW(s_u(1)); SHOW(s_u2(1, 1)); SHOW(g_s_u(1));
    SHOW(s_u(2u)); SHOW(s_u2(1, 2u)); SHOW(g_s_u(2u));
    SHOW(s_u(3ULL)); SHOW(s_u2(1, 3ULL)); SHOW(g_s_u(3ULL));
    SHOW(s_u(u)); SHOW(s_u2(1, u)); SHOW(g_s_u(u));
    SHOW(s_u(ull)); SHOW(s_u2(1, ull)); SHOW(g_s_u(ull));
    SHOW(s_u(b)); SHOW(s_u2(1, b)); SHOW(g_s_u(b));
    SHOW(s_u(uc)); SHOW(s_u2(1, uc)); SHOW(g_s_u(uc));
    SHOW(s_u(i)); SHOW(s_u2(1, i)); SHOW(g_s_u(i));
    SHOW(s_u(ll)); SHOW(s_u2(1, ll)); SHOW(g_s_u(ll));
    SHOW(s_u(f)); SHOW(s_u2(1, f)); SHOW(g_s_u(f));
    SHOW(s_u((_Bool)1)); SHOW(s_u2(1, (_Bool)1)); SHOW(g_s_u((_Bool)1));
    SHOW(s_u(u > 0)); SHOW(s_u2(1, u > 0)); SHOW(g_s_u(u > 0));
    SHOW(s_u(-1)); SHOW(s_u2(1, -1)); SHOW(g_s_u(-1));
    SHOW(s_u(wide())); SHOW(s_u2(1, wide())); SHOW(g_s_u(wide()));
    SHOW(t(1)); SHOW((*t)(1)); SHOW(m_s_u.f(1)); SHOW(a_s_u[1](1)); SHOW(cb(1)); SHOW(in(1));
    SHOW(t(ull)); SHOW((*t)(ull)); SHOW(m_s_u.f(ull)); SHOW(a_s_u[1](ull)); SHOW(cb(ull)); SHOW(in(ull));
    SHOW(t(b)); SHOW((*t)(b)); SHOW(m_s_u.f(b)); SHOW(a_s_u[1](b)); SHOW(cb(b)); SHOW(in(b));
    SHOW(t(i)); SHOW((*t)(i)); SHOW(m_s_u.f(i)); SHOW(a_s_u[1](i)); SHOW(cb(i)); SHOW(in(i));
    printf("\n");
}

static long long s_i(int a) { KEEP return -5; }
static long long s_i2(int z, int a) { KEEP return -5; }
typedef long long (*T_s_i)(int);
static long long (*g_s_i)(int) = s_i;
static struct { int pad; long long (*f)(int); } m_s_i = {0, s_i};
static T_s_i a_s_i[2] = {s_i, s_i};
static void run_s_i(T_s_i cb, long long (*in)(int)) {
    T_s_i t = s_i;
    printf("long long (int):");
    SHOW(s_i(1)); SHOW(s_i2(1, 1)); SHOW(g_s_i(1));
    SHOW(s_i(2u)); SHOW(s_i2(1, 2u)); SHOW(g_s_i(2u));
    SHOW(s_i(3ULL)); SHOW(s_i2(1, 3ULL)); SHOW(g_s_i(3ULL));
    SHOW(s_i(u)); SHOW(s_i2(1, u)); SHOW(g_s_i(u));
    SHOW(s_i(ull)); SHOW(s_i2(1, ull)); SHOW(g_s_i(ull));
    SHOW(s_i(b)); SHOW(s_i2(1, b)); SHOW(g_s_i(b));
    SHOW(s_i(uc)); SHOW(s_i2(1, uc)); SHOW(g_s_i(uc));
    SHOW(s_i(i)); SHOW(s_i2(1, i)); SHOW(g_s_i(i));
    SHOW(s_i(ll)); SHOW(s_i2(1, ll)); SHOW(g_s_i(ll));
    SHOW(s_i(f)); SHOW(s_i2(1, f)); SHOW(g_s_i(f));
    SHOW(s_i((_Bool)1)); SHOW(s_i2(1, (_Bool)1)); SHOW(g_s_i((_Bool)1));
    SHOW(s_i(u > 0)); SHOW(s_i2(1, u > 0)); SHOW(g_s_i(u > 0));
    SHOW(s_i(-1)); SHOW(s_i2(1, -1)); SHOW(g_s_i(-1));
    SHOW(s_i(wide())); SHOW(s_i2(1, wide())); SHOW(g_s_i(wide()));
    SHOW(t(1)); SHOW((*t)(1)); SHOW(m_s_i.f(1)); SHOW(a_s_i[1](1)); SHOW(cb(1)); SHOW(in(1));
    SHOW(t(ull)); SHOW((*t)(ull)); SHOW(m_s_i.f(ull)); SHOW(a_s_i[1](ull)); SHOW(cb(ull)); SHOW(in(ull));
    SHOW(t(b)); SHOW((*t)(b)); SHOW(m_s_i.f(b)); SHOW(a_s_i[1](b)); SHOW(cb(b)); SHOW(in(b));
    SHOW(t(i)); SHOW((*t)(i)); SHOW(m_s_i.f(i)); SHOW(a_s_i[1](i)); SHOW(cb(i)); SHOW(in(i));
    printf("\n");
}

static long long s_sc(signed char a) { KEEP return -5; }
static long long s_sc2(int z, signed char a) { KEEP return -5; }
typedef long long (*T_s_sc)(signed char);
static long long (*g_s_sc)(signed char) = s_sc;
static struct { int pad; long long (*f)(signed char); } m_s_sc = {0, s_sc};
static T_s_sc a_s_sc[2] = {s_sc, s_sc};
static void run_s_sc(T_s_sc cb, long long (*in)(signed char)) {
    T_s_sc t = s_sc;
    printf("long long (signed char):");
    SHOW(s_sc(1)); SHOW(s_sc2(1, 1)); SHOW(g_s_sc(1));
    SHOW(s_sc(2u)); SHOW(s_sc2(1, 2u)); SHOW(g_s_sc(2u));
    SHOW(s_sc(3ULL)); SHOW(s_sc2(1, 3ULL)); SHOW(g_s_sc(3ULL));
    SHOW(s_sc(u)); SHOW(s_sc2(1, u)); SHOW(g_s_sc(u));
    SHOW(s_sc(ull)); SHOW(s_sc2(1, ull)); SHOW(g_s_sc(ull));
    SHOW(s_sc(b)); SHOW(s_sc2(1, b)); SHOW(g_s_sc(b));
    SHOW(s_sc(uc)); SHOW(s_sc2(1, uc)); SHOW(g_s_sc(uc));
    SHOW(s_sc(i)); SHOW(s_sc2(1, i)); SHOW(g_s_sc(i));
    SHOW(s_sc(ll)); SHOW(s_sc2(1, ll)); SHOW(g_s_sc(ll));
    SHOW(s_sc(f)); SHOW(s_sc2(1, f)); SHOW(g_s_sc(f));
    SHOW(s_sc((_Bool)1)); SHOW(s_sc2(1, (_Bool)1)); SHOW(g_s_sc((_Bool)1));
    SHOW(s_sc(u > 0)); SHOW(s_sc2(1, u > 0)); SHOW(g_s_sc(u > 0));
    SHOW(s_sc(-1)); SHOW(s_sc2(1, -1)); SHOW(g_s_sc(-1));
    SHOW(s_sc(wide())); SHOW(s_sc2(1, wide())); SHOW(g_s_sc(wide()));
    SHOW(t(1)); SHOW((*t)(1)); SHOW(m_s_sc.f(1)); SHOW(a_s_sc[1](1)); SHOW(cb(1)); SHOW(in(1));
    SHOW(t(ull)); SHOW((*t)(ull)); SHOW(m_s_sc.f(ull)); SHOW(a_s_sc[1](ull)); SHOW(cb(ull)); SHOW(in(ull));
    SHOW(t(b)); SHOW((*t)(b)); SHOW(m_s_sc.f(b)); SHOW(a_s_sc[1](b)); SHOW(cb(b)); SHOW(in(b));
    SHOW(t(i)); SHOW((*t)(i)); SHOW(m_s_sc.f(i)); SHOW(a_s_sc[1](i)); SHOW(cb(i)); SHOW(in(i));
    printf("\n");
}

static long long s_d(double a) { KEEP return -5; }
static long long s_d2(int z, double a) { KEEP return -5; }
typedef long long (*T_s_d)(double);
static long long (*g_s_d)(double) = s_d;
static struct { int pad; long long (*f)(double); } m_s_d = {0, s_d};
static T_s_d a_s_d[2] = {s_d, s_d};
static void run_s_d(T_s_d cb, long long (*in)(double)) {
    T_s_d t = s_d;
    printf("long long (double):");
    SHOW(s_d(1)); SHOW(s_d2(1, 1)); SHOW(g_s_d(1));
    SHOW(s_d(2u)); SHOW(s_d2(1, 2u)); SHOW(g_s_d(2u));
    SHOW(s_d(3ULL)); SHOW(s_d2(1, 3ULL)); SHOW(g_s_d(3ULL));
    SHOW(s_d(u)); SHOW(s_d2(1, u)); SHOW(g_s_d(u));
    SHOW(s_d(ull)); SHOW(s_d2(1, ull)); SHOW(g_s_d(ull));
    SHOW(s_d(b)); SHOW(s_d2(1, b)); SHOW(g_s_d(b));
    SHOW(s_d(uc)); SHOW(s_d2(1, uc)); SHOW(g_s_d(uc));
    SHOW(s_d(i)); SHOW(s_d2(1, i)); SHOW(g_s_d(i));
    SHOW(s_d(ll)); SHOW(s_d2(1, ll)); SHOW(g_s_d(ll));
    SHOW(s_d(f)); SHOW(s_d2(1, f)); SHOW(g_s_d(f));
    SHOW(s_d((_Bool)1)); SHOW(s_d2(1, (_Bool)1)); SHOW(g_s_d((_Bool)1));
    SHOW(s_d(u > 0)); SHOW(s_d2(1, u > 0)); SHOW(g_s_d(u > 0));
    SHOW(s_d(-1)); SHOW(s_d2(1, -1)); SHOW(g_s_d(-1));
    SHOW(s_d(wide())); SHOW(s_d2(1, wide())); SHOW(g_s_d(wide()));
    SHOW(t(1)); SHOW((*t)(1)); SHOW(m_s_d.f(1)); SHOW(a_s_d[1](1)); SHOW(cb(1)); SHOW(in(1));
    SHOW(t(ull)); SHOW((*t)(ull)); SHOW(m_s_d.f(ull)); SHOW(a_s_d[1](ull)); SHOW(cb(ull)); SHOW(in(ull));
    SHOW(t(b)); SHOW((*t)(b)); SHOW(m_s_d.f(b)); SHOW(a_s_d[1](b)); SHOW(cb(b)); SHOW(in(b));
    SHOW(t(i)); SHOW((*t)(i)); SHOW(m_s_d.f(i)); SHOW(a_s_d[1](i)); SHOW(cb(i)); SHOW(in(i));
    printf("\n");
}

static unsigned long long n_b(_Bool a) { KEEP return -5; }
static unsigned long long n_b2(int z, _Bool a) { KEEP return -5; }
typedef unsigned long long (*T_n_b)(_Bool);
static unsigned long long (*g_n_b)(_Bool) = n_b;
static struct { int pad; unsigned long long (*f)(_Bool); } m_n_b = {0, n_b};
static T_n_b a_n_b[2] = {n_b, n_b};
static void run_n_b(T_n_b cb, unsigned long long (*in)(_Bool)) {
    T_n_b t = n_b;
    printf("unsigned long long (_Bool):");
    SHOW(n_b(1)); SHOW(n_b2(1, 1)); SHOW(g_n_b(1));
    SHOW(n_b(2u)); SHOW(n_b2(1, 2u)); SHOW(g_n_b(2u));
    SHOW(n_b(3ULL)); SHOW(n_b2(1, 3ULL)); SHOW(g_n_b(3ULL));
    SHOW(n_b(u)); SHOW(n_b2(1, u)); SHOW(g_n_b(u));
    SHOW(n_b(ull)); SHOW(n_b2(1, ull)); SHOW(g_n_b(ull));
    SHOW(n_b(b)); SHOW(n_b2(1, b)); SHOW(g_n_b(b));
    SHOW(n_b(uc)); SHOW(n_b2(1, uc)); SHOW(g_n_b(uc));
    SHOW(n_b(i)); SHOW(n_b2(1, i)); SHOW(g_n_b(i));
    SHOW(n_b(ll)); SHOW(n_b2(1, ll)); SHOW(g_n_b(ll));
    SHOW(n_b(f)); SHOW(n_b2(1, f)); SHOW(g_n_b(f));
    SHOW(n_b((_Bool)1)); SHOW(n_b2(1, (_Bool)1)); SHOW(g_n_b((_Bool)1));
    SHOW(n_b(u > 0)); SHOW(n_b2(1, u > 0)); SHOW(g_n_b(u > 0));
    SHOW(n_b(-1)); SHOW(n_b2(1, -1)); SHOW(g_n_b(-1));
    SHOW(n_b(wide())); SHOW(n_b2(1, wide())); SHOW(g_n_b(wide()));
    SHOW(t(1)); SHOW((*t)(1)); SHOW(m_n_b.f(1)); SHOW(a_n_b[1](1)); SHOW(cb(1)); SHOW(in(1));
    SHOW(t(ull)); SHOW((*t)(ull)); SHOW(m_n_b.f(ull)); SHOW(a_n_b[1](ull)); SHOW(cb(ull)); SHOW(in(ull));
    SHOW(t(b)); SHOW((*t)(b)); SHOW(m_n_b.f(b)); SHOW(a_n_b[1](b)); SHOW(cb(b)); SHOW(in(b));
    SHOW(t(i)); SHOW((*t)(i)); SHOW(m_n_b.f(i)); SHOW(a_n_b[1](i)); SHOW(cb(i)); SHOW(in(i));
    printf("\n");
}

static unsigned long long n_ull(unsigned long long a) { KEEP return -5; }
static unsigned long long n_ull2(int z, unsigned long long a) { KEEP return -5; }
typedef unsigned long long (*T_n_ull)(unsigned long long);
static unsigned long long (*g_n_ull)(unsigned long long) = n_ull;
static struct { int pad; unsigned long long (*f)(unsigned long long); } m_n_ull = {0, n_ull};
static T_n_ull a_n_ull[2] = {n_ull, n_ull};
static void run_n_ull(T_n_ull cb, unsigned long long (*in)(unsigned long long)) {
    T_n_ull t = n_ull;
    printf("unsigned long long (unsigned long long):");
    SHOW(n_ull(1)); SHOW(n_ull2(1, 1)); SHOW(g_n_ull(1));
    SHOW(n_ull(2u)); SHOW(n_ull2(1, 2u)); SHOW(g_n_ull(2u));
    SHOW(n_ull(3ULL)); SHOW(n_ull2(1, 3ULL)); SHOW(g_n_ull(3ULL));
    SHOW(n_ull(u)); SHOW(n_ull2(1, u)); SHOW(g_n_ull(u));
    SHOW(n_ull(ull)); SHOW(n_ull2(1, ull)); SHOW(g_n_ull(ull));
    SHOW(n_ull(b)); SHOW(n_ull2(1, b)); SHOW(g_n_ull(b));
    SHOW(n_ull(uc)); SHOW(n_ull2(1, uc)); SHOW(g_n_ull(uc));
    SHOW(n_ull(i)); SHOW(n_ull2(1, i)); SHOW(g_n_ull(i));
    SHOW(n_ull(ll)); SHOW(n_ull2(1, ll)); SHOW(g_n_ull(ll));
    SHOW(n_ull(f)); SHOW(n_ull2(1, f)); SHOW(g_n_ull(f));
    SHOW(n_ull((_Bool)1)); SHOW(n_ull2(1, (_Bool)1)); SHOW(g_n_ull((_Bool)1));
    SHOW(n_ull(u > 0)); SHOW(n_ull2(1, u > 0)); SHOW(g_n_ull(u > 0));
    SHOW(n_ull(-1)); SHOW(n_ull2(1, -1)); SHOW(g_n_ull(-1));
    SHOW(n_ull(wide())); SHOW(n_ull2(1, wide())); SHOW(g_n_ull(wide()));
    SHOW(t(1)); SHOW((*t)(1)); SHOW(m_n_ull.f(1)); SHOW(a_n_ull[1](1)); SHOW(cb(1)); SHOW(in(1));
    SHOW(t(ull)); SHOW((*t)(ull)); SHOW(m_n_ull.f(ull)); SHOW(a_n_ull[1](ull)); SHOW(cb(ull)); SHOW(in(ull));
    SHOW(t(b)); SHOW((*t)(b)); SHOW(m_n_ull.f(b)); SHOW(a_n_ull[1](b)); SHOW(cb(b)); SHOW(in(b));
    SHOW(t(i)); SHOW((*t)(i)); SHOW(m_n_ull.f(i)); SHOW(a_n_ull[1](i)); SHOW(cb(i)); SHOW(in(i));
    printf("\n");
}

static unsigned long long n_u(unsigned a) { KEEP return -5; }
static unsigned long long n_u2(int z, unsigned a) { KEEP return -5; }
typedef unsigned long long (*T_n_u)(unsigned);
static unsigned long long (*g_n_u)(unsigned) = n_u;
static struct { int pad; unsigned long long (*f)(unsigned); } m_n_u = {0, n_u};
static T_n_u a_n_u[2] = {n_u, n_u};
static void run_n_u(T_n_u cb, unsigned long long (*in)(unsigned)) {
    T_n_u t = n_u;
    printf("unsigned long long (unsigned):");
    SHOW(n_u(1)); SHOW(n_u2(1, 1)); SHOW(g_n_u(1));
    SHOW(n_u(2u)); SHOW(n_u2(1, 2u)); SHOW(g_n_u(2u));
    SHOW(n_u(3ULL)); SHOW(n_u2(1, 3ULL)); SHOW(g_n_u(3ULL));
    SHOW(n_u(u)); SHOW(n_u2(1, u)); SHOW(g_n_u(u));
    SHOW(n_u(ull)); SHOW(n_u2(1, ull)); SHOW(g_n_u(ull));
    SHOW(n_u(b)); SHOW(n_u2(1, b)); SHOW(g_n_u(b));
    SHOW(n_u(uc)); SHOW(n_u2(1, uc)); SHOW(g_n_u(uc));
    SHOW(n_u(i)); SHOW(n_u2(1, i)); SHOW(g_n_u(i));
    SHOW(n_u(ll)); SHOW(n_u2(1, ll)); SHOW(g_n_u(ll));
    SHOW(n_u(f)); SHOW(n_u2(1, f)); SHOW(g_n_u(f));
    SHOW(n_u((_Bool)1)); SHOW(n_u2(1, (_Bool)1)); SHOW(g_n_u((_Bool)1));
    SHOW(n_u(u > 0)); SHOW(n_u2(1, u > 0)); SHOW(g_n_u(u > 0));
    SHOW(n_u(-1)); SHOW(n_u2(1, -1)); SHOW(g_n_u(-1));
    SHOW(n_u(wide())); SHOW(n_u2(1, wide())); SHOW(g_n_u(wide()));
    SHOW(t(1)); SHOW((*t)(1)); SHOW(m_n_u.f(1)); SHOW(a_n_u[1](1)); SHOW(cb(1)); SHOW(in(1));
    SHOW(t(ull)); SHOW((*t)(ull)); SHOW(m_n_u.f(ull)); SHOW(a_n_u[1](ull)); SHOW(cb(ull)); SHOW(in(ull));
    SHOW(t(b)); SHOW((*t)(b)); SHOW(m_n_u.f(b)); SHOW(a_n_u[1](b)); SHOW(cb(b)); SHOW(in(b));
    SHOW(t(i)); SHOW((*t)(i)); SHOW(m_n_u.f(i)); SHOW(a_n_u[1](i)); SHOW(cb(i)); SHOW(in(i));
    printf("\n");
}

static unsigned long long n_i(int a) { KEEP return -5; }
static unsigned long long n_i2(int z, int a) { KEEP return -5; }
typedef unsigned long long (*T_n_i)(int);
static unsigned long long (*g_n_i)(int) = n_i;
static struct { int pad; unsigned long long (*f)(int); } m_n_i = {0, n_i};
static T_n_i a_n_i[2] = {n_i, n_i};
static void run_n_i(T_n_i cb, unsigned long long (*in)(int)) {
    T_n_i t = n_i;
    printf("unsigned long long (int):");
    SHOW(n_i(1)); SHOW(n_i2(1, 1)); SHOW(g_n_i(1));
    SHOW(n_i(2u)); SHOW(n_i2(1, 2u)); SHOW(g_n_i(2u));
    SHOW(n_i(3ULL)); SHOW(n_i2(1, 3ULL)); SHOW(g_n_i(3ULL));
    SHOW(n_i(u)); SHOW(n_i2(1, u)); SHOW(g_n_i(u));
    SHOW(n_i(ull)); SHOW(n_i2(1, ull)); SHOW(g_n_i(ull));
    SHOW(n_i(b)); SHOW(n_i2(1, b)); SHOW(g_n_i(b));
    SHOW(n_i(uc)); SHOW(n_i2(1, uc)); SHOW(g_n_i(uc));
    SHOW(n_i(i)); SHOW(n_i2(1, i)); SHOW(g_n_i(i));
    SHOW(n_i(ll)); SHOW(n_i2(1, ll)); SHOW(g_n_i(ll));
    SHOW(n_i(f)); SHOW(n_i2(1, f)); SHOW(g_n_i(f));
    SHOW(n_i((_Bool)1)); SHOW(n_i2(1, (_Bool)1)); SHOW(g_n_i((_Bool)1));
    SHOW(n_i(u > 0)); SHOW(n_i2(1, u > 0)); SHOW(g_n_i(u > 0));
    SHOW(n_i(-1)); SHOW(n_i2(1, -1)); SHOW(g_n_i(-1));
    SHOW(n_i(wide())); SHOW(n_i2(1, wide())); SHOW(g_n_i(wide()));
    SHOW(t(1)); SHOW((*t)(1)); SHOW(m_n_i.f(1)); SHOW(a_n_i[1](1)); SHOW(cb(1)); SHOW(in(1));
    SHOW(t(ull)); SHOW((*t)(ull)); SHOW(m_n_i.f(ull)); SHOW(a_n_i[1](ull)); SHOW(cb(ull)); SHOW(in(ull));
    SHOW(t(b)); SHOW((*t)(b)); SHOW(m_n_i.f(b)); SHOW(a_n_i[1](b)); SHOW(cb(b)); SHOW(in(b));
    SHOW(t(i)); SHOW((*t)(i)); SHOW(m_n_i.f(i)); SHOW(a_n_i[1](i)); SHOW(cb(i)); SHOW(in(i));
    printf("\n");
}

static unsigned long long n_sc(signed char a) { KEEP return -5; }
static unsigned long long n_sc2(int z, signed char a) { KEEP return -5; }
typedef unsigned long long (*T_n_sc)(signed char);
static unsigned long long (*g_n_sc)(signed char) = n_sc;
static struct { int pad; unsigned long long (*f)(signed char); } m_n_sc = {0, n_sc};
static T_n_sc a_n_sc[2] = {n_sc, n_sc};
static void run_n_sc(T_n_sc cb, unsigned long long (*in)(signed char)) {
    T_n_sc t = n_sc;
    printf("unsigned long long (signed char):");
    SHOW(n_sc(1)); SHOW(n_sc2(1, 1)); SHOW(g_n_sc(1));
    SHOW(n_sc(2u)); SHOW(n_sc2(1, 2u)); SHOW(g_n_sc(2u));
    SHOW(n_sc(3ULL)); SHOW(n_sc2(1, 3ULL)); SHOW(g_n_sc(3ULL));
    SHOW(n_sc(u)); SHOW(n_sc2(1, u)); SHOW(g_n_sc(u));
    SHOW(n_sc(ull)); SHOW(n_sc2(1, ull)); SHOW(g_n_sc(ull));
    SHOW(n_sc(b)); SHOW(n_sc2(1, b)); SHOW(g_n_sc(b));
    SHOW(n_sc(uc)); SHOW(n_sc2(1, uc)); SHOW(g_n_sc(uc));
    SHOW(n_sc(i)); SHOW(n_sc2(1, i)); SHOW(g_n_sc(i));
    SHOW(n_sc(ll)); SHOW(n_sc2(1, ll)); SHOW(g_n_sc(ll));
    SHOW(n_sc(f)); SHOW(n_sc2(1, f)); SHOW(g_n_sc(f));
    SHOW(n_sc((_Bool)1)); SHOW(n_sc2(1, (_Bool)1)); SHOW(g_n_sc((_Bool)1));
    SHOW(n_sc(u > 0)); SHOW(n_sc2(1, u > 0)); SHOW(g_n_sc(u > 0));
    SHOW(n_sc(-1)); SHOW(n_sc2(1, -1)); SHOW(g_n_sc(-1));
    SHOW(n_sc(wide())); SHOW(n_sc2(1, wide())); SHOW(g_n_sc(wide()));
    SHOW(t(1)); SHOW((*t)(1)); SHOW(m_n_sc.f(1)); SHOW(a_n_sc[1](1)); SHOW(cb(1)); SHOW(in(1));
    SHOW(t(ull)); SHOW((*t)(ull)); SHOW(m_n_sc.f(ull)); SHOW(a_n_sc[1](ull)); SHOW(cb(ull)); SHOW(in(ull));
    SHOW(t(b)); SHOW((*t)(b)); SHOW(m_n_sc.f(b)); SHOW(a_n_sc[1](b)); SHOW(cb(b)); SHOW(in(b));
    SHOW(t(i)); SHOW((*t)(i)); SHOW(m_n_sc.f(i)); SHOW(a_n_sc[1](i)); SHOW(cb(i)); SHOW(in(i));
    printf("\n");
}

static unsigned long long n_d(double a) { KEEP return -5; }
static unsigned long long n_d2(int z, double a) { KEEP return -5; }
typedef unsigned long long (*T_n_d)(double);
static unsigned long long (*g_n_d)(double) = n_d;
static struct { int pad; unsigned long long (*f)(double); } m_n_d = {0, n_d};
static T_n_d a_n_d[2] = {n_d, n_d};
static void run_n_d(T_n_d cb, unsigned long long (*in)(double)) {
    T_n_d t = n_d;
    printf("unsigned long long (double):");
    SHOW(n_d(1)); SHOW(n_d2(1, 1)); SHOW(g_n_d(1));
    SHOW(n_d(2u)); SHOW(n_d2(1, 2u)); SHOW(g_n_d(2u));
    SHOW(n_d(3ULL)); SHOW(n_d2(1, 3ULL)); SHOW(g_n_d(3ULL));
    SHOW(n_d(u)); SHOW(n_d2(1, u)); SHOW(g_n_d(u));
    SHOW(n_d(ull)); SHOW(n_d2(1, ull)); SHOW(g_n_d(ull));
    SHOW(n_d(b)); SHOW(n_d2(1, b)); SHOW(g_n_d(b));
    SHOW(n_d(uc)); SHOW(n_d2(1, uc)); SHOW(g_n_d(uc));
    SHOW(n_d(i)); SHOW(n_d2(1, i)); SHOW(g_n_d(i));
    SHOW(n_d(ll)); SHOW(n_d2(1, ll)); SHOW(g_n_d(ll));
    SHOW(n_d(f)); SHOW(n_d2(1, f)); SHOW(g_n_d(f));
    SHOW(n_d((_Bool)1)); SHOW(n_d2(1, (_Bool)1)); SHOW(g_n_d((_Bool)1));
    SHOW(n_d(u > 0)); SHOW(n_d2(1, u > 0)); SHOW(g_n_d(u > 0));
    SHOW(n_d(-1)); SHOW(n_d2(1, -1)); SHOW(g_n_d(-1));
    SHOW(n_d(wide())); SHOW(n_d2(1, wide())); SHOW(g_n_d(wide()));
    SHOW(t(1)); SHOW((*t)(1)); SHOW(m_n_d.f(1)); SHOW(a_n_d[1](1)); SHOW(cb(1)); SHOW(in(1));
    SHOW(t(ull)); SHOW((*t)(ull)); SHOW(m_n_d.f(ull)); SHOW(a_n_d[1](ull)); SHOW(cb(ull)); SHOW(in(ull));
    SHOW(t(b)); SHOW((*t)(b)); SHOW(m_n_d.f(b)); SHOW(a_n_d[1](b)); SHOW(cb(b)); SHOW(in(b));
    SHOW(t(i)); SHOW((*t)(i)); SHOW(m_n_d.f(i)); SHOW(a_n_d[1](i)); SHOW(cb(i)); SHOW(in(i));
    printf("\n");
}

int main(void) {
    run_s_b(s_b, s_b);
    run_s_ull(s_ull, s_ull);
    run_s_u(s_u, s_u);
    run_s_i(s_i, s_i);
    run_s_sc(s_sc, s_sc);
    run_s_d(s_d, s_d);
    run_n_b(n_b, n_b);
    run_n_ull(n_ull, n_ull);
    run_n_u(n_u, n_u);
    run_n_i(n_i, n_i);
    run_n_sc(n_sc, n_sc);
    run_n_d(n_d, n_d);
    return 0;
}
