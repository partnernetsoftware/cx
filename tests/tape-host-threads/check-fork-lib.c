/* A fork while a thread reports to a --check program that it is the second one: the report waits in a full pipe, and the
 * child, whose memory says that a report is on its way, starts a second thread as well. That one has to report too.
 * Built by the C compiler of the target, loaded by load.c. */
#include <fcntl.h>
#include <pthread.h>
#include <sys/wait.h>
#include <unistd.h>
static long (*call)(long);
static int entered;
static void *second(void *arg) {
    __atomic_store_n(&entered, 1, __ATOMIC_RELEASE);
    call(1);
    return arg;
}
long work(long (*cb)(long)) {
    pthread_t t;
    int fd[2], real = dup(2), st = 0;
    char fill[4096] = {0};
    call = cb;
    call(1); /* this thread is the first one */
    if (real < 0 || pipe(fd) || fcntl(fd[1], F_SETFL, O_NONBLOCK)) _exit(3);
    while (write(fd[1], fill, sizeof fill) > 0) {}
    while (write(fd[1], fill, 1) > 0) {}
    if (fcntl(fd[1], F_SETFL, 0) || dup2(fd[1], 2) < 0 || pthread_create(&t, 0, second, 0)) _exit(4);
    while (!__atomic_load_n(&entered, __ATOMIC_ACQUIRE)) usleep(100);
    usleep(200000); /* it is in write() now; it cannot come back */
    pid_t pid = fork();
    if (!pid) {
        dup2(real, 2);
        alarm(4);
        call(1);
        if (pthread_create(&t, 0, second, 0)) _exit(5);
        pthread_join(t, 0);
        _exit(6);
    }
    if (pid < 0 || waitpid(pid, &st, 0) != pid) _exit(7);
    _exit(WIFEXITED(st) ? WEXITSTATUS(st) : 8);
}
