#include <stdio.h>

static void add_acc(int);
static void sub_acc(int), mul_acc(int);
static int *get_ptr(void), read_acc(void);
static int acc = 0;

int main(void) {
    add_acc(20);
    sub_acc(6);
    mul_acc(3);
    int *p = get_ptr();
    printf("acc=%d ptr=%d\n", read_acc(), *p);
    return read_acc() == 42 && *p == 42 ? 0 : 1;
}

static void add_acc(int x) { acc += x; }
static void sub_acc(int x) { acc -= x; }
static void mul_acc(int x) { acc *= x; }
static int *get_ptr(void) { return &acc; }
static int read_acc(void) { return acc; }
