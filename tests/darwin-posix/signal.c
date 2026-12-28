#include <signal.h>

static void handle(int signo) { (void)signo; }

int main(void) {
    return signal(SIGINT, handle) == SIG_ERR;
}
