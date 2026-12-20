#include <signal.h>
static volatile int got = 0;
static void hA(int s) { got = s * 10 + 1; }
static void hB(int s) { got = s * 10 + 2; }
int main(void) {
    struct sigaction saA, saB, old;
    saA.sa_handler = hA; saA.sa_flags = 0; saA.sa_restorer = 0; sigemptyset(&saA.sa_mask);
    saB.sa_handler = hB; saB.sa_flags = 0; saB.sa_restorer = 0; sigemptyset(&saB.sa_mask);
    if (sigaction(SIGUSR1, &saA, 0) != 0) return 1;
    if (sigaction(SIGUSR1, &saB, &old) != 0) return 2;
    if (old.sa_handler != hA) return 3;
    if (sigaction(SIGUSR1, &old, 0) != 0) return 4;
    got = 0;
    if (raise(SIGUSR1) != 0) return 5;
    if (got != SIGUSR1 * 10 + 1) return 6;
    /* Failing sigaction(SIGKILL) must return -1 and preserve current handler. */
    if (sigaction(SIGKILL, &saB, 0) == 0) return 7;
    got = 0;
    if (raise(SIGUSR1) != 0) return 8;
    if (got != SIGUSR1 * 10 + 1) return 9;
    return 0;
}
