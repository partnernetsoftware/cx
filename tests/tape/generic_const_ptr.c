#include <stdio.h>

struct Box { int v; };
typedef const int *cip_t;
typedef int *ip_t;

static int g_val = 42;
static struct Box g_box = { 7 };

const int *f_cint(void);
const int *f_cint(void) { return &g_val; }
int *f_int(void) { return &g_val; }
static const char *f_cchar(void) { return "ok"; }
const struct Box *f_cbox(void) { return &g_box; }
cip_t f_cip(void) { return &g_val; }
const ip_t f_const_ip(void) { return &g_val; }
const int f_cscalar(void) { return 9; }
typedef double Real(double);
static double twice(double x) { return x * 2; }
static Real *f_real(void) { return twice; }
volatile int *f_vint(void) { return &g_val; }
const volatile char *f_cvchar(void) { return 0; }
typedef struct Box Box_t;
union Word { int i; float f; };
struct Box volatile *f_boxv(void) { return &g_box; }
struct Box const *f_boxc(void) { return &g_box; }
Box_t volatile *f_boxtv(void) { return &g_box; }
union Word volatile *f_wordv(void) { return 0; }
const struct Box f_vbox(void);
const struct Box f_vbox(void) { return g_box; }
struct Box const f_vboxc(void) { return g_box; }
typedef const char *str_t;
const str_t f_str(void) { return "abc"; }
volatile int f_vscalar(void) { return 3; }
struct Box *const f_boxp(void) { return &g_box; }

int main(void) {
    int cases = 0;

    /* 1. const int * function return */
    if (_Generic(f_cint(), const int *: 1, int *: 2, default: 3) != 1) return 1;
    cases++;

    /* 2. non-const int * function return */
    if (_Generic(f_int(), const int *: 1, int *: 2, default: 3) != 2) return 2;
    cases++;

    /* 3. static const char * function return */
    if (_Generic(f_cchar(), const char *: 1, char *: 2, default: 3) != 1) return 3;
    cases++;

    /* 4. const struct Box * function return */
    if (_Generic(f_cbox(), const struct Box *: 1, struct Box *: 2, default: 3) != 1) return 4;
    cases++;

    /* 5. typedef const int * function return */
    if (_Generic(f_cip(), const int *: 1, int *: 2, default: 3) != 1) return 5;
    cases++;

    /* 6. top-level const on pointer typedef (int * const -> int *) */
    if (_Generic(f_const_ip(), const int *: 1, int *: 2, default: 3) != 2) return 6;
    cases++;

    /* 7. function pointer returning const int * */
    const int *(*fp)(void) = f_cint;
    if (_Generic(fp(), const int *: 1, int *: 2, default: 3) != 1) return 7;
    cases++;

    /* 8. const scalar return (top-level const stripped in _Generic) & local const int * */
    const int *lp = &g_val;
    if (_Generic(f_cscalar(), int: 1, default: 2) != 1) return 8;
    if (_Generic(lp, const int *: 1, int *: 2, default: 3) != 1) return 9;
    cases++;

    /* 9. volatile int * function return */
    if (_Generic(f_vint(), int *: 1, volatile int *: 2, default: 3) != 2) return 10;
    cases++;

    /* 10. const volatile char * function return */
    if (_Generic(f_cvchar(), char *: 1, const char *: 2, const volatile char *: 3, default: 4) != 3) return 11;
    cases++;

    /* 11. a qualifier behind the record: struct Box volatile *, typedef and union */
    if (_Generic(f_boxv(), struct Box *: 1, volatile struct Box *: 2, default: 3) != 2) return 12;
    if (_Generic(f_boxc(), struct Box *: 1, const struct Box *: 2, default: 3) != 2) return 13;
    if (_Generic(f_boxtv(), Box_t *: 1, volatile Box_t *: 2, default: 3) != 2) return 14;
    if (_Generic(f_wordv(), union Word *: 1, volatile union Word *: 2, default: 3) != 2) return 15;
    cases++;

    /* 12. a qualified record result by value */
    struct Box b = f_vbox();
    if (b.v != 7 || f_vboxc().v != 7) return 16;
    b = f_vboxc();
    if (b.v != 7) return 17;
    cases++;

    /* 13. a pointer to a typedef'd function type */
    if (_Generic(f_real(), Real *: 1, double *: 2, default: 3) != 1 || f_real()(2) != 4) return 18;
    cases++;

    /* 14. an object declared with the type of a result is not const */
    __typeof__(f_cscalar()) scalar = f_cscalar();
    __typeof__(f_vscalar()) other = f_vscalar();
    __typeof__(f_str()) word = f_str();
    const int (*sp)(void) = f_cscalar;
    __typeof__(sp()) called = sp();
    __typeof__(f_boxp()) place = f_boxp();
    scalar++;
    other++;
    word++;
    called++;
    if (scalar != 10 || other != 4 || *word != 'b' || called != 10) return 19;
    if (place->v != 7) return 20;
    place = 0;
    if (place) return 21;
    cases++;

    printf("TAPE_GENERIC_CONST_PTR PASS cases=%d\n", cases);
    return 0;
}
