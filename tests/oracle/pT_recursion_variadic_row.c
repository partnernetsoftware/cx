/* A variadic function with one named parameter stores its second argument in the argument row of its caller.
 * That word stays in front of the third argument when the unused part of the frame of a recursive caller is cut. */
#include <stdarg.h>
#include <stdio.h>

static char text[32768];
static int used;
static long total;

static void say(const char *format, ...) {
    va_list args;
    va_start(args, format);
    int n = vsnprintf(text + used, sizeof text - used, format, args);
    va_end(args);
    used += n;
}

/* the call in the arguments ends a part of the frame after two of them */
static long third(long n) {
    if (n <= 0) return 3;
    long a = n * 2;
    say(" %ld-%ld-%ld", a, third(n - 1), n + 5);
    return a + third(n - 2);
}

/* the same with more arguments, and with a call after one of them */
static long sixth(long n) {
    if (n <= 0) return 4;
    long a = n * 3, b = a ^ 5;
    say(" %ld:%ld:%ld:%ld:%ld", a, sixth(n - 1), b, n, b - n);
    say(" %ld,%ld,%ld,%ld", a, b, sixth(n - 2), n);
    say(" %ld;%ld", sixth(n - 3), a);
    say(".");
    return a + b;
}

static void again(long n);

/* the variadic function is itself in the recursion */
static void walk(const char *what, ...) {
    va_list args;
    va_start(args, what);
    for (; *what; what++) {
        long value = va_arg(args, long);
        if (*what == 'r') again(value);
        else total = total % 1000003 * 3 + value;
    }
    va_end(args);
}

static void again(long n) {
    if (n <= 0) { total++; return; }
    walk("ll", n * 5, n + 2);
    again(n - 1);
    walk("llr", n, n * 7, n - 2);
    walk("lll", n, n * 3, n - 1);
}

static long behind(long n);

static long digits(const char *what, ...) {
    va_list args;
    long sum = 0;
    va_start(args, what);
    for (; *what; what++) sum = sum * 3 + behind(va_arg(args, long));
    va_end(args);
    return sum;
}

/* rows of two words, and a call in the recursion that ends a part right behind them */
static long behind(long n) {
    if (n <= 0) return 1;
    say(" %ld", n);
    long r = behind(n - 1);
    r += digits("l", n - 2);
    say(" %ld", r);
    say(" %ld %ld %ld %ld %ld %ld", n, r, n + 1, r + 1, n + 2, r + 2);
    return r % 100003;
}

static long behind_product(long n) {
    if (n <= 0) return 1;
    say(".");
    long r = (n + 2) * (behind_product(n - 1) + n);
    say(" %ld", n);
    r += (n ^ 3) + behind_product(n - 2);
    say(" %ld", r);
    say(" %ld/%ld/%ld/%ld", n, r, n + 1, r + 1);
    return r % 100003;
}

int main(void) {
    long a = third(7), b = sixth(5), c = behind(5), d = behind_product(5);
    again(8);
    printf("%s\n%ld %ld %ld %ld %ld %d\n", text, a, b, c, d, total, used);
    return 0;
}
