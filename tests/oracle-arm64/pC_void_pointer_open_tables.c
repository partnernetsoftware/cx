/* Tables of pointers to void whose length comes from the initializer. */
#include <stdio.h>
#define N(t) (int)sizeof(t), (int)(sizeof(t) / sizeof((t)[0]))
static int a = 1, b = 2, c = 3;
static int one(void) { return 11; }
static int two(void) { return 22; }
static void nothing(void) { a++; }

extern void *shared[];
static void *objects[] = { &a, &b, &c };
static const void *constants[] = { &c, &b };
static void *const fixed[] = { &b };
static void *functions[] = { one, two };
static void *texts[] = { "x", "yz", 0 };
static void **deeper[] = { objects, functions, objects + 1, 0 };
static void *chosen[] = { [4] = &b, [1] = &a };
static void *pairs[][2] = { { &a, &b }, { &b, &c }, { &c } };
static void (*calls[])(void) = { nothing, nothing, nothing };
static void *(*makers[])(void) = { 0, 0 };
typedef void *Table[];
static Table named = { &a, &b, &c, &a };
struct flexible { int n; void *v[]; };
void *shared[] = { &c, &a };
static int count(void *v[], int n) { int s = (int)sizeof v; for (int i = 0; i < n; i++) s = s * 10 + *(int *)v[i]; return s; }

int main(void) {
    void *local[] = { &c, &b, &a };
    static void *kept[] = { &b, &b };
    void *(*whole)[] = &shared;
    printf("%d %d  %d %d  %d %d  %d %d\n", N(objects), N(constants), N(fixed), N(functions));
    printf("%d %d  %d %d  %d %d  %d %d\n", N(texts), N(deeper), N(chosen), N(pairs));
    printf("%d %d  %d %d  %d %d  %d %d\n", N(calls), N(makers), N(named), N(shared));
    printf("%d %d  %d %d  %d %d\n", N(local), N(kept), N(((void *[]){ &a, &b, &c, &a, &b })));
    printf("%d %d %d\n", (int)sizeof(struct flexible), count(objects, 3), count((void *[]){ &c, &c }, 2));
    printf("%d %d %d %d\n", *(int *)objects[2], *(const int *)constants[0], *(int *)fixed[0], ((int (*)(void))functions[1])());
    printf("%s %d %d %d\n", (char *)texts[1], *(int *)deeper[2][1], *(int *)chosen[4], chosen[2] == 0);
    printf("%d %d %d %d\n", *(int *)pairs[1][1], pairs[2][1] == 0, *(int *)named[3], *(int *)(*whole)[0]);
    printf("%d %d %d\n", *(int *)local[0], *(int *)kept[1], makers[1] == 0);
    calls[2]();
    printf("%d\n", a);
    return 0;
}
