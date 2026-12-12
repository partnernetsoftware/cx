#include <dirent.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#ifdef HOST_REFERENCE
#define OFFSET(f) ((int)offsetof(struct dirent, f))
#else
#define OFFSET(f) ((int)((char *)&a[0].f - (char *)&a[0]))
#endif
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
