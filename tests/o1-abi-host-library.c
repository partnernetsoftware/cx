/* Built only by the native reference compiler, never by CX. */
#ifdef _WIN32
#define O1_EXPORT __declspec(dllexport)
#else
#define O1_EXPORT
#endif

typedef double (*Probe)(int, double, float, int, double, int, double);

O1_EXPORT double o1_host_callee(int a, double b, float c, int d,
                                double e, int f, double g) {
    if (a != -3 || b != 4.5 || c != -5.25f || d != 6 ||
        e != 7.5 || f != -8 || g != 9.25) return -1.0;
    return 18.25;
}

O1_EXPORT double o1_host_callback(Probe cb) {
    return cb(-13, 14.5, -15.25f, 16, 17.5, -18, 19.25);
}

#include <stdarg.h>
#include <stdlib.h>

/* A variadic host function called through an unannotated pointer: alternating int and double, so the
   doubles must arrive mirrored in the integer registers. */
O1_EXPORT double o1_host_vsum(int n, ...) {
    va_list ap;
    double s = 0;
    va_start(ap, n);
    for (int i = 0; i < n; i++) s += (i & 1) ? va_arg(ap, double) : (double)va_arg(ap, int);
    va_end(ap);
    return s;
}

/* The host CRT qsort with a CX comparator; 1 when the nine records come out in (key, id) order. */
struct O1Rec { int key, id; };
typedef int (*O1Cmp)(const void *, const void *);
O1_EXPORT int o1_host_qsort(O1Cmp cmp) {
    struct O1Rec r[9] = {{3, 0}, {1, 1}, {3, 2}, {2, 3}, {1, 4}, {9, 5}, {2, 6}, {0, 7}, {3, 8}};
    static const int want[9] = {7, 1, 4, 3, 6, 0, 2, 8, 5};
    qsort(r, 9, sizeof r[0], cmp);
    for (int i = 0; i < 9; i++)
        if (r[i].id != want[i]) return 0;
    return 1;
}

/* A CX function pointer handed to the host and back unchanged. */
O1_EXPORT Probe o1_host_echo(Probe p) { return p; }

/* Floating results read through pointers whose shape once lost the signature (fr). */
O1_EXPORT double o1_host_d0(void) { return 3.75; }
O1_EXPORT float o1_host_f0(void) { return 1.25f; }
