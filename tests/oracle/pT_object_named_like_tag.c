// covers: C99-6.2.1
// covers: C99-6.5.3.4
/* An object or enumerator named like a struct or union tag: `sizeof(T)` is the size of the object,
   and `struct T` still names the record. */
#include <stdio.h>
#include <stdlib.h>

struct T { long a, b, c; };
static char T[5];
static short Var;
struct Var { long a, b; };
union U { char c[40]; int i; };
int U = 7;
enum { Con = 9 };
union Con { char c[24]; };
struct Num { char c[17]; };
enum { Num = 4 };
typedef struct Self { int a, b, c; } Self;
typedef struct Next Next;
struct Next { char c[21]; Next *next; };

/* Default arm64 refuses sizeof of an enumerator in any form; Tape and x86_64 check it. */
#if defined(__aarch64__)
#define CON_SIZE sizeof(int)
#define NUM_SIZE sizeof(int)
#else
#define CON_SIZE sizeof(Con)
#define NUM_SIZE sizeof(Num)
#endif

/* The tag, not the object, behind the word struct: results, parameters, callbacks and literals. */
struct ops { struct T (*make)(long); long (*read)(struct T *, struct T); };
static struct T make(long n) { struct T t = { n, n + 1, n + 2 }; return t; }
static struct T *same(struct T *p) { return p; }
static long all(struct T *p, struct T t) { return p->a * 100 + t.b * 10 + t.c; }
static long callbacks(void) {
    struct ops ops = { make, all };
    struct T one = ops.make(1), *(*keep)(struct T *) = same;
    void *any = &one;
    return ops.read(keep(&one), make(4)) + ((struct T *)any)->c + ((struct T){ 7, 8, 9 }).b;
}

static int file_scope(void) {
    struct T s = { 1, 2, 3 };
    struct T *p = &s;
    T[0] = 6;
    printf("%d %d %d\n", (int)sizeof(T), (int)sizeof T, (int)sizeof(struct T));
    printf("%d %d %d\n", (int)sizeof(Var), (int)sizeof Var, (int)sizeof(struct Var));
    printf("%d %d %d\n", (int)sizeof(U), (int)sizeof U, (int)sizeof(union U));
    printf("%d %d\n", (int)CON_SIZE, (int)sizeof(union Con));
    printf("%d %d\n", (int)NUM_SIZE, (int)sizeof(struct Num));
    return (int)((struct T *)p)->c + (T)[0] + (U) + 1 + (Con) - 1;
}

static int block_scope(void) {
    char T[7];
    long U = 3;
    T[0] = 1;
    printf("%d %d %d\n", (int)sizeof(T), (int)sizeof T, (int)sizeof(struct T));
    printf("%d %d %d\n", (int)sizeof(U), (int)sizeof(Var), (int)sizeof(struct Var));
    {
        struct Con { char c[3]; } c = { "ab" };
        printf("%d %d %d\n", (int)CON_SIZE, (int)sizeof c, (int)sizeof(struct Con));
    }
    return T[0] + (int)U;
}

int main(void) {
    struct T *heap = (struct T *)malloc(sizeof(struct T));
    Next n = { "x", 0 };
    int sum = file_scope() + block_scope();
    heap->c = 5;
    printf("%d %d %d %d %d\n", sum, (int)heap->c, (int)sizeof(Self), (int)sizeof(Next), n.c[0]);
    printf("%ld\n", callbacks());
    free(heap);
    return 0;
}
