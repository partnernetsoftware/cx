/* A program with threads that defines abort itself: calls, its address and its name are the program's, and a member, a
   variable and a label of that name stay what they are. */
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
long __builtin_cx_thread_start(void *, void *, unsigned *, void (*)(void *), void *);
static int calls, named;
struct way { int abort; void (*call)(void); };
void abort(void) { calls++; named += !strcmp(__func__, "abort"); }
static void none(void *p) { (void)p; }
static int local(int abort) { if (abort > 3) goto abort; abort++; abort: return abort * 2; }
int main(int argc, char **argv) {
    (void)argv;
    if (argc > 5) __builtin_cx_thread_start(0, 0, 0, none, 0);
    struct way w = {7, abort};
    void (*volatile at)(void) = &abort;
    abort(); w.call(); at();
    if (calls != 3 || named != 3 || w.abort != 7 || local(3) != 8 || local(5) != 10) {
        printf("C1_RAISE_OWN_ABORT FAIL calls=%d named=%d\n", calls, named);
        return 1;
    }
    puts("C1_RAISE_OWN_ABORT PASS");
    return 0;
}
