#ifndef CXCC_HOST_WINFS_H
#define CXCC_HOST_WINFS_H

#include <errno.h>
#include <stdint.h>
#include <string.h>
#include <windows.h>

typedef uintptr_t __u_word;
typedef __u_word (*cxcc_win_adapter)(const __u_word *);

/* Match the carried prelude's word slots without calling Win32 through an
   incompatible function pointer. Only the advertised entry points are callable. */
static __u_word cxcc_win_file_attrs(const __u_word *a) {
    return (DWORD)GetFileAttributesExA((LPCSTR)a[0], (GET_FILEEX_INFO_LEVELS)a[1], (LPVOID)a[2]);
}

static __u_word cxcc_win_module_name(const __u_word *a) {
    return GetModuleFileNameA((HMODULE)a[0], (LPSTR)a[1], (DWORD)a[2]);
}

static __u_word cxcc_win_disk_space(const __u_word *a) {
    return (DWORD)GetDiskFreeSpaceExA((LPCSTR)a[0], (PULARGE_INTEGER)a[1],
                                    (PULARGE_INTEGER)a[2], (PULARGE_INTEGER)a[3]);
}

static __u_word _ux_sym(const char *name) {
    if (!strcmp(name, "GetFileAttributesExA")) return (__u_word)cxcc_win_file_attrs;
    if (!strcmp(name, "GetModuleFileNameA")) return (__u_word)cxcc_win_module_name;
    if (!strcmp(name, "GetDiskFreeSpaceExA")) return (__u_word)cxcc_win_disk_space;
    return 0;
}

static __u_word _ux_call(__u_word fn, __u_word a, __u_word b, __u_word c, __u_word d) {
    const __u_word args[] = {a, b, c, d};
    return ((cxcc_win_adapter)fn)(args);
}

#define _ux_load(dst, name) ((dst) = _ux_sym(name))
#define _ux_go(dst, fn, a, b, c, d) ((dst) = _ux_call((fn), (__u_word)(a), (__u_word)(b), (__u_word)(c), (__u_word)(d)))

static int _ux_errno(void) {
    switch (GetLastError()) {
    case ERROR_FILE_NOT_FOUND: case ERROR_PATH_NOT_FOUND: return ENOENT;
    case ERROR_ACCESS_DENIED: return EACCES;
    case ERROR_INVALID_HANDLE: return EBADF;
    case ERROR_FILE_EXISTS: case ERROR_ALREADY_EXISTS: return EEXIST;
    case ERROR_DIR_NOT_EMPTY: return ENOTEMPTY;
    case ERROR_SHARING_VIOLATION: return EBUSY;
    case ERROR_INVALID_PARAMETER: return EINVAL;
    case ERROR_NOT_SAME_DEVICE: return EXDEV;
    case ERROR_DISK_FULL: case ERROR_HANDLE_DISK_FULL: return ENOSPC;
    case ERROR_FILENAME_EXCED_RANGE: return ENAMETOOLONG;
    default: return EIO;
    }
}

static int _ux_fail(void) {
    errno = _ux_errno();
    return -1;
}

/* The CRT's rename cannot replace an existing destination. Preserve the
   carried POSIX contract and set both error channels for its callers. */
static int cxcc_rename(const char *from, const char *to) {
    if (MoveFileExA(from, to, MOVEFILE_REPLACE_EXISTING)) return 0;
    DWORD error = GetLastError();
    _ux_fail();
    SetLastError(error);
    return -1;
}
#define rename cxcc_rename
/* Earlier released filesystem modules call the carried intrinsic directly. */
#define __rename cxcc_rename

#endif
