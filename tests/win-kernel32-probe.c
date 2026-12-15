/* Native win/x86_64 and win/arm64: the kernel32 calls of the cx_rmtree_under handle walk
 * (plans/p7-safedel-under.md section 5.1), each called directly through its import thunk.
 * CreateFileW (7 arguments) and GetVolumeInformationByHandleW (8) take the stack-argument path on x86_64.
 * Builds a directory with one file in the cwd, opens the directory by handle, checks that its volume can
 * open by file id, lists it with FileIdExtdDirectoryInfo, opens the file by its 128-bit id, checks the id,
 * the volume and that the file's parent is that directory.  A handle opened by id names no link, so the
 * file system refuses to delete through it (ERROR_INVALID_PARAMETER, 87; pinned here because the guard
 * depends on it); the file is then opened by name without following a reparse point, its 128-bit id and
 * volume are checked against the listing, its final path must equal the directory's final path plus
 * "\" plus the name byte for byte, and it is deleted through that handle, then the directory through
 * its own.  Prints exactly "WIN_K32 PASS" and returns 0, or returns the failed step. */

extern void *CreateFileW(const unsigned short *, unsigned int, unsigned int, void *, unsigned int, unsigned int, void *);
extern int GetVolumeInformationByHandleW(void *, unsigned short *, unsigned int, unsigned int *, unsigned int *,
                                         unsigned int *, unsigned short *, unsigned int);
extern int GetFileInformationByHandleEx(void *, int, void *, unsigned int);
extern void *OpenFileById(void *, void *, unsigned int, unsigned int, void *, unsigned int);
extern int SetFileInformationByHandle(void *, int, void *, unsigned int);
extern unsigned int GetFinalPathNameByHandleW(void *, unsigned short *, unsigned int, unsigned int);
extern int CloseHandle(void *);
extern unsigned int GetLastError(void);

enum {
    FILE_LIST_DIRECTORY = 0x1, FILE_READ_ATTRIBUTES = 0x80, DELETE_ACCESS = 0x10000, SYNCHRONIZE_ACCESS = 0x100000,
    SHARE_ALL = 7, OPEN_EXISTING_DISP = 3,
    FLAG_BACKUP_SEMANTICS = 0x02000000, FLAG_OPEN_REPARSE_POINT = 0x00200000,
    SUPPORTS_OPEN_BY_FILE_ID = 0x01000000,
    CLASS_DISPOSITION = 4, CLASS_ID_INFO = 18, CLASS_ID_EXTD_DIR_RESTART = 20, CLASS_DISPOSITION_EX = 21,
    DISPOSITION_DELETE = 1, DISPOSITION_POSIX = 2, EXTENDED_FILE_ID_TYPE = 2
};

static const char dir_name[] = "cx-k32-probe";
static const char file_name[] = "a.txt";

static unsigned int u32at(const unsigned char *p) {
    return (unsigned int)p[0] | (unsigned int)p[1] << 8 | (unsigned int)p[2] << 16 | (unsigned int)p[3] << 24;
}

static void widen(unsigned short *w, const char *s) {
    int i = 0;
    for (; s[i]; i++) w[i] = (unsigned char)s[i];
    w[i] = 0;
}

static int fail(int step) {
    printf("WIN_K32 FAIL step=%d error=%u\n", step, GetLastError());
    return step;
}

/* 1 when the final path W ends with \TAIL (ASCII, case-sensitive as created) */
static int ends_with(const unsigned short *w, unsigned int n, const char *tail) {
    unsigned int k = (unsigned int)strlen(tail);
    if (n < k + 1 || w[n - k - 1] != '\\') return 0;
    for (unsigned int i = 0; i < k; i++) if (w[n - k + i] != (unsigned char)tail[i]) return 0;
    return 1;
}

/* delete through the handle: POSIX semantics first, the classic class where that is unsupported */
static int delete_by_handle(void *h) {
    unsigned int flags = DISPOSITION_DELETE | DISPOSITION_POSIX;
    unsigned char yes = 1;
    return SetFileInformationByHandle(h, CLASS_DISPOSITION_EX, &flags, 4) ||
           SetFileInformationByHandle(h, CLASS_DISPOSITION, &yes, 1);
}

int main(void) {
    unsigned short wdir[64], fsname[32], path[1024];
    unsigned char vol[24], list[4096], fid[24], desc[24];
    unsigned int serial = 0, maxlen = 0, flags = 0, n;
    char rel[64];
    snprintf(rel, sizeof rel, "%s\\%s", dir_name, file_name);
    mkdir(dir_name, 0700);
    FILE *f = fopen(rel, "wb");
    if (!f || fputs("x\n", f) < 0 || fclose(f)) return fail(1);
    widen(wdir, dir_name);
    void *h = CreateFileW(wdir, FILE_LIST_DIRECTORY | SYNCHRONIZE_ACCESS | FILE_READ_ATTRIBUTES | DELETE_ACCESS, SHARE_ALL, 0,
                          OPEN_EXISTING_DISP, FLAG_BACKUP_SEMANTICS | FLAG_OPEN_REPARSE_POINT, 0);
    if (h == (void *)(long long)-1) return fail(2);
    /* 8 arguments: the file system name comes back in the 7th, sized by the 8th */
    fsname[0] = 0;
    if (!GetVolumeInformationByHandleW(h, 0, 0, &serial, &maxlen, &flags, fsname, 32) || !fsname[0] || maxlen == 0)
        return fail(3);
    if (!(flags & SUPPORTS_OPEN_BY_FILE_ID)) return fail(4);
    if (!GetFileInformationByHandleEx(h, CLASS_ID_INFO, vol, sizeof vol) || u32at(vol) != serial) return fail(5);
    if (!GetFileInformationByHandleEx(h, CLASS_ID_EXTD_DIR_RESTART, list, sizeof list)) return fail(6);
    const unsigned char *e = list, *found = 0;
    for (;;) {
        unsigned int next = u32at(e), name_bytes = u32at(e + 60);
        if (name_bytes == 2 * strlen(file_name)) {
            int same = 1;
            for (unsigned int i = 0; i < name_bytes / 2; i++)
                if ((e[88 + 2 * i] | e[89 + 2 * i] << 8) != (unsigned char)file_name[i]) same = 0;
            if (same) found = e;
        }
        if (!next) break;
        e += next;
        if (e >= list + sizeof list) return fail(7);
    }
    if (!found) return fail(8);
    /* open by the full 128-bit id, never by name */
    memset(desc, 0, sizeof desc);
    desc[0] = 24;
    desc[4] = EXTENDED_FILE_ID_TYPE;
    memcpy(desc + 8, found + 72, 16);
    void *fh = OpenFileById(h, desc, DELETE_ACCESS | FILE_READ_ATTRIBUTES, SHARE_ALL, 0, FLAG_BACKUP_SEMANTICS | FLAG_OPEN_REPARSE_POINT);
    if (fh == (void *)(long long)-1) return fail(9);
    if (!GetFileInformationByHandleEx(fh, CLASS_ID_INFO, fid, sizeof fid) || memcmp(fid, vol, 8) || memcmp(fid + 8, found + 72, 16))
        return fail(10);
    n = GetFinalPathNameByHandleW(fh, path, 1024, 0);
    if (n == 0 || n >= 1024 || !ends_with(path, n, rel)) return fail(11);
    {
        unsigned int flags = DISPOSITION_DELETE | DISPOSITION_POSIX;
        unsigned char yes = 1;
        if (SetFileInformationByHandle(fh, CLASS_DISPOSITION_EX, &flags, 4) ||
            SetFileInformationByHandle(fh, CLASS_DISPOSITION, &yes, 1) || GetLastError() != 87)
            return fail(12);
    }
    CloseHandle(fh);
    /* delete by name, after checking that the name still is the listed file */
    unsigned short wrel[96];
    widen(wrel, rel);
    void *nh = CreateFileW(wrel, DELETE_ACCESS | FILE_READ_ATTRIBUTES, SHARE_ALL, 0, OPEN_EXISTING_DISP,
                           FLAG_BACKUP_SEMANTICS | FLAG_OPEN_REPARSE_POINT, 0);
    if (nh == (void *)(long long)-1) return fail(13);
    if (!GetFileInformationByHandleEx(nh, CLASS_ID_INFO, fid, sizeof fid) || memcmp(fid, vol, 8) || memcmp(fid + 8, found + 72, 16))
        return fail(14);
    {
        /* the name re-parses the whole path: the handle must have opened exactly
         * <directory final path>\<name> (FILE_NAME_NORMALIZED | VOLUME_NAME_DOS = 0) */
        static unsigned short want[1100];
        unsigned int dn = GetFinalPathNameByHandleW(h, want, 1024, 0);
        unsigned int k = (unsigned int)strlen(file_name);
        if (dn == 0 || dn >= 1024) return fail(15);
        want[dn] = '\\';
        for (unsigned int i = 0; i < k; i++) want[dn + 1 + i] = (unsigned char)file_name[i];
        n = GetFinalPathNameByHandleW(nh, path, 1024, 0);
        if (n != dn + 1 + k || memcmp(path, want, 2 * (size_t)n)) return fail(15);
    }
    if (!delete_by_handle(nh)) return fail(16);
    CloseHandle(nh);
    f = fopen(rel, "rb");
    if (f) { fclose(f); return fail(17); }
    if (!delete_by_handle(h)) return fail(18);
    CloseHandle(h);
    if (mkdir(dir_name, 0700) != 0) return fail(19);
    rmdir(dir_name);
    puts("WIN_K32 PASS");
    return 0;
}
