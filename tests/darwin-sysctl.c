#include <sys/sysctl.h>
#include <sys/sysctl.h>
#include <errno.h>

#if CTL_MAXNAME != 12 || CTL_UNSPEC != 0 || CTL_KERN != 1 || CTL_VM != 2 || CTL_VFS != 3 || CTL_NET != 4 || CTL_DEBUG != 5 || CTL_HW != 6 || CTL_MACHDEP != 7 || CTL_USER != 8 || CTL_MAXID != 9
#error wrong top-level MIB values
#endif
#if KERN_OSTYPE != 1 || KERN_OSRELEASE != 2 || KERN_OSREV != 3 || KERN_VERSION != 4 || KERN_ARGMAX != 8 || KERN_HOSTNAME != 10 || KERN_BOOTTIME != 21 || KERN_OSVERSION != 65
#error wrong kern MIB values
#endif
#if HW_MACHINE != 1 || HW_MODEL != 2 || HW_NCPU != 3 || HW_BYTEORDER != 4 || HW_PHYSMEM != 5 || HW_USERMEM != 6 || HW_PAGESIZE != 7 || HW_MEMSIZE != 24
#error wrong hardware MIB values
#endif

int main(void) {
    int name[CTL_MAXNAME];
    size_t count = CTL_MAXNAME;
    if (sysctlnametomib("hw.ncpu", name, &count) || count != 2) return 1;
    if (name[0] != CTL_HW || name[1] != HW_NCPU) return 2;
    int mib = 0, named = 0;
    size_t len = sizeof(mib);
    if (sysctl(name, (unsigned int)count, &mib, &len, 0, 0) || len != sizeof(mib)) return 3;
    len = 0;
    if (sysctlbyname("hw.ncpu", 0, &len, 0, 0) || len != sizeof(named)) return 4;
    if (sysctlbyname("hw.ncpu", &named, &len, 0, 0) || len != sizeof(named) || named <= 0 || mib != named) return 5;
    errno = 0;
    if (sysctlbyname("hw.cx_no_such_sysctl_m2", 0, &len, 0, 0) != -1 || errno != ENOENT) return 6;
    return 0;
}
