/* Build the reference with native cl /DUCRT_REFERENCE before running cx. */
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#ifdef UCRT_REFERENCE
#include <sys/utime.h>
#include <stddef.h>
#define RECORD _stat64
#define QUERY _stat64
#define OFFSET(member) ((int)offsetof(struct _stat64, member))
static int prepare(const char *path) {
    struct __utimbuf64 t = {1600000000, 1700000000};
    FILE *f = fopen(path, "wb");
    if (!f || fwrite("0123456789abc", 1, 13, f) != 13 || fclose(f)) return 1;
    return _utime64(path, &t) != 0;
}
#else
#define RECORD stat
#define QUERY stat
#define OFFSET(member) ((int)((char *)&s[0].member - (char *)&s[0]))
struct cx_utimbuf64 { long long actime; long long modtime; };
extern void *LoadLibraryA(const char *);
extern void *GetProcAddress(void *, const char *);
static int prepare(const char *path) {
    struct cx_utimbuf64 t = {1600000000LL, 1700000000LL};
    FILE *f = fopen(path, "wb");
    if (!f || fwrite("0123456789abc", 1, 13, f) != 13 || fclose(f)) return 1;
    void *h = LoadLibraryA("ucrtbase.dll");
    int (*fn)(const char *, struct cx_utimbuf64 *) = h ? (int (*)(const char *, struct cx_utimbuf64 *))GetProcAddress(h, "_utime64") : 0;
    if (!fn) return 1;
    return fn(path, &t) != 0;
}
#endif
#define ROW(member) printf(#member " %d %d %lld\n", OFFSET(member), (int)sizeof(s[0].member), (long long)s[0].member)

int main(void) {
    const char *path = "win-stat-13.bin";
    struct RECORD s[1];
    if (prepare(path)) return 2;
    memset(s, 0, sizeof s);
    if (QUERY(path, &s[0])) return 3;
    printf("sizeof %d\n", (int)sizeof(struct RECORD));
    ROW(st_dev);
    ROW(st_ino);
    ROW(st_mode);
    ROW(st_nlink);
    ROW(st_uid);
    ROW(st_gid);
    ROW(st_rdev);
    ROW(st_size);
    ROW(st_atime);
    ROW(st_mtime);
    ROW(st_ctime);
#ifdef UCRT_REFERENCE
    if (s[0].st_size != 13 || s[0].st_mtime != 1700000000) return 4;
#endif
    return 0;
}
