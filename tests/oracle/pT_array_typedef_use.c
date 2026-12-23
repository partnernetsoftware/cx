/* A member of array typedef type is used and initialized as the array it names,
 * and float elements of a member array take integer and floating constants. */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

typedef float Vec[3];
typedef Vec Mat[2];
typedef int Trio[3];
typedef char Name[5];
typedef double Pair[2];
typedef enum { OFF, ON, BLINK } State;
typedef State States[3];
typedef int Open[];

typedef struct { Vec p; int n; } Point;
typedef struct { char tag; Trio t; Name name; char end; } Mixed;
typedef struct { char tag; Point at[2]; Mat m; States s; Vec grid[2]; } Outer;
typedef struct { int n; Open v; } Tail;

static Point file_point = { { 1, 2, 3 }, 4 };
static Point file_points[2] = { { { 1, 2.5f, -3 }, 4 }, { { 5 }, 6 } };
static Mixed file_mixed = { 1, { 2, 3, 4 }, "abcd", 5 };
static struct { float f[4]; double d[2]; int n; } plain = { { [2] = 7, 0.5f }, { 1, -0.25 }, 9 };
static struct { char c; Pair d; } file_pair = { 1, { 3, 1.0 / 4 } };
static Outer file_outer;

static float third(const float *v) { return v[2]; }
static float total(Point p) { return p.p[0] + p.p[1] + p.p[2] + (float)p.n; }

int main(void) {
    Point local = { { 1, 2, 3 }, 4 }, *p = &local, copy;
    Mixed mixed = { .t = { [1] = 8 }, .name = "xy", .end = 3 };
    Outer *o = &file_outer;
    union { int raw[8]; Tail tail; } room;
    Tail *tail = &room.tail;
    int i, k = 1;

    printf("file %.1f %.1f %.1f %d\n", file_point.p[0], file_point.p[1], file_point.p[2], file_point.n);
    printf("files %.1f %.1f %d %.1f %.1f %d\n", file_points[0].p[1], file_points[0].p[2], file_points[0].n,
           file_points[1].p[0], file_points[1].p[2], file_points[1].n);
    printf("mixed %d %s %d %d %s %d\n", file_mixed.t[2], file_mixed.name, file_mixed.end, mixed.t[1], mixed.name, mixed.end);
    printf("plain %.1f %.1f %.1f %.2f %.2f %d\n", plain.f[0], plain.f[2], plain.f[3], plain.d[0], plain.d[1], plain.n);
    printf("pair %.1f %.2f\n", file_pair.d[0], file_pair.d[1]);

    local.p[1] = 5; p->p[k + 1] += 1.5f; p->p[0]++;
    copy = local;
    printf("local %.1f %.1f %.1f %.1f %.1f\n", copy.p[0], copy.p[1], copy.p[2], third(copy.p), total(copy));
    o++; o--;
    o->at[1].p[2] = 6; o->m[1][k] = 7; o->s[2] = BLINK; o->grid[1][2] = 8;
    printf("outer %.0f %.0f %d %.0f\n", file_outer.at[1].p[2], file_outer.m[1][1], file_outer.s[2], third(o->grid[k]));
    printf("sizes %d %d %d %d %d\n", (int)sizeof local.p, (int)sizeof o->m, (int)sizeof o->m[0], (int)sizeof o->grid,
           (int)(sizeof o->s / sizeof o->s[0]));
    printf("layout %d %d %d %d %d\n", (int)sizeof(Outer), (int)offsetof(Outer, m), (int)offsetof(Outer, s),
           (int)sizeof(Tail), (int)offsetof(Tail, v));
    memset(&room, 0, sizeof room);
    for (i = 0; i < 4; i++) tail->v[i] = i * 3;
    tail->n = 4;
    printf("tail %d %d %d %d\n", tail->n, tail->v[1], tail->v[3], room.raw[4]);
    return 0;
}
