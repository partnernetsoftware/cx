/* Same input for gcc, Apple clang, cl and the candidate. Only the owner
 * compiler supplies the independent bounds and the Win32 reference adapter. */
#include <time.h>
#include <stdlib.h>
#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#ifndef _WIN32
#include <sys/wait.h>
#endif

static FILE *raw;
static const char *mutation;
static int changed(const char *name) { return strcmp(mutation, name) == 0; }
static int valid(struct timespec *t) { return t->tv_nsec >= 0 && t->tv_nsec < 1000000000; }
static int before(struct timespec *a, struct timespec *b) {
    return a->tv_sec < b->tv_sec || (a->tv_sec == b->tv_sec && a->tv_nsec < b->tv_nsec);
}
static long long elapsed(struct timespec *a, struct timespec *b) {
    return ((long long)b->tv_sec - a->tv_sec) * 1000000000LL + b->tv_nsec - a->tv_nsec;
}
static void pair(const char *key, struct timespec *a, struct timespec *b) {
    fprintf(raw, "%s %lld %lld %lld %lld\n", key, (long long)a->tv_sec,
            (long long)a->tv_nsec, (long long)b->tv_sec, (long long)b->tv_nsec);
}

#ifdef _WIN32
#ifdef OWNER
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
typedef int clockid_t;
#define CLOCK_REALTIME 0
#define CLOCK_MONOTONIC 1
static int qpc(struct timespec *t) {
    LARGE_INTEGER n, f;
    if (!QueryPerformanceFrequency(&f) || f.QuadPart <= 0 || !QueryPerformanceCounter(&n)) return -1;
    t->tv_sec = n.QuadPart / f.QuadPart;
    t->tv_nsec = (long)((n.QuadPart % f.QuadPart) * 1.0e9 / f.QuadPart);
    fprintf(raw, "qpc %lld %lld\n", n.QuadPart, f.QuadPart);
    return 0;
}
static int clock_gettime(clockid_t id, struct timespec *t) {
    FILETIME f;
    ULARGE_INTEGER count;
    if (!t) { errno = EFAULT; return -1; }
    if (id == CLOCK_MONOTONIC) return qpc(t);
    if (id != CLOCK_REALTIME) { errno = EINVAL; return -1; }
    GetSystemTimePreciseAsFileTime(&f);
    count.LowPart = f.dwLowDateTime;
    count.HighPart = f.dwHighDateTime;
    t->tv_sec = count.QuadPart / 10000000 - 11644473600LL;
    t->tv_nsec = (long)(count.QuadPart % 10000000) * 100;
    fprintf(raw, "filetime %llu\n", count.QuadPart);
    return 0;
}
/* This is a Win32 observation, not a claim that UCRT exports nanosleep. */
static int nanosleep(const struct timespec *req, struct timespec *rem) {
    struct timespec start, end;
    if (!req) { errno = EFAULT; return -1; }
    if (req->tv_sec < 0 || req->tv_nsec < 0 || req->tv_nsec >= 1000000000) {
        errno = EINVAL; return -1;
    }
    if (req->tv_sec || qpc(&start)) return -1;
    Sleep((DWORD)((req->tv_nsec + 999999) / 1000000));
    if (qpc(&end)) return -1;
    pair("direct-Sleep", &start, &end);
    while (elapsed(&start, &end) < req->tv_nsec) {
        Sleep(1);
        if (qpc(&end)) return -1;
    }
    return 0;
}
static struct tm *gmtime_r(const time_t *s, struct tm *t) { return gmtime_s(t,s) ? NULL : t; }
static struct tm *localtime_r(const time_t *s, struct tm *t) { return localtime_s(t,s) ? NULL : t; }
#define timegm _mkgmtime64
#else
int QueryPerformanceFrequency(long long *);
int QueryPerformanceCounter(long long *);
/* Check this process's QPC epoch directly, never a different process's. */
static int qpc(struct timespec *t) {
    long long n, f;
    if (!QueryPerformanceFrequency(&f) || f <= 0 || !QueryPerformanceCounter(&n)) return -1;
    t->tv_sec = n / f;
    t->tv_nsec = (int)((n % f) * 1.0e9 / f);
    fprintf(raw, "qpc %lld %lld\n", n, f);
    return 0;
}
#endif
#endif

/* Both records have signed fields. Poison the entire object before assignment
 * so a read of a 32-bit field as a 64-bit slot is visible on Windows. */
static int abi(void) {
    struct timespec s[2];
    clock_t c[2];
    time_t t[2];
    clockid_t id[2];
    memset(s, 0x5a, sizeof s);
    s[0].tv_sec = -1; s[0].tv_nsec = -1;
    c[0] = (clock_t)-1; t[0] = (time_t)-1; id[0] = (clockid_t)-1;
    printf("time:%d,%d,%d,%d;clock:%d,%d,%d,%d;id:%d,%d,%d,%d;",
           (int)sizeof(time_t), (int)_Alignof(time_t), t[0] < 0, (int)((char *)&t[1] - (char *)t),
           (int)sizeof(clock_t), (int)_Alignof(clock_t), c[0] < 0, (int)((char *)&c[1] - (char *)c),
           (int)sizeof(clockid_t), (int)_Alignof(clockid_t), id[0] < 0, (int)((char *)&id[1] - (char *)id));
    printf("record:%d,%d,%d;sec:%d,%d,%d;nsec:%d,%d,%d;",
           (int)sizeof(struct timespec), (int)_Alignof(struct timespec), (int)((char *)&s[1] - (char *)s),
           (int)((char *)&s[0].tv_sec - (char *)s), (int)sizeof(s[0].tv_sec), s[0].tv_sec < 0,
           (int)((char *)&s[0].tv_nsec - (char *)s), (int)sizeof(s[0].tv_nsec), s[0].tv_nsec < 0);
    printf("ids:%d,%d;units:%lld;", (int)CLOCK_REALTIME, (int)CLOCK_MONOTONIC, (long long)CLOCKS_PER_SEC);
#ifndef _WIN32
    printf("process:%d;", (int)CLOCK_PROCESS_CPUTIME_ID);
#endif
    fprintf(raw,"clock-failure %lld\n", (long long)c[0]);
    return 0;
}

typedef struct tm *(*calendar_fn)(const time_t *);
typedef char *(*ctime_fn)(const time_t *);
typedef time_t (*time_fn)(time_t *);
typedef clock_t (*clock_fn)(void);
static int calendar(time_t value, int year) {
    struct tm utc, local;
    char text[80];
    calendar_fn gm = gmtime;
    calendar_fn lt = localtime;
    ctime_fn ct = ctime;
    if (!gmtime(&value) || !gm(&value) || gm(&value)->tm_year != year - 1900) return 0;
    if (gmtime_r(&value, &utc) != &utc || utc.tm_year != year - 1900 || timegm(&utc) != value) return 0;
    if (!localtime(&value) || !lt(&value) || localtime_r(&value, &local) != &local) return 0;
    if (lt(&value)->tm_year != local.tm_year || mktime(&local) != value) return 0;
    if (strftime(text, sizeof text, "%Y", &utc) != 4 || atoi(text) != year) return 0;
    if (!asctime(&local) || strlen(asctime(&local)) != 25) return 0;
    strcpy(text, asctime(&local));
    return ctime(&value) && !strcmp(text, ctime(&value)) && ct(&value) && !strcmp(text, ct(&value));
}

static int wall_time(void) {
    time_fn get = time;
    double (*difference)(time_t,time_t) = difftime;
    time_t v[3] = { 0x1234567887654321LL, -1, 0x2345678912345678LL };
    time_t r = time(&v[1]);
    if (r == -1 || r != v[1]) return 11;
    time_t n = get(NULL);
    time_t p = get(&v[1]);
    time_t z = time(NULL);
    fprintf(raw, "time %lld %lld %lld %lld\n", (long long)r, (long long)n, (long long)p, (long long)z);
    if (n == -1 || p == -1 || z == -1 || p != v[1] || v[0] != 0x1234567887654321LL ||
        v[2] != 0x2345678912345678LL) return 10;
    printf("store:1;null:1;guard:1;");
    if (!calendar(2147483647LL,2038) || !calendar(2147483648LL,2038) || !calendar(4294967297LL,2106)) return 12;
    printf("boundary:2038;calendar:2106;");
    time_t hi = 9223372036854775807LL, lo = -hi - 1;
    /* UCRT rejects negative time_t in difftime. Use independent mathematical
     * constants there; never feed it inputs outside its documented range. */
#if defined(OWNER) && defined(_WIN32)
    if (difference(4294967297LL,4294967296LL) != 1.0) return 13;
#else
    if (difftime(hi, lo) != 18446744073709551616.0 || difference(lo,hi) != -18446744073709551616.0 ||
        difference(hi,hi-1) != 1.0 || difftime(lo,lo+1) != -1.0) return 13;
#endif
    printf("difftime:1;");
    return 0;
}

static volatile unsigned int work;
static int ticks(void) {
    clock_fn read_ticks = clock;
    struct timespec a, b;
    clock_t start, current;
    int i;
#ifndef _WIN32
    if (clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &a)) return 14;
#else
    if (qpc(&a)) return 14;
#endif
    start = clock();
    current = start;
    for (i = 0; i < 4096 && current == start; i++) {
        int j;
        for (j = 0; j < 16384; j++) work = work * 1664525u + 1013904223u;
        current = read_ticks();
    }
    fprintf(raw,"ticks %lld %lld %d\n", (long long)start, (long long)current, i);
    if (start == (clock_t)-1 || current == (clock_t)-1 || current <= start) return 15;
#ifdef _WIN32
    struct timespec req = {0,50000000};
    if (nanosleep(&req,0)) return 16;
    current = read_ticks();
    if (qpc(&b) || current == (clock_t)-1) return 16;
    long long delta = ((long long)current - start) * 1000000LL;
    long long real = elapsed(&a,&b);
    fprintf(raw,"elapsed %lld %lld\n",delta,real);
    if (delta < real - 32000000LL || delta > real + 32000000LL) return 16;
    printf("basis:elapsed;");
#else
    if (clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &b)) return 16;
    long long lower = ((long long)a.tv_sec * 1000000000LL + a.tv_nsec) * CLOCKS_PER_SEC / 1000000000LL;
    long long upper = ((long long)b.tv_sec * 1000000000LL + b.tv_nsec) * CLOCKS_PER_SEC / 1000000000LL;
    fprintf(raw,"cpu %lld %lld\n",lower,upper);
    if ((long long)start < lower-2 || (long long)current > upper+2) return 16;
    printf("basis:process;");
#endif
    printf("progress:1;failure-sentinel:1;");
    return 0;
}

static int sample(clockid_t id, struct timespec *out, int i) {
    int (*read_clock)(clockid_t,struct timespec *) = clock_gettime;
    if (changed("error") && i == 500) return -1;
    if (changed("swap")) id = id == CLOCK_MONOTONIC ? CLOCK_REALTIME : CLOCK_MONOTONIC;
    if (changed("wall")) id = CLOCK_REALTIME;
    int rc = i % 2 ? read_clock(id,out) : clock_gettime(id,out);
    if (rc) return rc;
    if (changed("constant")) { out->tv_sec = 1; out->tv_nsec = 0; }
    if (changed("backward") && i == 500) out->tv_sec -= 2;
    return 0;
}

static int monotonic(void) {
    struct timespec s[3], prev, first, last, after;
    struct timespec delay = {0,1000000};
    memset(s,0x5a,sizeof s);
#ifdef _WIN32
    struct timespec lo, hi;
    if (qpc(&lo)) return 20;
#endif
    for (int i = 0; i < 1000; i++) {
        if (sample(CLOCK_MONOTONIC,&s[1],i)) return 21;
        fprintf(raw,"read %d %lld %lld\n", i, (long long)s[1].tv_sec, (long long)s[1].tv_nsec);
        if (!valid(&s[1])) return 22;
        if (i && before(&s[1],&prev)) return 23;
        if (!i) first = s[1];
        prev = s[1];
    }
    last = prev;
    if (nanosleep(&delay,0) || sample(CLOCK_MONOTONIC,&after,1000) || !valid(&after)) return 21;
    if (!before(&last,&after)) return 24;
    pair("monotonic", &first, &after);
#ifdef _WIN32
    if (qpc(&hi) || before(&first,&lo) || before(&hi,&after)) return 25;
#endif
    if (s[0].tv_sec != 0x5a5a5a5a5a5a5a5aLL || s[2].tv_sec != 0x5a5a5a5a5a5a5a5aLL) return 26;
    errno = 0;
    int rc = clock_gettime((clockid_t)9999,&s[1]);
    int err = errno;
    fprintf(raw,"invalid %d %d\n",rc,err);
    if (rc != -1 || err != EINVAL) return 27;
    printf("reads:1000;pairs:999;range:1;advance:1;invalid:EINVAL;");
    return 0;
}

static int realtime(void) {
    struct timespec a,b;
    if (sample(CLOCK_REALTIME,&a,0) || sample(CLOCK_REALTIME,&b,1)) return 30;
    pair("realtime", &a,&b);
    if (!valid(&a) || !valid(&b)) return 31;
    if (before(&b,&a)) return 32;
    printf("epoch:unix;range:1;");
    return 0;
}

static int sleep_case(long long sec, int ns, int alias, int expected) {
    int (*sleep_fn)(const struct timespec *,struct timespec *) = nanosleep;
    struct timespec req;
    req.tv_sec = sec; req.tv_nsec = ns;
    errno = 0;
    int rc = alias ? sleep_fn(&req,&req) : nanosleep(&req,NULL);
    int err = errno;
    fprintf(raw,"request %lld %d alias=%d rc=%d errno=%d\n",sec,ns,alias,rc,err);
    return expected ? rc == -1 && err == expected : rc == 0;
}
static int sleeping(void) {
    struct timespec a,b,req = {0,50000000};
    errno = 0;
    if (clock_gettime(CLOCK_MONOTONIC,&a)) return 40;
    int rc = nanosleep(&req,NULL);
    int err = errno;
    if (clock_gettime(CLOCK_MONOTONIC,&b)) return 40;
    fprintf(raw,"request 0 50000000 alias=0 rc=%d errno=%d\n",rc,err);
    pair("sleep", &a, &b);
    long long ns = elapsed(&a,&b);
    fprintf(raw,"elapsed-ns %lld\n",ns);
    if (rc || !valid(&a) || !valid(&b)) return 41;
    if (ns < 50000000) return 42;
    if (ns > 500000000) return 43;
    if (!sleep_case(0,0,0,0) || !sleep_case(0,1,1,0) || !sleep_case(-1,0,0,EINVAL) ||
        !sleep_case(0,-1,1,EINVAL) || !sleep_case(0,1000000000,0,EINVAL)) return 44;
    printf("min-ns:50000000;max-ns:500000000;zero:1;alias:1;invalid:3;");
    return 0;
}

static int command(const char *cmd, int want) {
    int (*run)(const char *) = system;
    int rc;
    if (changed("fake")) rc = 0;
    else if (want == 127 && changed("unstarted")) {
        /* A shell-start failure can have the very same status as exit 127. */
#ifdef _WIN32
        rc = 127;
#else
        rc = 127 * 256;
#endif
    } else rc = run(cmd);
    fprintf(raw,"command %s %d\n",cmd,rc);
#ifdef _WIN32
    int ok = rc == want;
#else
    int ok = rc == want * 256 && WIFEXITED(rc) && WEXITSTATUS(rc) == want;
#endif
    if (!ok) return 0;
    printf("exit%d:%d;",want,rc);
    return !fflush(stdout);
}
static int commands(void) {
    int shell = system(NULL);
    fprintf(raw,"processor %d\n",shell);
    if (!shell) return 50;
#ifdef _WIN32
    if (!command("exit /b 7",7)) return 51;
    if (!command("fixture.exe \"two words\"",0)) return 52;
    if (!command("fixture.exe marker",127)) return 53;
#else
    if (!command("exit 7",7)) return 51;
    if (!command("./fixture.exe 'two words'",0)) return 52;
    if (!command("./fixture.exe marker",127)) return 53;
#endif
    FILE *m = fopen("started.bin","rb");
    if (!m || fgetc(m) != 'Y' || fgetc(m) != EOF || fclose(m) || remove("started.bin")) return 54;
    printf("processor:1;started:127;");
    return 0;
}

int main(int argc, char **argv) {
    if (argc != 4) return 2;
    raw = fopen(argv[2],"wb");
    if (!raw) return 3;
    mutation = argv[3];
    int rc = 2;
    if (!strcmp(argv[1],"abi")) rc = abi();
    if (!strcmp(argv[1],"time")) rc = wall_time();
    if (!strcmp(argv[1],"clock")) rc = ticks();
    if (!strcmp(argv[1],"monotonic")) rc = monotonic();
    if (!strcmp(argv[1],"realtime")) rc = realtime();
    if (!strcmp(argv[1],"nanosleep")) rc = sleeping();
    if (!strcmp(argv[1],"system")) rc = commands();
#ifdef OWNER
    if (!strcmp(argv[1],"stamp")) {
        struct timespec a,b;
        if (clock_gettime(CLOCK_REALTIME,&a) || !valid(&a)) return 4;
#ifdef _WIN32
        b = a;
#else
        if (clock_gettime(CLOCK_MONOTONIC,&b) || !valid(&b)) return 4;
#endif
        pair("stamp",&a,&b);
        rc = 0;
    }
#endif
    fprintf(raw,"result %d\n",rc);
    if (fclose(raw)) return 5;
    return rc;
}
