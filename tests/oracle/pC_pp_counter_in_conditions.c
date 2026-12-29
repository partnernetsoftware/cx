/* __COUNTER__ is replaced in the text and in #if, and each replacement counts. */
int printf(const char *, ...);

#ifndef __COUNTER__
#error __COUNTER__ is a macro
#endif
#if !defined(__COUNTER__) || !defined __COUNTER__
#error __COUNTER__ is a macro
#endif
#if __COUNTER__ != 0
#error 0
#endif
#if __COUNTER__ == 1
static int first = 1;
#else
static int first = 0;
#endif
#define NEXT __COUNTER__
#define ADD(x, y) ((x) + (y))
#if NEXT == 2 && NEXT == 3
static int second = 1;
#else
static int second = 0;
#endif
#if ADD(NEXT, 10) == 14
static int third = 1;
#else
static int third = 0;
#endif
#if 0
#if __COUNTER__
#endif
#elif __COUNTER__ == 5
static int fourth = 1;
#elif __COUNTER__
static int fourth = 0;
#endif
#if 0 && __COUNTER__
#endif
static int fifth = __COUNTER__;
#define PASTE_(a, b) a##b
#define PASTE(a, b) PASTE_(a, b)
static int PASTE(name, __COUNTER__) = 80;

int main(void) {
    int sixth = __COUNTER__;
    printf("%d %d %d %d %d %d %d\n", first, second, third, fourth, fifth, sixth, name8);
    return 0;
}
