#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/time.h>
#include <sys/mount.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <netinet/in.h>
#include <termios.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

#ifdef APPLE_REFERENCE
#include <netdb.h>
#define OFFSET(t,f) ((int)offsetof(struct t, f))
#else
#define OFFSET(t,f) ((int)((char *)&p->f - (char *)p))
#endif
#define RECORD(t) struct t *p = (struct t *)space; printf(#t " size %d\n", (int)sizeof(struct t))
#define F(t,f) printf(#t "." #f " %d %d\n", OFFSET(t,f), (int)sizeof(p->f))

/* Keep host writes inside aligned storage even when the candidate record is smaller. */
static long long space[512];
#ifdef PROBE_STATFS
int main(void) {
    RECORD(statfs);
    F(statfs,f_bsize); F(statfs,f_iosize); F(statfs,f_blocks); F(statfs,f_bfree);
    F(statfs,f_bavail); F(statfs,f_files); F(statfs,f_ffree);
    memset(space, 255, sizeof space);
    printf("statfs unsigned %d %d %d %d %d %d %d\n", p->f_bsize > 0, p->f_iosize > 0,
           p->f_blocks > 0, p->f_bfree > 0, p->f_bavail > 0, p->f_files > 0, p->f_ffree > 0);
    if (statfs("/", p)) return 1;
    /* Free block and inode counts vary between processes. */
    printf("statfs / %ld %ld %llu\n", (long)p->f_bsize, (long)p->f_iosize, (unsigned long long)p->f_blocks);
    return 0;
}
#else
static int lock_read(int fd) {
    RECORD(flock);
    F(flock,l_type); F(flock,l_whence); F(flock,l_start); F(flock,l_len); F(flock,l_pid);
    memset(space, 0, sizeof space);
    p->l_type = 3; /* F_WRLCK */
    int rc = fcntl(fd, 7, p); /* F_GETLK */
    printf("flock F_GETLK %d %d\n", rc, (int)p->l_type);
    return rc != 0;
}
static int resolve(const char *name, int family) {
    struct addrinfo hints;
    struct addrinfo *ai = 0;
    memset(&hints, 0, sizeof hints);
    hints.ai_family = family;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_NUMERICHOST;
    int rc = getaddrinfo(name, "12345", &hints, &ai);
    if (rc || !ai || !ai->ai_addr) {
        printf("getaddrinfo %s failed %d\n", name, rc);
        return 1;
    }
    struct sockaddr *sa = ai->ai_addr;
    unsigned char *bytes = (unsigned char *)sa;
    int port = bytes[2] * 256 + bytes[3];
    int len = family == 2 ? 16 : 28;
    printf("getaddrinfo %s %d %d %d %d %d canon_null=%d\n", name, ai->ai_family, (int)sa->sa_family,
           (int)ai->ai_addrlen, (int)sa->sa_len, port, ai->ai_canonname == 0);
    int bad = ai->ai_family != family || sa->sa_family != family || sa->sa_len != len ||
              ai->ai_addrlen != len || port != 12345 || bytes[len == 16 ? 7 : 23] != 1;
    freeaddrinfo(ai);
    return bad;
}
static int name_read(int fd) {
    memset(space, 0, sizeof space);
    unsigned int len = 128;
    return getsockname(fd, (struct sockaddr *)space, &len) != 0;
}
static int addr_read(int v4, int v6, int local) {
    int bad = name_read(v4);
    {
        RECORD(sockaddr);
        F(sockaddr,sa_family); F(sockaddr,sa_data);
        printf("sockaddr family %d\n", (int)p->sa_family);
    }
    {
        RECORD(sockaddr_in);
        F(sockaddr_in,sin_family); F(sockaddr_in,sin_port); F(sockaddr_in,sin_addr); F(sockaddr_in,sin_zero);
        printf("sockaddr_in family %d\n", (int)p->sin_family);
    }
    {
        RECORD(sockaddr_storage);
        F(sockaddr_storage,ss_family);
        printf("sockaddr_storage family %d\n", (int)p->ss_family);
    }
    bad += name_read(v6);
    {
        RECORD(sockaddr_in6);
        F(sockaddr_in6,sin6_family); F(sockaddr_in6,sin6_port); F(sockaddr_in6,sin6_flowinfo);
        F(sockaddr_in6,sin6_addr); F(sockaddr_in6,sin6_scope_id);
        printf("sockaddr_in6 family %d\n", (int)p->sin6_family);
    }
    bad += name_read(local);
    {
        RECORD(sockaddr_un);
        F(sockaddr_un,sun_family); F(sockaddr_un,sun_path);
        printf("sockaddr_un family %d\n", (int)p->sun_family);
    }
    return bad;
}
static int timeout_read(int fd) {
    RECORD(timeval);
    F(timeval,tv_sec); F(timeval,tv_usec);
    memset(space, 255, sizeof space);
    unsigned int len = 16;
    int rc = getsockopt(fd, 65535, 4102, p, &len); /* SOL_SOCKET / SO_RCVTIMEO */
    printf("timeval timeout %d %ld %ld\n", rc, (long)p->tv_sec, (long)p->tv_usec);
    return rc != 0;
}
static int tty_read(int fd) {
    RECORD(termios);
    F(termios,c_iflag); F(termios,c_oflag); F(termios,c_cflag); F(termios,c_lflag); F(termios,c_cc);
    memset(space, 0, sizeof space);
#ifdef APPLE_REFERENCE
    int rc = tcgetattr(fd, p);
#else
    int rc = ioctl(fd, 0x40487413, p); /* Darwin TIOCGETA */
#endif
    printf("termios tty %d %lu %lu %lu %lu %d\n", rc, (unsigned long)p->c_iflag,
           (unsigned long)p->c_oflag, (unsigned long)p->c_cflag, (unsigned long)p->c_lflag, (int)p->c_cc[0]);
    return rc != 0;
}
static int msg_read(int fd) {
    RECORD(msghdr);
    F(msghdr,msg_name); F(msghdr,msg_namelen); F(msghdr,msg_iov); F(msghdr,msg_iovlen);
    F(msghdr,msg_control); F(msghdr,msg_controllen); F(msghdr,msg_flags);
    char ch = 0;
    struct iovec v[1];
    v[0].iov_base = &ch;
    v[0].iov_len = 1;
    memset(space, 0, sizeof space);
    p->msg_iov = v;
    p->msg_iovlen = 1;
    p->msg_control = space + 32;
    p->msg_controllen = 128;
    int rc = recvmsg(fd, p, 0);
    printf("msghdr recv %d %d %d %d\n", rc, (int)ch, (int)p->msg_controllen, p->msg_flags);
    struct cmsghdr *c = (struct cmsghdr *)(space + 32);
    printf("cmsghdr rights %d %d %d\n", (int)c->cmsg_len, c->cmsg_level, c->cmsg_type);
    return rc != 1 || ch != 'K' || !p->msg_controllen;
}
static int dir_read(void) {
    RECORD(dirent);
    F(dirent,d_ino); F(dirent,d_seekoff); F(dirent,d_reclen);
    F(dirent,d_namlen); F(dirent,d_type); F(dirent,d_name);
    char root[] = "./abi-dir-XXXXXX";
    if (!mkdtemp(root)) return 1;
    char file[64], sub[64], linkpath[64];
    snprintf(file, sizeof file, "%s/plain", root);
    snprintf(sub, sizeof sub, "%s/sub", root);
    snprintf(linkpath, sizeof linkpath, "%s/alias", root);
    int fd = open(file, O_CREAT | O_EXCL | O_WRONLY, 0600);
    int bad = fd < 0 || close(fd) || mkdir(sub, 0700) || symlink("plain", linkpath);
    DIR *dir = opendir(root);
    int types[3] = {0}, lengths[3] = {0};
    if (dir) {
        struct dirent *entry;
        while ((entry = readdir(dir)) != 0) {
            int i;
            if (!strcmp(entry->d_name, "plain")) i = 0;
            else if (!strcmp(entry->d_name, "sub")) i = 1;
            else if (!strcmp(entry->d_name, "alias")) i = 2;
            else continue;
            types[i] = entry->d_type;
            lengths[i] = entry->d_namlen;
        }
        if (closedir(dir)) bad = 1;
    } else bad = 1;
    if (unlink(linkpath)) bad = 1;
    if (rmdir(sub)) bad = 1;
    if (unlink(file)) bad = 1;
    if (rmdir(root)) bad = 1;
    printf("dirent file dir link %d %d %d %d %d %d\n",
           types[0], lengths[0], types[1], lengths[1], types[2], lengths[2]);
    return bad || types[0] != 8 || types[1] != 4 || types[2] != 10 ||
           lengths[0] != 5 || lengths[1] != 3 || lengths[2] != 5;
}
int main(int argc, char **argv) {
    if (argc != 6) return 2;
    int bad = lock_read(atoi(argv[1]));
    bad += addr_read(atoi(argv[2]), atoi(argv[3]), atoi(argv[4]));
    bad += resolve("127.0.0.1", AF_INET);
    bad += resolve("::1", AF_INET6);
    bad += timeout_read(atoi(argv[2]));
    bad += tty_read(atoi(argv[5]));
    RECORD(cmsghdr);
    F(cmsghdr,cmsg_len); F(cmsghdr,cmsg_level); F(cmsghdr,cmsg_type);
    bad += msg_read(atoi(argv[4]));
    bad += dir_read();
    return bad != 0;
}
#endif
