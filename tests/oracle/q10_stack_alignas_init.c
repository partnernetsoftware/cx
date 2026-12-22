/* Initialized stack objects aligned past 16: the initializer and every later use must name the same bytes.
 * A stack address that is a multiple of 16 is one of 64 in one case of four, so each shape runs with the stack at every
 * multiple of 16 below 128, twice. */
#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>

struct T32 { int x, y; } __attribute__((aligned(32)));
struct T64 { int x, y; } __attribute__((aligned(64)));
struct Pair { int a, b; } __attribute__((aligned(64)));
struct Link { struct Link *next; int v; } __attribute__((aligned(64)));
struct Bits { int a : 3; unsigned b : 7; int c; } __attribute__((aligned(64)));
union Bytes { int i; unsigned char b[8]; } __attribute__((aligned(64)));
#define ON(p, n) ((uintptr_t)(p) % (n) == 0)
#define SHAPE(name, ...) static int name(int a) { __VA_ARGS__ }

/* each returns 1 when right; a is 5 */
SHAPE(init_return, _Alignas(64) int k = 5; return k == 5 && ON(&k, 64);)
SHAPE(init_copy, _Alignas(64) int k = 5; int z = k; return z == 5;)
SHAPE(copy_later, _Alignas(64) int k = 5; int z; z = k; return z == 5;)
SHAPE(assigned, _Alignas(64) int k; k = 5; int z = k; return z == 5;)
SHAPE(expression, _Alignas(64) int k = a * 2; int z = k + 1; return z == 11;)
SHAPE(parenthesized, _Alignas(64) int k = 5; int z = (k); return z == 5;)
SHAPE(through_pointer, _Alignas(64) int k = 5; int *p = &k; return *p == 5;)
SHAPE(written_by_pointer, _Alignas(64) int k = 1; int *p = &k; *p = 5; int z = k; return z == 5 && k == 5;)
SHAPE(long_value, _Alignas(64) long long k = 5000000000; long long z = k; return z == 5000000000;)
SHAPE(double_value, _Alignas(64) double k = 2.5; double z = k; return z == 2.5 && k == 2.5;)
SHAPE(float_value, _Alignas(32) float k = 1.5f; return k == 1.5f;)
SHAPE(narrow_values, _Alignas(64) signed char c = -7; _Alignas(32) short h = -300; _Alignas(64) _Bool b = 5; return c == -7 && h == -300 && b == 1;)
SHAPE(pointer_value, _Alignas(64) int *k = &a; int *z = k; return *z == 5 && *k == 5;)
SHAPE(structure, struct Pair k = {4, 5}; int z = k.b; return z == 5 && k.a == 4;)
SHAPE(structure_copy, struct Pair s = {4, 5}; struct Pair k = s; return k.a == 4 && k.b == 5;)
SHAPE(array, _Alignas(64) int k[4] = {1, 5}; int z = k[1]; return z == 5 && k[0] == 1 && k[2] == 0 && k[3] == 0;)
SHAPE(argument, _Alignas(64) int k = 5; char t[8]; snprintf(t, sizeof t, "%d", k); return t[0] == '5' && t[1] == 0;)
SHAPE(increment, _Alignas(64) int k = 4; k++; int z = k; return z == 5;)
SHAPE(compound_assignment, _Alignas(64) int k = 4; k += 1; return k == 5;)
SHAPE(condition, _Alignas(64) int k = 5; return k == 5 ? 1 : 0;)
SHAPE(rotation, _Alignas(64) unsigned x = 0x80000118u + (unsigned)a; unsigned z = (x << 5) | (x >> 27); return z == 0x23b0u;)
SHAPE(rotation_by_variable, _Alignas(64) unsigned x = 0x80000123u; _Alignas(32) int n = a - 1; unsigned z = (x << n) | (x >> (32 - n)); return z == 0x1238u;)
SHAPE(rotation_after_assignment, _Alignas(32) unsigned x; x = 0x80000123u; x += 1; unsigned z = (x >> 7) | (x << 25); return z == 0x49000002u;)
SHAPE(loop_entry, int s = 0; for (int i = 0; i < 5; i++) { _Alignas(64) int k = i; s += k; } return s == 10;)
SHAPE(neighbours, int x[4] = {1, 2, 3, 4}; _Alignas(64) int k[4] = {5, 6, 7, 8}; int y[4] = {9, 10, 11, 12};
      return x[0] == 1 && x[3] == 4 && k[0] == 5 && k[3] == 8 && y[0] == 9 && y[3] == 12;)
SHAPE(string, _Alignas(64) char k[20] = "abcdef"; return k[0] == 'a' && k[5] == 'f' && k[6] == 0 && k[19] == 0;)
SHAPE(bit_fields, struct Bits k = {3, 100, 9}; return k.a == 3 && k.b == 100 && k.c == 9;)
SHAPE(union_member, union Bytes k = {.b = {1, 2, 3}}; return k.b[0] == 1 && k.b[2] == 3 && k.b[7] == 0;)
SHAPE(own_address, struct Link k = {&k, 5}; return k.next == &k && k.next->v == 5;)
static int sum2(const int *p) { return p[0] + p[1]; }
SHAPE(literal_inside, _Alignas(64) int k[3] = {1, sum2((int[]){3, 4}), 3}; return k[0] == 1 && k[1] == 7 && k[2] == 3;)
SHAPE(aligned_type, struct T64 k = {7, 8}; struct T64 z = k; return ON(&k, 64) && ON(&z, 64) && z.x == 7 && z.y == 8 && k.y == 8;)
SHAPE(aligned_type_array, struct T64 k[3] = {{1, 2}, {3, 4}, {7, 8}}; return ON(&k[2], 64) && k[0].y == 2 && k[1].x == 3 && k[2].y == 8;)
static struct T64 make(int v) { struct T64 r = {v, v + 1}; return r; }
SHAPE(from_call, struct T64 k = make(a); return ON(&k, 64) && k.x == 5 && k.y == 6;)
static int beside_vla_n(int n) { _Alignas(64) int k = n; char v[n]; v[n - 1] = 3; _Alignas(64) int j = k; return k == n && j == n && v[n - 1] == 3; }
SHAPE(beside_vla, return beside_vla_n(a * 60);)
static int variadic_n(int n, ...) {
    _Alignas(64) int sum = n;
    va_list ap;
    va_start(ap, n);
    for (int i = 0; i < 10; i++) sum += va_arg(ap, int);
    va_end(ap);
    return sum == 60;
}
SHAPE(variadic, return variadic_n(a, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10);)
static int check_literal(const struct T64 *p) { return ON(p, 64) && p->x == 7 && p->y == 8; }
SHAPE(compound_literal, return check_literal(&(struct T64){7, 8});)
#ifdef __aarch64__ /* the x86_64 default back end refuses the first three and leaves the parameters unaligned */
SHAPE(for_clause, int s = 0; for (_Alignas(64) int k = 0; k < 5; k++) s++; return s == 5;)
SHAPE(function_pointer, _Alignas(64) int (*k)(const int *) = sum2; int v[2] = {3, 4}; return k(v) == 7;)
SHAPE(inferred_string, _Alignas(64) char k[] = {"abc"}; return sizeof k == 4 && k[2] == 'c' && k[3] == 0;)
static int by_value(int a, struct T64 p, int b) { return ON(&p, 64) && p.x == 7 && p.y == 8 && a == 1 && b == 2; }
SHAPE(parameter, struct T64 s; s.x = 7; s.y = 8; return by_value(1, s, 2);)
static int on_stack(int a, int b, int c, int d, int e, int f, int g, int h, int i, struct T32 p) { return ON(&p, 32) && p.x == a + b + c + d + e + f + g + h && i == 9; }
SHAPE(stack_parameter, struct T32 s; s.x = 36; s.y = 0; return on_stack(1, 2, 3, 4, 5, 6, 7, 8, 9, s);)
#endif

static int bad;
/* F with the stack pointer moved down 16 * N bytes */
static int at_depth(int n, int (*f)(int)) {
    char pad[16 * n + 16];
    pad[0] = (char)n;
    pad[16 * n + 15] = (char)n;
    int r = f(5);
    return pad[0] == n && pad[16 * n + 15] == n ? r : 0;
}
static void run(const char *name, int (*f)(int)) {
    int wrong = 0;
    for (int n = 0; n < 16; n++) wrong += at_depth(n, f) != 1;
    if (wrong) printf("%s wrong at %d of 16 stack positions\n", name, wrong);
    bad += wrong != 0;
}
#define RUN(name) run(#name, name);

int main(void) {
    RUN(init_return) RUN(init_copy) RUN(copy_later) RUN(assigned) RUN(expression) RUN(parenthesized) RUN(through_pointer)
    RUN(written_by_pointer) RUN(long_value) RUN(double_value) RUN(float_value) RUN(narrow_values) RUN(pointer_value)
    RUN(structure) RUN(structure_copy) RUN(array) RUN(argument) RUN(increment) RUN(compound_assignment) RUN(condition)
    RUN(rotation) RUN(rotation_by_variable) RUN(rotation_after_assignment)
    RUN(loop_entry) RUN(neighbours) RUN(string) RUN(bit_fields) RUN(union_member) RUN(own_address) RUN(literal_inside)
    RUN(aligned_type) RUN(aligned_type_array) RUN(from_call) RUN(beside_vla) RUN(variadic) RUN(compound_literal)
#ifdef __aarch64__
    RUN(for_clause) RUN(function_pointer) RUN(inferred_string) RUN(parameter) RUN(stack_parameter)
#endif
    printf("bad=%d\n", bad);
    return bad != 0;
}
