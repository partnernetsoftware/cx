/* C99 7.1.4p2 for signal, whose result is a pointer to a function. */
int printf(const char *, ...);
void (*signal(int, void (*)(int)))(int);
int raise(int);

static int got;
static void take(int number) { got = number; }

int main(void) {
    signal(15, take);
    raise(15);
    printf("%d\n", got);
    return 0;
}
