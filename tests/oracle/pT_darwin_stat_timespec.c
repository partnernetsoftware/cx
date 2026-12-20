#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

int main(void) {
#ifdef _WIN32
    printf("skip-win\n");
    return 0;
#else
    struct stat st;
    if (stat(".", &st) != 0) return 1;
#ifdef __APPLE__
    struct stat s2;
    memset(&s2, 0, sizeof(s2));
    s2.st_atimespec.tv_sec = 1001;
    s2.st_atimespec.tv_nsec = 111;
    s2.st_mtimespec.tv_sec = 2002;
    s2.st_mtimespec.tv_nsec = 222;
    s2.st_ctimespec.tv_sec = 3003;
    s2.st_ctimespec.tv_nsec = 333;
    printf("dir=%d sz=%zu a=%d m=%d c=%d pos=%d syn=%ld:%ld,%ld:%ld,%ld:%ld\n",
           S_ISDIR(st.st_mode) ? 1 : 0, sizeof(st),
           (st.st_atimespec.tv_sec == st.st_atime &&
            st.st_atimespec.tv_nsec >= 0 && st.st_atimespec.tv_nsec < 1000000000L) ? 1 : 0,
           (st.st_mtimespec.tv_sec == st.st_mtime &&
            st.st_mtimespec.tv_nsec >= 0 && st.st_mtimespec.tv_nsec < 1000000000L) ? 1 : 0,
           (st.st_ctimespec.tv_sec == st.st_ctime &&
            st.st_ctimespec.tv_nsec >= 0 && st.st_ctimespec.tv_nsec < 1000000000L) ? 1 : 0,
           (st.st_mtimespec.tv_sec > 0 && st.st_atimespec.tv_sec > 0 &&
            st.st_ctimespec.tv_sec > 0) ? 1 : 0,
           (long)s2.st_atime, (long)s2.st_atimespec.tv_nsec,
           (long)s2.st_mtime, (long)s2.st_mtimespec.tv_nsec,
           (long)s2.st_ctime, (long)s2.st_ctimespec.tv_nsec);
#else
    printf("dir=%d sz=%zu a=%d m=%d c=%d pos=%d\n",
           S_ISDIR(st.st_mode) ? 1 : 0, sizeof(st),
           st.st_atime > 0 ? 1 : 0,
           st.st_mtime > 0 ? 1 : 0,
           st.st_ctime > 0 ? 1 : 0,
           (st.st_mtime > 0 && st.st_atime > 0 && st.st_ctime > 0) ? 1 : 0);
#endif
    return 0;
#endif
}
