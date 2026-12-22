/* A pointer typedef names its record wherever a type is read: casts, function
 * results, globals, members and function pointers. Stores copy the record, and
 * steps, differences and members use its size. */
#include <stdio.h>
#include <string.h>

typedef struct { int a, b; } Pair;
typedef struct Tri { char c[3]; } Tri;
typedef struct { long long v[129]; } Big;
typedef union { double d; char c; } Uni;
typedef struct Late *LateP;
struct Late { int z[5]; };
typedef Pair *PairP;
typedef PairP PairP2;
typedef PairP *PairPP;
typedef const Pair *CPairP;
typedef struct Tri *TriP;
typedef Big *BigP;
typedef Uni *UniP;

static Pair pairs[6];
static Tri tris[4];
static Big bigs[4];
static Uni unis[4];
static struct Late lates[4];
static Pair *slots[4];
static int calls;
static PairP file_ptr, file_ptrs[3];
struct Holder { char tag; PairP one; PairP two[2]; PairP (*pick)(int); };
static struct Holder holder;
typedef struct Link *LinkP;
struct Link { int v; LinkP next; };
static LateP late_at(int);
extern PairP pair_at(int);

static void reset(void) {
    int i;
    for (i = 0; i < 6; i++) { pairs[i].a = i; pairs[i].b = 10 + i; }
    for (i = 0; i < 4; i++) {
        tris[i].c[0] = (char)('a' + i); tris[i].c[1] = (char)('k' + i); tris[i].c[2] = 0;
        bigs[i].v[0] = 100 + i; bigs[i].v[64] = 200 + i; bigs[i].v[128] = 300 + i;
        unis[i].d = i + 0.5;
        lates[i].z[0] = 400 + i; lates[i].z[4] = 500 + i;
        slots[i] = &pairs[i];
    }
}

static void show(const char *what) {
    int i;
    printf("%s:", what);
    for (i = 0; i < 6; i++) printf(" %d,%d", pairs[i].a, pairs[i].b);
    printf("\n");
}

static void *next(void) { calls++; return &pairs[1]; }
static LateP late_at(int i) { calls++; return lates + i; }
static TriP tri_at(int i) { calls++; return tris + i; }
static PairP (*picker)(int) = pair_at;
static int sum(Pair p) { return p.a * 100 + p.b; }

int main(void) {
    Pair x = { 7, 9 }, y;
    PairP p;
    void *v = &pairs[1];
    int i;

    reset(); *(PairP)v = x; show("store");
    reset(); *((PairP)v + 1) = x; show("store plus");
    reset(); *((PairP)v - 1) = x; show("store minus");
    reset(); ((PairP)v)[2] = x; show("store subscript");
    reset(); *(PairP2)v = x; show("store alias of alias");
    reset(); *(calls ? (PairP)pairs : (PairP)v) = x; show("store conditional");
    reset(); memcpy((PairP)v + 1, &x, sizeof x); show("argument");
    reset(); ((PairP)v)->a = 5; ((PairP)v + 1)->b++; (*(PairP)v).b = 6; show("members");
    reset(); *((PairP)next() + 1) = x; show("one call"); printf("calls %d\n", calls);

    reset(); y = *((CPairP)v + 2); printf("load %d %d %d\n", y.a, y.b, sum(*(PairP)v));
    p = (PairP)v; p++; printf("assigned %d\n", p->b);
    p = (PairP)v + 1; p += 2; printf("assigned %d\n", p->b);
    printf("difference %d %d\n", (int)((PairP)&pairs[3] - pairs), (int)((PairP)v - (PairP)&pairs[4]));
    printf("size %d\n", (int)sizeof *(PairP)v);

    v = slots; *((PairPP)v + 1) = &pairs[5];
    printf("pointer slot %d %d %d\n", (int)(slots[1] - pairs), (int)(slots[2] - pairs), (*((PairPP)v + 1))->b);
    **((PairPP)v + 2) = x; show("store through two levels");

    v = tris; *((TriP)v + 1) = tris[3];
    for (i = 0; i < 4; i++) printf("%s ", tris[i].c);
    v = bigs; *((BigP)v + 1) = bigs[3];
    for (i = 0; i < 4; i++) printf("%d %d %d ", (int)bigs[i].v[0], (int)bigs[i].v[64], (int)bigs[i].v[128]);
    v = unis; *((UniP)v + 1) = unis[3];
    for (i = 0; i < 4; i++) printf("%.1f ", unis[i].d);
    v = lates; *((LateP)v + 1) = lates[3];
    for (i = 0; i < 4; i++) printf("%d %d ", lates[i].z[0], lates[i].z[4]);
    {
        void *vt = tris, *vb = bigs, *vu = unis, *vl = lates, *vs = slots;
        printf("\nsteps %d %d %d %d %d\n", (TriP)vt + 2 == &tris[2], (BigP)vb + 2 == &bigs[2],
               (UniP)vu + 2 == &unis[2], (LateP)vl + 2 == &lates[2], (PairPP)vs + 2 == &slots[2]);
        printf("sizes %d %d %d %d %d\n", (int)sizeof *(TriP)vt, (int)sizeof *(BigP)vb, (int)sizeof *(UniP)vu,
               (int)sizeof *(LateP)vl, sizeof *(PairPP)vs == sizeof(Pair *));
    }
    calls = 0; v = &pairs[1];
    reset(); *pair_at(1) = x; show("result store");
    reset(); *(pair_at(1) + 1) = x; show("result plus");
    reset(); p = pair_at(1) + 1; p->a = 3; pair_at(4)->b++; show("result members");
    printf("result %d %d %d\n", (int)(pair_at(3) - pairs), (int)sizeof *pair_at(0), (pair_at(1) + 2)->b);
    *(tri_at(1) + 1) = *tri_at(0); *(late_at(0) + 1) = *(late_at(1) + 1);
    printf("%s %d\n", tris[2].c, late_at(1)->z[4]);
    reset(); *(picker(1) + 1) = x; show("file function pointer");
    holder.pick = pair_at;
    reset(); *(holder.pick(2) + 1) = x; show("member function pointer");
    file_ptr = pairs; reset(); *(file_ptr + 1) = x; file_ptr++; file_ptr->b = 1; show("file pointer");
    file_ptrs[1] = pairs + 1; reset(); *(file_ptrs[1] + 1) = x; file_ptrs[1][2] = x; show("file array");
    holder.one = pairs; reset(); *(holder.one + 1) = x; holder.one += 3; holder.one->a = 8; show("member");
    holder.two[1] = pairs + 1; reset(); *(holder.two[1] + 1) = x; show("member array");
    {
        struct Link c = { 3, 0 }, b = { 2, &c }, a = { 1, &b };
        LinkP l;
        for (l = &a; l; l = l->next) printf("%d ", l->v);
        printf("| calls %d sizes %d %d\n", calls, (int)sizeof file_ptrs, (int)sizeof holder);
    }
    return 0;
}

PairP pair_at(int i) { calls++; return pairs + i; }
