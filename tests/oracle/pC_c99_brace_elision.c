#include <stdio.h>

typedef unsigned char u8;
struct S { u8 a, b; u8 c[2]; };
struct T { u8 s[16]; u8 a; };
struct U { u8 a; struct S s; u8 b; struct T t; };
struct V { struct S s; struct T t; u8 a; };

struct S gs = ((struct S){1, 2, 3, 4});
struct S gs2 = {1, 2, {3, 4}};
struct T gt = {"hello", 42};
struct U gu = {3, 5, 6, 7, 8, 4, "huhu", 43};
struct U gu2 = {3, {5, 6, 7, 8}, 4, {"huhu", 43}};
struct U gu3 = { {3}, {5, 6, 7, 8,}, 4, {"huhu", 43}};
struct U gu4 = { 3, {5, 6, 7,}, 5, { "bla", {44}} };
struct S gs3 = { (1), {(2)}, {(((3))), {4}}};
struct V gv = {{{3}, 4, {5, 6}}, "haha", (u8)45, 46};
struct V gv2 = {(struct S){7, 8, {9, 10}}, {"hihi", 47}, 48};
struct V gv3 = {((struct S){7, 8, {9, 10}}), {"hoho", 49}, 50};

int main(void) {
    printf("%u %u %u %u\n", gs.a, gs.b, gs.c[0], gs.c[1]);
    printf("%u %u %u %u\n", gs2.a, gs2.b, gs2.c[0], gs2.c[1]);
    printf("%s %u\n", (char *)gt.s, gt.a);
    printf("%u %u %u %u %u %u %s %u\n", gu.a, gu.s.a, gu.s.b, gu.s.c[0], gu.s.c[1], gu.b, (char *)gu.t.s, gu.t.a);
    printf("%u %u %u %u %u %u %s %u\n", gu2.a, gu2.s.a, gu2.s.b, gu2.s.c[0], gu2.s.c[1], gu2.b, (char *)gu2.t.s, gu2.t.a);
    printf("%u %u %u %u %u %u %s %u\n", gu3.a, gu3.s.a, gu3.s.b, gu3.s.c[0], gu3.s.c[1], gu3.b, (char *)gu3.t.s, gu3.t.a);
    printf("%u %u %u %u %u %u %s %u\n", gu4.a, gu4.s.a, gu4.s.b, gu4.s.c[0], gu4.s.c[1], gu4.b, (char *)gu4.t.s, gu4.t.a);
    printf("%u %u %u %u\n", gs3.a, gs3.b, gs3.c[0], gs3.c[1]);
    printf("%u %u %u %u %s %u %u\n", gv.s.a, gv.s.b, gv.s.c[0], gv.s.c[1], (char *)gv.t.s, gv.t.a, gv.a);
    printf("%u %u %u %u %s %u %u\n", gv2.s.a, gv2.s.b, gv2.s.c[0], gv2.s.c[1], (char *)gv2.t.s, gv2.t.a, gv2.a);
    printf("%u %u %u %u %s %u %u\n", gv3.s.a, gv3.s.b, gv3.s.c[0], gv3.s.c[1], (char *)gv3.t.s, gv3.t.a, gv3.a);
    return 0;
}
