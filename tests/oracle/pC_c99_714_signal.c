// covers: C99-7.14
#include <signal.h>
#include <stdio.h>

int main(void) {
    volatile sig_atomic_t flag = 7;
    int ok = (SIGINT > 0 && SIGILL > 0 && SIGABRT > 0 &&
              SIGFPE > 0 && SIGSEGV > 0 && SIGTERM > 0 &&
              SIG_DFL != SIG_IGN && SIG_IGN != SIG_ERR && SIG_DFL != SIG_ERR);
    printf("%d %d\n", (int)flag, ok);
    return 0;
}
