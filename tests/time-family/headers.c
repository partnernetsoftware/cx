#ifndef TIME_ONLY
#include <stdlib.h>
#include <stdlib.h>
#endif
#ifndef STDLIB_ONLY
#include <time.h>
#include <time.h>
#endif
#ifdef CONFLICT
int time(int *);
#endif
#ifdef UNDECLARED
int main(void) { return cx_time_unknown(); }
#else
int main(void) {
#ifndef STDLIB_ONLY
    int mono_id = CLOCK_MONOTONIC;
    int wall_id = CLOCK_REALTIME;
#ifdef __APPLE__
    if (mono_id != 6 || wall_id != 0) return 1;
#else
    if (mono_id != 1 || wall_id != 0) return 1;
#endif
#ifndef UNUSED
    struct tm *(*calendar)(const time_t *) = gmtime;
    char *(*describe)(const time_t *) = ctime;
    time_t epoch = 0;
    if (!calendar(&epoch) || !describe(&epoch)) return 4;
    time_t (*now)(time_t *) = time;
    clock_t (*cpu)(void) = clock;
    int (*get)(clockid_t,struct timespec *) = clock_gettime;
    int (*rest)(const struct timespec *,struct timespec *) = nanosleep;
    struct timespec a, b = {0,0};
    if (now(0) == (time_t)-1 || cpu() == (clock_t)-1 || get(mono_id,&a) || rest(&b,0)) return 2;
#endif
#endif
#if !defined(TIME_ONLY) && !defined(UNUSED)
    int (*shell)(const char *) = system;
    if (!shell(0)) return 3;
#endif
    return 0;
}
#endif
