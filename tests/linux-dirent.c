#include <dirent.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#ifdef LIBC_ENTRIES
/* Use the system stream and the Linux dirent64 wire offsets, not the
 * candidate's struct declaration or its directory implementation. */
extern void *dlopen(const char *, int);
extern void *dlsym(void *, const char *);
int main(int argc, char **argv) {
    if (argc != 2) return 2;
    void *lib = dlopen("libc.so.6", 2);
    if (!lib) return 3;
    void *(*start)(const char *) = dlsym(lib, "opendir");
    unsigned char *(*next)(void *) = dlsym(lib, "readdir64");
    int (*finish)(void *) = dlsym(lib, "closedir");
    if (!start || !next || !finish) return 4;
    void *dir = start(argv[1]);
    if (!dir) return 5;
    unsigned char *p;
    int count = 0;
    while ((p = next(dir)) != 0) {
        char *name = (char *)p + 19;
        if (!strcmp(name, ".") || !strcmp(name, "..")) continue;
        printf("%s %d %d %llu %lld\n", name, (int)p[18], (int)*(unsigned short *)(p + 16),
               *(unsigned long long *)p, *(long long *)(p + 8));
        count++;
    }
    return finish(dir) != 0 || count != 3;
}
#else
#define OFFSET(f) ((int)((char *)&a[0].f - (char *)&a[0]))
#define FIELD(f) printf(#f " %d %d\n", OFFSET(f), (int)sizeof(a[0].f))

int main(int argc, char **argv) {
    if (argc != 2) return 2;
    struct dirent a[1];
    printf("sizeof %d\n", (int)sizeof(struct dirent));
    FIELD(d_ino);
    FIELD(d_off);
    FIELD(d_reclen);
    FIELD(d_type);
    FIELD(d_name);
    memset(a, 255, sizeof a);
    printf("unsigned %d %d %d %d %d\n", a[0].d_ino > 0, a[0].d_off > 0,
           a[0].d_reclen > 0, a[0].d_type > 0, a[0].d_name[0] > 0);
    void *dir = opendir(argv[1]);
    if (!dir) return 3;
    int mask = 0;
    struct dirent *p;
    while ((p = readdir(dir)) != 0) {
        if (!strcmp(p->d_name, "plain")) mask |= 1;
        else if (!strcmp(p->d_name, "child")) mask |= 2;
        else if (!strcmp(p->d_name, "link")) mask |= 4;
        else continue;
        printf("%s %ld %ld %llu %lld\n", p->d_name, (long)p->d_type,
               (long)p->d_reclen, (unsigned long long)p->d_ino, (long long)p->d_off);
    }
    return closedir(dir) != 0 || mask != 7;
}
#endif
