#include <stdio.h>

static signed char first = -7;
signed char global_c = -128;
short global_s = -32768;
static signed char file_c = -1;
static short file_s = -123;
struct Narrow { signed char c; short s; };
static struct Narrow file_record = {-128, -32768};
static short file_array[3] = {-32768, -123, 32767};
static signed char file_bytes[3] = {-128, -7, 127};
static _Bool global_flag = 7;
struct Flags { signed char guard; _Bool value; _Bool bit : 1; };
static struct Flags flags = {37, 7, 3};

#define SHOW(X) do { \
    int a = ++X; int b = X++; int c = --X; int d = X--; \
    printf("%d %d %d %d / %d\n", a, b, c, d, X); \
} while (0)

static void local_statics(void) {
    static signed char c = -1;
    static short s = -123;
    static signed char a[3] = {-128, -7, 127};
    static struct Narrow record = {-7, 32767};
    static _Bool flag = -7;
    printf("%d %d %d %d %d\n", c, s, a[0], a[1], a[2]);
    printf("%d %d\n", record.c, record.s);
    SHOW(flag);
    c = 127;
    s = 32767;
}

int main(void) {
    printf("%d %d %d %d %d\n", first, global_c, global_s, file_c, file_s);
    printf("%d %d %d %d %d\n", file_record.c, file_record.s,
           file_array[0], file_array[1], file_array[2]);
    printf("%d %d %d\n", file_bytes[0], file_bytes[1], file_bytes[2]);
    local_statics();
    local_statics();
    SHOW(global_flag);
    SHOW(flags.value);
    SHOW(flags.bit);
    _Bool b = 1;
    _Bool *p = &b;
    int a = ++*p;
    int old = (*p)++;
    int c = --*p;
    int d = (*p)--;
    printf("%d %d %d %d / %d\n", a, old, c, d, b);
    printf("guard=%d size=%d\n", flags.guard, (int)sizeof(flags.value));
    return 0;
}
