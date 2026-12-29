/* ms_struct in a union with an unnamed bit-field.  GCC aligns the union to the type of that field, and a field of width
 * zero does not count.  The Microsoft compiler, the layout of Windows, does neither: no bit-field aligns a union, and one
 * of width zero after another bit-field adds its unit to the size (cl run 52427308560).  Clang aligns no union for its
 * bit-fields there, so macOS keeps its own layout, as does Linux AArch64, which has no ms_struct. */
#ifdef __clang__
#pragma clang diagnostic ignored "-Wbitfield-constant-conversion"
#endif
#include <stdio.h>
#include <stddef.h>

#ifdef __APPLE__
#define MS
#else
#define MS __attribute__((ms_struct))
#endif

union MS A { unsigned short f : 13; int : 12; };
union MS B { signed char f : 2; int : 7; char c; };
union MS C { int f : 3; unsigned long long : 5; };
union MS D { char f : 4; unsigned long long : 0; };
union MS E { short f : 10; int : 0; };

#define ROW(T) do { \
    struct { char c; union T u; char d; } r = {1, {3}, 2}; \
    static union T a[3] = {{1}, {2}, {3}}; \
    printf("%s %d %d: %d %d %d, %d %d\n", #T, (int)sizeof(union T), (int)_Alignof(union T), \
           (int)((char *)&r.u - (char *)&r), (int)(&r.d - (char *)&r), (int)sizeof r, r.u.f, a[2].f); \
} while (0)

int main(void) {
    ROW(A); ROW(B); ROW(C); ROW(D); ROW(E);
    return 0;
}
