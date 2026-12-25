/* One range for the whole program cannot serve several threads: refused by name until each has its own.
 * tools/check-tape-foreign-stack.cx. */
long __builtin_cx_thread_start(void *, void *, unsigned *, void (*)(void *), void *);
void __builtin_cx_altstack(void *lo, void *hi);
static unsigned long tcb[4];
static unsigned tid;
static char stack[65536], alt[16384];
static void work(void *p) { (void)p; }
int main(void) {
    __builtin_cx_altstack(alt, alt + sizeof alt);
    return __builtin_cx_thread_start(stack + 65536, tcb, &tid, work, 0) <= 0;
}
