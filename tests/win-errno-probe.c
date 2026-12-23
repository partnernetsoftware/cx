/* Native Windows proof for per-thread errno (plans/threads-design.md, C1a, condition B).  It asks two things of
 * the UCRT itself, through _errno():
 *   last-error  _errno() keeps GetLastError, also as the first UCRT call of a new thread, where the UCRT may
 *               allocate its per-thread data, and after a real failure of CreateFileA;
 *   isolation   two CreateThread workers and the main thread each have an errno of their own, which starts at 0
 *               and never shows a value of another thread while all of them write.  The three addresses are
 *               compared first, with all threads alive; only when they differ does any thread write, so a shared
 *               errno is reported without a data race.
 * Usage: win-errno-probe [name]   With "name" it uses the word errno in place of _errno(): the state of the
 * compiler, not of the UCRT.
 * One line per fact, then "WIN_ERRNO PASS" and status 0, or "WIN_ERRNO FAIL bad=N" and status 1.  A thread that
 * does not answer in time ends the process at once with status 3: it may still use the stack of main.
 * Two controls must fail: -DPROBE_CLOBBER (the accessor changes the last error) and -DPROBE_SHARED (one errno
 * for all threads).  Everything comes from kernel32.dll and ucrtbase.dll by GetProcAddress, so each compiler asks
 * the same UCRT; a reference compiler must link it as a DLL (/MD).  No <windows.h>: cx, clang-cl and gcc-style compilers all build this file. */
#include <errno.h>
#include <stdio.h>
#include <string.h>

extern void *LoadLibraryA(const char *);
extern void *GetProcAddress(void *, const char *);

typedef void *(*create_thread_fn)(void *, unsigned long long, unsigned int (*)(void *), void *, unsigned int, unsigned int *);
typedef unsigned int (*wait_fn)(void *, unsigned int);
typedef int (*exit_code_fn)(void *, unsigned int *);
typedef int (*close_fn)(void *);
typedef unsigned int (*get_last_fn)(void);
typedef void (*set_last_fn)(unsigned int);
typedef void (*sleep_fn)(unsigned int);
typedef unsigned long long (*ticks_fn)(void);
typedef int (*terminate_fn)(void *, unsigned int);
typedef int *(*errno_fn)(void);
typedef int (*path_fn)(const char *);
typedef void *(*create_file_fn)(const char *, unsigned int, unsigned int, void *, unsigned int, unsigned int, void *);

static create_thread_fn create_thread;
static wait_fn wait_one;
static exit_code_fn exit_code;
static close_fn close_handle;
static get_last_fn get_last;
static set_last_fn set_last;
static sleep_fn sleep_ms;
static ticks_fn ticks;
static terminate_fn terminate;
static create_file_fn create_file;
static errno_fn crt_errno;
static path_fn crt_unlink, crt_mkdir;
static int by_name, bad;

enum { THREADS = 64, ROUNDS = 20000, MARK = 0x1234, FILE_NOT_FOUND = 2, TIME_LIMIT = 20000 };
static const char missing[] = "cx-errno-probe-missing";

static int *cell(void) {
#if defined(PROBE_CLOBBER)
    int *p = crt_errno();
    set_last(0);
    return p;
#elif defined(PROBE_SHARED)
    static int shared;
    return &shared;
#else
    return by_name ? &errno : crt_errno();
#endif
}

/* What one thread saw.  A worker fills this in before it makes any other call to the UCRT. */
struct First { unsigned int marked, failed; int start; int *where; };

static void look(struct First *f, int failure_first) {
    if (failure_first) {
        create_file(missing, 0x80000000u, 7, 0, 3, 0, 0); /* GENERIC_READ, share all, OPEN_EXISTING */
        f->where = cell();
        f->failed = get_last();
        set_last(MARK);
        f->where = cell();
        f->marked = get_last();
    } else {
        set_last(MARK);
        f->where = cell();
        f->marked = get_last();
        create_file(missing, 0x80000000u, 7, 0, 3, 0, 0);
        f->where = cell();
        f->failed = get_last();
    }
    f->start = *f->where;
}

struct FirstArg { struct First seen; int failure_first; };
static unsigned int first_worker(void *arg) {
    struct FirstArg *a = arg;
    look(&a->seen, a->failure_first);
    return 7;
}

/* Ends the process without a return to a caller whose locals a live thread may still use. */
static void give_up(const char *what) {
    printf("WIN_ERRNO FAIL timeout: %s\n", what);
    fflush(stdout);
    terminate((void *)-1LL, 3); /* GetCurrentProcess() */
    for (;;) sleep_ms(1000);
}

/* 1 when the thread ended by itself with status WANT */
static int join(void *thread, unsigned int want) {
    unsigned int code = 0;
    if (!thread) return 0;
    if (wait_one(thread, TIME_LIMIT) != 0) give_up("a thread did not end");
    int ok = exit_code(thread, &code) && code == want;
    close_handle(thread);
    return ok;
}

static void fact(const char *name, int got, int want) {
    if (got != want) bad++;
    printf("%s %d/%d%s\n", name, got, want, got == want ? "" : " FAIL");
}

static void last_error(void) {
    struct First f;
    memset(&f, 0, sizeof f);
    look(&f, 0);
    fact("last-error main", (f.marked == MARK) + (f.failed == FILE_NOT_FOUND), 2);
    int ended = 0, marked = 0, failed = 0, zero = 0;
    for (int i = 0; i < THREADS; i++) {
        struct FirstArg a;
        memset(&a, 0, sizeof a);
        a.seen.start = -1;
        a.failure_first = i % 2;
        *cell() = 77;
        ended += join(create_thread(0, 0, first_worker, &a, 0, 0), 7);
        marked += a.seen.marked == MARK;
        failed += a.seen.failed == FILE_NOT_FOUND;
        zero += a.seen.start == 0;
        if (i < 2) printf("first use %s: after SetLastError(0x1234) %u, after CreateFileA %u, errno %d\n",
                          i ? "CreateFileA" : "SetLastError", a.seen.marked, a.seen.failed, a.seen.start);
    }
    fact("threads ended", ended, THREADS);
    fact("last-error new thread, SetLastError", marked, THREADS);
    fact("last-error new thread, CreateFileA", failed, THREADS);
    fact("errno of a new thread is 0", zero, THREADS);
}

struct Worker { int id, own_wrong, call_wrong, moved; int *where; };
enum { HOLD, WRITE, STOP };
static int ready, order; /* only through __atomic */

static unsigned int isolation_worker(void *arg) {
    struct Worker *w = arg;
    int id = w->id, now;
    w->where = cell();
    __atomic_fetch_add(&ready, 1, __ATOMIC_ACQ_REL);
    while ((now = __atomic_load_n(&order, __ATOMIC_ACQUIRE)) == HOLD) sleep_ms(0);
    for (int i = 0; now == WRITE && i < ROUNDS; i++) {
        int mine = id * 1000000 + i, *p = cell();
        if (p != w->where) { w->moved++; break; } /* not known to be this thread's own: do not touch it */
        *p = mine;
        if (i % 64 == 0) sleep_ms(0);
        for (volatile int spin = 0; spin < 20; spin++) {}
        p = cell();
        if (p != w->where) { w->moved++; break; }
        w->own_wrong += *p != mine;
        if (i % 100 == 0) {
            /* the UCRT writes errno itself: ENOENT here, EEXIST in the other worker */
            int want = id == 1 ? ENOENT : EEXIST, r = id == 1 ? crt_unlink(missing) : crt_mkdir(".");
            if (r != -1 || *crt_errno() != want || (by_name && *p != want)) w->call_wrong++;
        }
    }
    return (unsigned int)id;
}

static void isolation(void) {
    struct Worker w[2];
    void *t[2];
    memset(w, 0, sizeof w);
    int *mine = cell(), started = 0, ended = 0, main_wrong = 0, main_moved = 0, differ = 0;
    for (int i = 0; i < 2; i++) {
        w[i].id = i + 1;
        t[i] = create_thread(0, 0, isolation_worker, &w[i], 0, 0);
        started += t[i] != 0;
    }
    fact("workers started", started, 2);
    if (started == 2) {
        unsigned long long from = ticks();
        while (__atomic_load_n(&ready, __ATOMIC_ACQUIRE) < 2) {
            if (ticks() - from > TIME_LIMIT) give_up("the workers were not ready");
            sleep_ms(1);
        }
        differ = (w[0].where != w[1].where) + (w[0].where != mine) + (w[1].where != mine);
        fact("addresses differ", differ, 3);
    }
    if (differ == 3) {
        *mine = 500;
        __atomic_store_n(&order, WRITE, __ATOMIC_RELEASE);
        for (int i = 0; i < ROUNDS; i++) {
            int *p = cell();
            if (p != mine) { main_moved++; break; }
            main_wrong += *p != 500 + i;
            *p = 500 + i + 1;
            if (i % 64 == 0) sleep_ms(0);
        }
    } else {
        __atomic_store_n(&order, STOP, __ATOMIC_RELEASE);
    }
    for (int i = 0; i < 2; i++) ended += join(t[i], (unsigned int)(i + 1));
    fact("workers ended", ended, 2);
    if (differ != 3) { puts("no thread wrote: the addresses are not known to differ"); return; }
    fact("errno overwritten in main", main_wrong, 0);
    fact("errno overwritten in worker 1", w[0].own_wrong, 0);
    fact("errno overwritten in worker 2", w[1].own_wrong, 0);
    fact("errno of a failed UCRT call wrong", w[0].call_wrong + w[1].call_wrong, 0);
    fact("address moved", main_moved + w[0].moved + w[1].moved, 0);
}

int main(int argc, char **argv) {
    void *k = LoadLibraryA("kernel32.dll"), *u = LoadLibraryA("ucrtbase.dll");
    if (!k || !u) { puts("WIN_ERRNO FAIL libraries"); return 2; }
    create_thread = (create_thread_fn)GetProcAddress(k, "CreateThread");
    wait_one = (wait_fn)GetProcAddress(k, "WaitForSingleObject");
    exit_code = (exit_code_fn)GetProcAddress(k, "GetExitCodeThread");
    close_handle = (close_fn)GetProcAddress(k, "CloseHandle");
    get_last = (get_last_fn)GetProcAddress(k, "GetLastError");
    set_last = (set_last_fn)GetProcAddress(k, "SetLastError");
    sleep_ms = (sleep_fn)GetProcAddress(k, "Sleep");
    ticks = (ticks_fn)GetProcAddress(k, "GetTickCount64");
    terminate = (terminate_fn)GetProcAddress(k, "TerminateProcess");
    create_file = (create_file_fn)GetProcAddress(k, "CreateFileA");
    crt_errno = (errno_fn)GetProcAddress(u, "_errno");
    crt_unlink = (path_fn)GetProcAddress(u, "_unlink");
    crt_mkdir = (path_fn)GetProcAddress(u, "_mkdir");
    if (!create_thread || !wait_one || !exit_code || !close_handle || !get_last || !set_last || !sleep_ms || !ticks || !terminate ||
        !create_file || !crt_errno || !crt_unlink || !crt_mkdir) {
        puts("WIN_ERRNO FAIL imports");
        return 2;
    }
    by_name = argc > 1 && !strcmp(argv[1], "name");
    printf("WIN_ERRNO asks %s\n", by_name ? "errno" : "_errno()");
    last_error();
    isolation();
    if (bad) printf("WIN_ERRNO FAIL bad=%d\n", bad);
    else puts("WIN_ERRNO PASS");
    fflush(stdout);
    return bad != 0;
}
