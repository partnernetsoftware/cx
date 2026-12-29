/* The functions that end the program as values where the program itself declares them, without the header.
 * With the argument "now" _Exit(37) must not run the handler; with "handler" exit(37) runs it and _Exit(71) ends it. */
int printf(const char *, ...);
int atexit(void (*)(void));
void exit(int);
void _Exit(int);
static void (*const end[])(int) = {exit, _Exit};
static void (*volatile now)(int) = _Exit;
static int quiet;
static void last(void) {
    if (quiet) now(71);
    printf("last\n");
}
int main(int argc, char **argv) {
    void (*volatile leave)(int) = exit;
    atexit(last);
    if (argc > 1) {
        quiet = 1;
        if (argv[1][0] == 'n') now(37);
        else leave(37);
        return 1;
    }
    printf("%d %d\n", leave == end[0], end[0] == end[1]);
    leave(0);
    printf("not left\n");
    return 1;
}
