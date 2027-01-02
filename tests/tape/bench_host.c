#pragma cx module bench_host
#pragma cx export bench_shared
#pragma cx export bench_elapsed
#pragma cx export bench_parallel
#pragma cx export bench_geomean
#pragma cx export bench_cpu_model
#pragma cx export bench_telemetry
#pragma cx export now_ns
/* Blocking wait avoids rounding samples to a polling interval. */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/mman.h>

void *bench_shared(size_t bytes) {
    void *p = mmap(NULL, bytes, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    return p == MAP_FAILED ? NULL : p;
}

void bench_cpu_model(char model[512]) {
    char line[512];
    strcpy(model, "unavailable");
    FILE *f = fopen("/proc/cpuinfo", "r");
    if (!f) return;
    while (fgets(line, sizeof line, f)) {
        if (strncmp(line, "model name", 10)) continue;
        char *p = strchr(line, ':');
        if (!p) continue;
        p += 1 + strspn(p + 1, " \t");
        p[strcspn(p, "\r\n")] = 0;
        if (!*p) continue;
        for (char *q = p; *q; q++) if (*q == '\t') *q = ' ';
        strcpy(model, p);
        break;
    }
    fclose(f);
}

/* System-wide counters, not time attributable to the benchmark process. */
void bench_telemetry(const char *phase) {
    FILE *f = fopen("/proc/stat", "r");
    char row[512];
    unsigned long long steal;
    int ok = f && fgets(row, sizeof row, f) &&
             sscanf(row, "cpu %*s %*s %*s %*s %*s %*s %*s %llu", &steal) == 1;
    if (f) fclose(f);
    printf("TAPE_CPU phase=%s steal_ticks=", phase);
    if (ok) printf("%llu\n", steal);
    else puts("unavailable");
    fflush(stdout);
}

long now_ns(void) {
    struct timespec ts;
    if (clock_gettime(CLOCK_MONOTONIC, &ts)) return -1;
    return ts.tv_sec * 1000000000L + ts.tv_nsec;
}

long bench_elapsed(char *bin, int fd) {
    char *av[] = {"timeout", "15s", bin, NULL};
    int st = 0;
    long start = now_ns();
    int pid = fork();
    if (!pid) {
        if (dup2(fd, STDOUT_FILENO) >= 0) execvp(av[0], av);
        _exit(127);
    }
    if (pid < 0 || waitpid(pid, &st, 0) != pid) return 0;
    long end = now_ns();
    if (st || start < 0 || end <= start) return 0;
    return end - start;
}

int bench_parallel(int count, void *(*lane)(void *)) {
    int pids[count];
    int started = 0;
    for (; started < count; started++) {
        int pid = fork();
        if (!pid) _exit(lane(&started) != NULL);
        if (pid < 0) break;
        pids[started] = pid;
    }
    int rc = started != count;
    for (int j = 0; j < started; j++) {
        int st = 0;
        if (waitpid(pids[j], &st, 0) != pids[j] || st) rc = 1;
    }
    return rc;
}

double bench_geomean(double product, int count) {
    return pow(product, 1.0 / count);
}
