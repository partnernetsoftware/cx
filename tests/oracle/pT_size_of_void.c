/* GNU C: sizeof of void, or of an expression that has the type void, is 1. A conditional of a pointer to an object and
 * of a pointer to void that is no null pointer constant has the type void *, so what it points to has the size 1. */
int printf(const char *, ...);
typedef void nothing;
struct holder { void *plain; const void *list[2]; };
int one = 1, values[3] = {7, 8, 9};
static int calls;
struct holder held = {values, {values, values + 1}};
static void act(void) { calls++; }
char room[sizeof(void) + sizeof *(void *)0];
static int size = sizeof(nothing);

int main(void) {
    char text[3] = "ab", *p = text;
    void *plain = values, **deep = &plain;
    const void *fixed = values;
    volatile void *moving = values;
    void (*call)(void) = act;
    printf("%d %d %d\n", (int)sizeof room, size, (int)sizeof(char[sizeof(void) * 4]));
    printf("%d %d %d %d\n", (int)sizeof *(one ? p : (void *)1 - 1), (int)sizeof *(one ? p : (void *)(void *)0),
           (int)sizeof *(one ? p : (void *)1), (int)sizeof *(one ? (void *)(char *)0 : p));
    printf("%d %d %d\n", (int)sizeof *(one ? values : (void *)1), (int)sizeof((one ? values : plain)[0]),
           (int)sizeof *(one ? values : (void *)0));
    printf("%d %d %d %d %d\n", (int)sizeof *plain, (int)sizeof(plain[0]), (int)sizeof **deep, (int)sizeof *fixed, (int)sizeof *moving);
    printf("%d %d %d\n", (int)sizeof *held.plain, (int)sizeof *(&held)->list[1], (int)sizeof held.list);
    printf("%d %d %d %d\n", (int)sizeof act(), (int)sizeof(call()), (int)sizeof((void)one), (int)sizeof(one ? act() : (void)0));
    printf("%d\n", calls);
    act();
    return calls != 1;
}
