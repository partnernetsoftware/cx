/* The tables of the runtime that threads share: handlers of atexit, children of popen, the environment, the names of
   time zones. Each part has a race of a few instructions, so it runs in many children. */
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

long __builtin_cx_thread_start(void *stack_top, void *tcb, unsigned *clear_tid,
                               void (*entry)(void *), void *arg);

enum { N = 4, STACK = 262144, GUARD = 16384 };
/* how a child ends that shows no fault of a table, and one whose handlers of atexit are not all there */
enum { NO_THREAD = 11, HANDLERS_LOST = 2 };
static unsigned long tcb[N][4];
static unsigned tid[N], go;
static int wrong, ran, stop, failed;

static void wait_go(void) { while (!__atomic_load_n(&go, __ATOMIC_ACQUIRE)) {} }
static void bad(void) { __atomic_fetch_add(&wrong, 1, __ATOMIC_ACQ_REL); }
static void run(void (*entry)(void *)) {
    static char *stack[N];
    __atomic_store_n(&go, 0, __ATOMIC_RELEASE);
    for (long i = 0; i < N; i++) {
        if (!stack[i]) stack[i] = mmap(0, STACK + GUARD, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        tcb[i][0] = (unsigned long)tcb[i];
        tcb[i][1] = (unsigned long)stack[i] + GUARD;
        tcb[i][2] = tcb[i][3] = 0;
        if (__builtin_cx_thread_start(stack[i] + GUARD + STACK - 256, tcb[i], &tid[i], entry, (void *)i) <= 0) _exit(NO_THREAD); /* ends the threads that wait too */
    }
    __atomic_store_n(&go, 1, __ATOMIC_RELEASE);
    for (int i = 0; i < N; i++) while (__atomic_load_n(&tid[i], __ATOMIC_ACQUIRE)) {}
}

/* The first thread in exit ends the process, after the handlers. */
static int *flag[1];
static void slow(void) { usleep(3000); *flag[0] = 1; }
static void calls_exit(void *p) { wait_go(); exit(7); }
static void exit_twice(void) {
    *flag[0] = 0;
    atexit(slow);
    run(calls_exit);
    _exit(1);
}

/* A handler of the thread that ends the process forks. In the child that thread is no owner: several threads call exit
 * there, one of them goes on with the handlers and the others wait. */
static void ends(void) { usleep(2000); ++*flag[0]; }
static void forks(void) {
    int status = 0, pid = fork();
    if (!pid) { *flag[0] = 0; run(calls_exit); _exit(1); }
    if (pid < 0 || waitpid(pid, &status, 0) != pid || !WIFEXITED(status) || WEXITSTATUS(status) != 7 || *flag[0] != 1) _exit(1);
}
static void exit_after_fork(void) {
    atexit(ends);
    atexit(forks);
    exit(7);
}

static long now_ms(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1000 + t.tv_nsec / 1000000;
}

/* The parts that race for a few instructions do it in many rounds, which all threads begin together: they wait for each
 * other, asleep when it takes long, and then once more awake, which only the last one to wake up makes them do. When a
 * thread does not come, because it is lost in a broken table, the others end the process with 9. */
static unsigned came[2];
static long patience = 3000;
static void meet(unsigned step) {
    for (int k = 0; k < 2; k++) {
        long begin = 0;
        unsigned turns = 0;
        __atomic_fetch_add(&came[k], 1, __ATOMIC_ACQ_REL);
        while (__atomic_load_n(&came[k], __ATOMIC_ACQUIRE) < step * N) {
            if (++turns < (k ? 131072 : 256)) continue;
            turns = 0;
            if (!begin) begin = now_ms();
            else if (now_ms() - begin > patience) _exit(9);
            usleep(0);
        }
    }
}
/* The threads register in step: 8 times each, but the last one 7, because 32 are the limit and last is one of them. */
enum { STEPS = 8, HANDLERS = N * STEPS - 1 };
static void handler(void) { ran++; }
static void last(void) { _exit(wrong ? 1 : ran != HANDLERS ? HANDLERS_LOST : 7); } /* the first one in is the last one out */
static void registers(void *p) {
    wait_go();
    for (int i = 0; i < STEPS; i++) {
        meet(i + 1);
        if ((i < STEPS - 1 || (long)p < N - 1) && atexit(handler)) bad();
    }
}
static void exits(void) {
    atexit(last);
    run(registers);
    exit(0);
}

/* One thread stays away from the first wait, or comes to that and not to the second. */
static void three_meet(void *p) {
    wait_go();
    if (p) meet(1);
}
static void three_meet_again(void *p) {
    wait_go();
    if (p) meet(1);
    else __atomic_fetch_add(&came[0], 1, __ATOMIC_ACQ_REL);
}
static void one_stays_away(void) { patience = 100; run(three_meet); _exit(7); }
static void one_goes_away(void) { patience = 100; run(three_meet_again); _exit(7); }

static void zones(void *p) {
    long id = (long)p;
    time_t at = id & 1 ? 1719835200 : 1704110400; /* July, January */
    struct tm tm;
    wait_go();
    if (!localtime_r(&at, &tm) || !tm.tm_zone || strcmp(tm.tm_zone, id & 1 ? "SUMMERTIME" : "WINTERTIME") || tm.tm_isdst != (id & 1)) bad();
}
static void zone_names(void) {
    setenv("TZ", "WINTERTIME3SUMMERTIME,M3.5.0,M10.5.0", 1);
    run(zones);
    time_t at = 1704110400;
    struct tm *tm = localtime(&at);
    _exit(wrong || !tm || strcmp(tm->tm_zone, "WINTERTIME") ? 1 : 7);
}

/* Two names of 4000 letters, in a file of the user, which differ in each letter: the copy into the table of names takes
 * long, and the first one in the table of a process is the only one that finds it empty. The second is the first without
 * its first letter. The threads read the names once more when all have one. */
enum { LETTERS = 4000 };
static char zone_file[40];
static void write_zone(void) {
    static unsigned char b[61 + LETTERS + 2] = "TZif";
    b[35] = 1; b[39] = 2; b[42] = (LETTERS + 2) >> 8; b[43] = (LETTERS + 2) & 255;
    b[44] = 0x66;                /* March 2024 */
    b[48] = 1;                   /* from then on the second kind of time, with isdst and the name from the second letter */
    b[59] = 1; b[60] = 1;
    for (int i = 0; i <= LETTERS; i++) b[61 + i] = i & 1 ? 'S' : 'W';
    snprintf(zone_file, sizeof zone_file, "/tmp/c1-tables-%d", (int)getpid());
    FILE *f = fopen(zone_file, "w");
    if (!f || fwrite(b, 1, sizeof b, f) != sizeof b || fclose(f) || setenv("TZ", zone_file, 1)) failed = 1;
}
static int zone_right(int summer, const struct tm *tm) {
    const char *name = tm->tm_zone;
    int n = 0;
    while (name[n] == ((n + summer) & 1 ? 'S' : 'W')) n++;
    return !name[n] && n == LETTERS + 1 - summer && tm->tm_isdst == summer;
}
static void long_zones(void *p) {
    int summer = (long)p & 1;
    time_t at = summer ? 1719835200 : 1704110400; /* July, January */
    struct tm tm;
    wait_go();
    meet(1);
    int ok = localtime_r(&at, &tm) && tm.tm_zone;
    meet(2);
    if (!ok || !zone_right(summer, &tm)) bad();
}
static void long_zone_names(void) {
    run(long_zones);
    time_t at = 1704110400;
    struct tm *tm = localtime(&at);
    _exit(wrong || !tm || !zone_right(0, tm) ? 1 : 7);
}

/* A name in front of another one goes away while three threads look for the other one. */
enum { MOVES = 25, AHEAD = 8 };
extern char **environ;
static unsigned gone;
static void moves(void *p) {
    static char *list[AHEAD + 2], text[AHEAD][8];
    wait_go();
    for (int i = 0; i < MOVES; i++) {
        if (!p) {
            for (int k = 0; k < AHEAD; k++) { snprintf(text[k], sizeof text[k], "A%d=1", k); list[k] = text[k]; }
            list[AHEAD] = "C1_FIXED=value";
            list[AHEAD + 1] = 0;
            environ = list;
            gone = 0;
        }
        meet(2 * i + 1);
        if (!p) {
            for (int k = 0; k < AHEAD; k++) { char name[3] = {'A', (char)('0' + k), 0}; if (unsetenv(name)) bad(); }
            __atomic_store_n(&gone, 1, __ATOMIC_RELEASE);
        } else {
            do {
                const char *v = getenv("C1_FIXED");
                if (!v || strcmp(v, "value")) bad();
            } while (!__atomic_load_n(&gone, __ATOMIC_ACQUIRE));
        }
        meet(2 * i + 2);
    }
}
static void moved(void) {
    run(moves);
    _exit(wrong ? 1 : 7);
}

static void environment(void *p) {
    char name[32];
    wait_go();
    if ((long)p < 2) {
        for (int i = 0; i < 300; i++) {
            snprintf(name, sizeof name, "C1_T%ld_%d", (long)p, i % 40);
            if (setenv(name, "x", 1) || (i % 40 > 3 && unsetenv(name))) bad();
        }
        __atomic_fetch_add(&stop, 1, __ATOMIC_ACQ_REL);
    } else {
        while (__atomic_load_n(&stop, __ATOMIC_ACQUIRE) < 2) {
            const char *v = getenv("C1_FIXED");
            if (!v || strcmp(v, "value")) { bad(); break; }
        }
    }
}
static void variables(void) {
    char name[32];
    int left = 0;
    setenv("C1_AHEAD", "gone", 1);
    setenv("C1_FIXED", "value", 1);
    run(environment);
    for (int i = 0; i < 8; i++) {
        snprintf(name, sizeof name, "C1_T%d_%d", i / 4, i % 4);
        left += getenv(name) != 0;
    }
    _exit(wrong || left != 8 ? 1 : 7);
}

static int exit_code = 7;
/* The first failure is the last: what a broken table does takes the time of all other parts. */
static void child(const char *what, int times, void (*part)(void)) {
    for (int i = 0; i < times && !failed; i++) {
        int status = 0, got = 0, pid = fork();
        if (!pid) { if (setpgid(0, 0)) _exit(10); part(); }
        for (long end = now_ms() + 3000; pid > 0 && !got && now_ms() < end; ) if (!(got = waitpid(pid, &status, WNOHANG))) usleep(1000);
        /* A child of popen can walk a broken list for ever. No group is left when all have ended. */
        int swept = pid > 0 && (!kill(-pid, SIGKILL) || errno == ESRCH);
        if (pid > 0 && !got) { kill(pid, SIGKILL); waitpid(pid, &status, 0); }
        if (swept && got == pid && WIFEXITED(status) && WEXITSTATUS(status) == exit_code) continue;
        printf("FAIL %s: status=%x at %d\n", what, status, i);
        fflush(stdout);
        failed = 1;
    }
}

#if !defined(__aarch64__) || defined(__TAPE__)
static void pipes(void *p) {
    char cmd[32], line[32];
    wait_go();
    for (int i = 0; i < 25; i++) {
        snprintf(cmd, sizeof cmd, "echo %ld-%d; exit %d", (long)p, i, i % 5);
        FILE *f = popen(cmd, "r");
        snprintf(cmd, sizeof cmd, "%ld-%d\n", (long)p, i);
        if (!f) { bad(); continue; }
        if (!fgets(line, sizeof line, f) || strcmp(line, cmd)) bad();
        int status = pclose(f);
        if (!WIFEXITED(status) || WEXITSTATUS(status) != i % 5) bad();
    }
}
/* Each thread opens some streams and closes them in step with the others, so that the entries of one step are neighbours in
 * the table. In the list of Tape an entry that stays there after its stream is closed belongs to the next stream with the
 * same address, and pclose leaves a stream open that it does not know. */
enum { TURNS = 5, OPEN = 5 };
static void pipes_in_step(void *p) {
    char cmd[32], line[32];
    unsigned step = 0;
    wait_go();
    for (int turn = 0; turn < TURNS; turn++) {
        FILE *f[OPEN];
        for (int i = 0; i < OPEN; i++) {
            snprintf(cmd, sizeof cmd, "echo %ld-%d; exit %d", (long)p, turn * OPEN + i, i);
            if (!(f[i] = popen(cmd, "r"))) bad();
        }
        for (int i = 0; i < OPEN; i++) {
            snprintf(cmd, sizeof cmd, "%ld-%d\n", (long)p, turn * OPEN + i);
            if (f[i] && (!fgets(line, sizeof line, f[i]) || strcmp(line, cmd))) bad();
        }
        for (int i = OPEN; i--; ) {
            meet(++step);
            int status = f[i] ? pclose(f[i]) : -1;
            if (!WIFEXITED(status) || WEXITSTATUS(status) != i) bad();
        }
        meet(++step);
#ifdef __TAPE__
        if (!p) {
            FILE *none[N * OPEN];
            for (int i = 0; i < N * OPEN; i++) if (!(none[i] = fopen("/dev/null", "r"))) bad();
            for (int i = 0; i < N * OPEN; i++) {
                errno = 0;
                if (none[i] && (pclose(none[i]) != -1 || errno != ECHILD || fclose(none[i]))) bad();
            }
        }
#endif
        meet(++step);
    }
}
/* One reader has the stream while its child is quiet; the others sleep and have to be woken. */
static FILE *quiet;
static void reads_quiet(void *p) {
    char line[8];
    wait_go();
    if (!fgets(line, sizeof line, quiet) || strcmp(line, "ab\n")) bad();
}
static void streams(void) {
    run(pipes);
    quiet = popen("sleep 0.05; echo ab; echo ab; echo ab; echo ab", "r");
    if (!quiet) _exit(1);
    run(reads_quiet);
    if (pclose(quiet)) bad();
    _exit(wrong ? 1 : 7);
}
static void streams_in_step(void) {
    run(pipes_in_step);
    _exit(wrong ? 1 : 7);
}
#endif

int main(void) {
    fflush(stdout);
#if !defined(__aarch64__) || defined(__TAPE__)
    child("popen", 2, streams);
    child("popen in step", 4, streams_in_step);
#endif
    child("atexit", 40, exits);
    flag[0] = mmap(0, 4096, PROT_READ | PROT_WRITE, 1 | MAP_ANONYMOUS, -1, 0);
    for (int i = 0; i < 5 && !failed; i++) {
        child("exit", 1, exit_twice);
        if (!failed && !*flag[0]) { puts("FAIL exit: a handler did not end"); failed = 1; }
    }
    child("exit after fork", 40, exit_after_fork);
    child("zone", 50, zone_names);
    write_zone();
    child("long zone", 40, long_zone_names);
    unlink(zone_file);
    child("moved", 2, moved);
    child("environment", 10, variables);
    exit_code = 9;
    child("one stays away", 1, one_stays_away);
    child("one goes away", 1, one_goes_away);
    if (!failed) puts("C1_LINUX_TABLES PASS");
    return failed;
}
