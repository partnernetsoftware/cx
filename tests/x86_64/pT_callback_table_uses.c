/* Tables of pointers to functions, T n[2][3], whose element type is a typedef: what a table still does when no
 * pointer to one of its rows is formed.  Elements, rows that decay to a pointer to the element, sizes, a member table
 * and a parameter.  A pointer to a row has a type that _Generic finds in no list here. */
#include <stdio.h>
#include <stddef.h>

typedef int F(int);
typedef int (*PF)(int);

static int one(int i) { return i + 1; }
static int two(int i) { return i + 2; }

PF calls[2][3] = {{one, two, one}, {two, one, two}};
static F *typed[2][3] = {{one, one, one}, {two, two, two}};
static PF *later[2][3];
extern PF deep[2][3][2];

static struct { int a; PF n[2][3]; } record = {1, {{one, two, one}, {two, two, one}}};
static struct { PF row[3]; PF (*p)[3]; PF *q; } holder = {{two, one, two}, 0, 0};

static int row_sum(PF *row) { return row[0](1) + row[1](1) + row[2](1); }

static int file_table(void) {
    int bad = calls[1][0](5) != 7 || (*calls[1][1])(5) != 6 || typed[1][2](1) != 3;
    PF *p = calls[1], *last = &calls[1][2];
    bad += last - p != 2 || (char *)p - (char *)&calls[0][0] != 24 || p[1](5) != 6 || (*(calls[1] + 2))(5) != 7;
    bad += row_sum(calls[0]) != 7 || row_sum(&calls[1][0]) != 8 || row_sum(typed[1]) != 9;
    bad += sizeof calls != 48 || sizeof calls[1] != 24 || sizeof calls[1][2] != 8 || sizeof calls / sizeof calls[0] != 2;
    int n = 0;
    for (int i = 0; i < 2; i++) for (int j = 0; j < 3; j++) n += calls[i][j] == two;
    static PF held = two;
    later[1][2] = &held;
    bad += n != 3 || (*later[1][2])(1) != 3 || later[0][1] != 0;
    calls[0][2] = two;
    return bad + (calls[0][2](5) != 7);
}

static int block_table(void) {
    char calls = 1;
    int bad = calls != 1;
    {
        extern PF calls[2][3], deep[2][3][2];
        bad += calls[1][0](5) != 7 || sizeof calls != 48 || row_sum(calls[1]) != 8;
        bad += deep[1][2][1](5) != 7 || sizeof deep != 96 || &deep[1][2][1] - &deep[1][2][0] != 1;
    }
    return bad;
}

static int member_table(void) {
    PF *p = record.n[1], x = one;
    int bad = p[1](5) != 7 || (*(record.n[1] + 2))(5) != 6 || sizeof record.n != 48;
    __typeof__(record.n[1][2]) f = two;
    __typeof__(record.n[1] + 1) r = record.n[1] + 1;
    __typeof__(&record.n[0][1]) s = &record.n[0][1];
    bad += f(1) != 3 || r[1](1) != 2 || (*s)(1) != 3;
    bad += _Generic(record.n[1], PF *: 1, default: 2) != 1 || _Generic(&x, PF *: 1, default: 2) != 1;
    bad += _Generic(holder.row, PF *: 1, default: 2) != 1 || _Generic(record.n[1][2], PF: 1, default: 2) != 1;
    bad += _Generic(record.n, PF *: 1, default: 2) != 2 || _Generic((record.n), PF *: 1, default: 2) != 2;
    bad += _Generic(record.n + 1, PF *: 1, default: 2) != 2 || _Generic(&record.n[1], PF *: 1, default: 2) != 2;
    bad += _Generic(1 ? record.n : 0, PF *: 1, default: 2) != 2 || _Generic(&holder.row, PF *: 1, default: 2) != 2;
    bad += _Generic(holder.p, PF *: 1, default: 2) != 2 || _Generic(holder.p == record.n, int: 1, default: 2) != 1;
    holder.p = record.n;
    holder.q = record.n[1];
    holder.q++;
    return bad + (holder.p != record.n || (*holder.q)(5) != 7 || &holder.q[1] - holder.q != 1);
}

PF deep[2][3][2] = {{{one, one}, {one, one}, {one, one}}, {{one, one}, {one, one}, {one, two}}};

int main(void) {
    printf("%d %d %d\n", file_table(), block_table(), member_table());
    return 0;
}
