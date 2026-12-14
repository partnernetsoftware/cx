/* expected: every name below is defined on every target, as on lnx/x86_64 and osx/x86_64.
   observed (0.5.126 and 0.5.127): first unresolved name is reported. Build one name with
   -D ONLY_<NAME>=1, or all with -D ALL=1. Comment after each line: lnx/arm64 osx/arm64 (1 ok, 0 missing). */
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <poll.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/mman.h>
#include <netdb.h>
#include <unistd.h>
int main(void) {
    long v = 0;
#if defined(ALL) || defined(ONLY_EAI_NONAME)
    v += (long)(EAI_NONAME); /* 0 0 */
#endif
#if defined(ALL) || defined(ONLY_F_OK)
    v += (long)(F_OK); /* 1 0 */
#endif
#if defined(ALL) || defined(ONLY_F_RDLCK)
    v += (long)(F_RDLCK); /* 1 0 */
#endif
#if defined(ALL) || defined(ONLY_F_SETLK)
    v += (long)(F_SETLK); /* 1 0 */
#endif
#if defined(ALL) || defined(ONLY_F_SETLKW)
    v += (long)(F_SETLKW); /* 1 0 */
#endif
#if defined(ALL) || defined(ONLY_F_UNLCK)
    v += (long)(F_UNLCK); /* 1 0 */
#endif
#if defined(ALL) || defined(ONLY_F_WRLCK)
    v += (long)(F_WRLCK); /* 1 0 */
#endif
#if defined(ALL) || defined(ONLY_IPPROTO_TCP)
    v += (long)(IPPROTO_TCP); /* 0 0 */
#endif
#if defined(ALL) || defined(ONLY_MAP_ANON)
    v += (long)(MAP_ANON); /* 1 0 */
#endif
#if defined(ALL) || defined(ONLY_MAP_PRIVATE)
    v += (long)(MAP_PRIVATE); /* 1 0 */
#endif
#if defined(ALL) || defined(ONLY_MSG_NOSIGNAL)
    v += (long)(MSG_NOSIGNAL); /* 0 0 */
#endif
#if defined(ALL) || defined(ONLY_PROT_EXEC)
    v += (long)(PROT_EXEC); /* 1 0 */
#endif
#if defined(ALL) || defined(ONLY_PROT_NONE)
    v += (long)(PROT_NONE); /* 1 0 */
#endif
#if defined(ALL) || defined(ONLY_PROT_READ)
    v += (long)(PROT_READ); /* 1 0 */
#endif
#if defined(ALL) || defined(ONLY_PROT_WRITE)
    v += (long)(PROT_WRITE); /* 1 0 */
#endif
#if defined(ALL) || defined(ONLY_R_OK)
    v += (long)(R_OK); /* 1 0 */
#endif
#if defined(ALL) || defined(ONLY_SA_ONSTACK)
    v += (long)(SA_ONSTACK); /* 0 0 */
#endif
#if defined(ALL) || defined(ONLY_SA_RESTART)
    v += (long)(SA_RESTART); /* 0 0 */
#endif
#if defined(ALL) || defined(ONLY_SHUT_RD)
    v += (long)(SHUT_RD); /* 0 0 */
#endif
#if defined(ALL) || defined(ONLY_SHUT_RDWR)
    v += (long)(SHUT_RDWR); /* 0 0 */
#endif
#if defined(ALL) || defined(ONLY_SHUT_WR)
    v += (long)(SHUT_WR); /* 0 0 */
#endif
#if defined(ALL) || defined(ONLY_SOL_SOCKET)
    v += (long)(SOL_SOCKET); /* 0 0 */
#endif
#if defined(ALL) || defined(ONLY_SO_ERROR)
    v += (long)(SO_ERROR); /* 0 0 */
#endif
#if defined(ALL) || defined(ONLY_SO_KEEPALIVE)
    v += (long)(SO_KEEPALIVE); /* 0 0 */
#endif
#if defined(ALL) || defined(ONLY_SO_RCVBUF)
    v += (long)(SO_RCVBUF); /* 0 0 */
#endif
#if defined(ALL) || defined(ONLY_SO_REUSEADDR)
    v += (long)(SO_REUSEADDR); /* 0 0 */
#endif
#if defined(ALL) || defined(ONLY_SO_REUSEPORT)
    v += (long)(SO_REUSEPORT); /* 0 0 */
#endif
#if defined(ALL) || defined(ONLY_SO_SNDBUF)
    v += (long)(SO_SNDBUF); /* 0 0 */
#endif
#if defined(ALL) || defined(ONLY_TCP_NODELAY)
    v += (long)(TCP_NODELAY); /* 0 0 */
#endif
#if defined(ALL) || defined(ONLY_W_OK)
    v += (long)(W_OK); /* 1 0 */
#endif
#if defined(ALL) || defined(ONLY_X_OK)
    v += (long)(X_OK); /* 1 0 */
#endif
    return v == 123456789;
}
