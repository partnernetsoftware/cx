/* Host measurement only. Keep pthread and spawn ABI out of the compiler
 * under test. Blocking wait avoids rounding samples to a polling interval. */
#include <math.h>
#include <pthread.h>
#include <spawn.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <sys/wait.h>
#include <unistd.h>

/* System-wide counters, not time attributable to the benchmark process. */
void bench_telemetry(const char *phase) {
    if (!strcmp(phase, "before")) {
        char line[512];
        const char *model = "unavailable";
        FILE *f = fopen("/proc/cpuinfo", "r");
        if (f) {
            while (fgets(line, sizeof line, f)) {
                if (strncmp(line, "model name", 10)) continue;
                char *p = strchr(line, ':');
                if (!p) continue;
                p++;
                p += strspn(p, " \t");
                p[strcspn(p, "\r\n")] = 0;
                if (*p) { model = p; break; }
            }
            fclose(f);
        }
        printf("TAPE_CPU online_cpus=%ld ticks_per_s=%ld model_name=\"%s\"\n",
               sysconf(_SC_NPROCESSORS_ONLN), sysconf(_SC_CLK_TCK), model);
    }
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

static long now_ns(void) {
    struct timespec ts;
    if (clock_gettime(CLOCK_MONOTONIC, &ts)) return -1;
    return ts.tv_sec * 1000000000L + ts.tv_nsec;
}

long bench_elapsed(char *bin, int fd) {
    posix_spawn_file_actions_t fa;
    if (posix_spawn_file_actions_init(&fa)) return 0;
    char *av[] = {"timeout", "15s", bin, NULL};
    pid_t pid;
    int st = 0;
    int err = posix_spawn_file_actions_adddup2(&fa, fd, STDOUT_FILENO);
    long start = now_ns();
    if (!err) err = posix_spawnp(&pid, av[0], &fa, NULL, av, environ);
    if (!err && waitpid(pid, &st, 0) != pid) err = 1;
    long end = now_ns();
    posix_spawn_file_actions_destroy(&fa);
    if (err || !WIFEXITED(st) || WEXITSTATUS(st) || start < 0 || end <= start) return 0;
    return end - start;
}

int bench_parallel(int count, void *(*lane)(void *)) {
    pthread_t threads[count];
    int ids[count], started = 0;
    for (; started < count; started++) {
        ids[started] = started;
        if (pthread_create(&threads[started], NULL, lane, &ids[started])) break;
    }
    int rc = started != count;
    for (int j = 0; j < started; j++) {
        void *error = NULL;
        if (pthread_join(threads[j], &error) || error) rc = 1;
    }
    return rc;
}

double bench_geomean(double product, int count) {
    return pow(product, 1.0 / count);
}
