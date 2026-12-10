#include <stdio.h>

typedef unsigned char u8;
struct S { u8 a, b; u8 c[2]; };
struct T { u8 s[16]; u8 a; };
struct U { u8 a; struct S s; u8 b; struct T t; };
struct V { struct S s; struct T t; u8 a; };
struct SSU { int y; struct { int x; }; };

void sys_ni(void) { printf("ni\n"); }
void sys_one(void) { printf("one\n"); }
void sys_two(void) { printf("two\n"); }
void sys_three(void) { printf("three\n"); }
void sys_four(void) { printf("four\n"); }
typedef void (*fptr)(void);
void print_(const char *name, const u8 *p, long size) {
    printf("%s:", name);
    while (size--) printf(" %x", *p++);
    printf("\n");
}
#define print(x) print_(#x, (u8 *)&x, sizeof(x))

int main(void) {
    struct S ls = {1, 2, 3, 4};
    struct S ls2 = {1, 2, {3, 4}};
    struct T lt = {"hello", 42};
    struct U lu = {3, 5, 6, 7, 8, 4, "huhu", 43};
    struct U lu1 = {3, ls, 4, {"huhu", 43}};
    struct U lu2 = {3, (ls), 4, {"huhu", 43}};
    const struct S *pls = &ls;
    struct S ls21 = *pls;
    struct U lu22 = {3, *pls, 4, {"huhu", 43}};
    struct U lu21 = {3, ls, 4, "huhu", 43};
    struct U lu3 = { 3, {5, 6, 7, 8,}, 4, {"huhu", 43}};
    struct U lu4 = { 3, {5, 6, 7,}, 5, { "bla", 44} };
    struct S ls3 = { (1), (2), {(((3))), 4}};
    struct V lv = {{3, 4, {5, 6}}, "haha", (u8)45, 46};
    int elt = 0x42;
    struct T lt2 = { { [1 ... 5] = 9, [6 ... 10] = elt, [4 ... 7] = elt + 1 }, 1 };
    struct SSU lssu1 = { 5, 3 };
    struct SSU lssu2 = { .y = 5, .x = 3 };
    struct S ls4 = {a: 1, b: 2, c: {3, 4}};
    print(ls);
    print(ls2);
    print(lt);
    print(lu);
    print(lu1);
    print(lu2);
    print(ls21);
    print(lu21);
    print(lu22);
    print(lu3);
    print(lu4);
    print(ls3);
    print(lv);
    print(lssu1);
    print(lssu2);
    print(lt2);
    print(ls4);
    static const fptr tabl1[4] = {
        [0 ... 3] = &sys_ni,
        [0] = sys_one,
        [1] = sys_two,
        [2] = sys_three,
        sys_four,
        [1 ... 2] = &sys_ni,
        [1] = 0,
    };
    for (int i = 0; i < 4; i++) {
        if (tabl1[i]) tabl1[i](); else printf("(0)\n");
    }
    return 0;
}
