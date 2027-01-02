/* Native win/x86_64 and win/arm64: cx_rmtree_under (plans/p7-safedel-under.md sections 5.1, 6 and 7).
 * Every case runs below a fresh root in the canonical temp directory and first makes an "outside" directory
 * holding a file; refusals (3) must delete nothing and leave the outside intact.  Junctions are made with
 * mklink /J, hard links with CreateHardLinkA.  The swap cases use cx_rmtree_under_test_hook, which the walk
 * calls after it lists a directory and before it opens a child.
 * Prints "WIN_RMTREE_UNDER PASS cases=N short83=tested|untested" and returns 0, or names the failed case. */

extern void (*cx_rmtree_under_test_hook)(const char *dir, const char *name);
extern int _spawnv(int mode, const char *cmd, const char *const *argv);
extern int CreateHardLinkA(const char *link, const char *existing, void *sa);
extern void *CreateFileW(const unsigned short *, unsigned int, unsigned int, void *, unsigned int, unsigned int, void *);
extern int CloseHandle(void *);
extern unsigned int GetFileAttributesA(const char *path);

static char g_t[4096], g_base[4096], g_root[4096], g_out[4096], g_cmd[512];
static int g_cases, g_fail;

static void put(const char *p, const char *text) {
    FILE *f = fopen(p, "wb");
    if (f) { fputs(text, f); fclose(f); }
}
static int is(const char *p, const char *text) {
    char buf[64];
    FILE *f = fopen(p, "rb");
    if (!f) return 0;
    size_t n = fread(buf, 1, sizeof buf - 1, f);
    fclose(f);
    buf[n] = 0;
    return strcmp(buf, text) == 0;
}
static int exists(const char *p) { return access(p, 0) == 0; }
/* the \\?\ form of P into OUT, so the CRT's calls pass long paths through */
static char *lp(char *out, const char *p) { snprintf(out, 8200, "\\\\?\\%s", p); return out; }
/* make NAME LEVELS times nested below P (long paths allowed); the deepest path into DEEP */
static int nest(const char *p, const char *name, int levels, char *deep) {
    char l[8200];
    int i;
    snprintf(deep, 8000, "%s", p);
    for (i = 0; i < levels; i++) {
        size_t n = strlen(deep);
        if (n + 1 + strlen(name) >= 8000) return -1;
        snprintf(deep + n, 8000 - n, "\\%s", name);
        if (mkdir(lp(l, deep), 0700) != 0) return -1;
    }
    return 0;
}
/* remove DEEP and its ancestors up to (not including) P, deepest first */
static void unnest(const char *p, char *deep) {
    char l[8200];
    size_t n = strlen(p);
    while (strlen(deep) > n) {
        char *s = strrchr(deep, '\\');
        rmdir(lp(l, deep));
        if (!s) break;
        *s = 0;
    }
}
static void cat(char *out, const char *a, const char *b) { snprintf(out, 4096, "%s\\%s", a, b); }
static int junction(const char *link, const char *target) {
    const char *av[] = {"cmd.exe", "/c", "mklink", "/J", link, target, 0};
    return _spawnv(0, g_cmd, av) == 0 && exists(link) ? 0 : -1;
}
static void check(const char *name, int got, int want, int ok) {
    g_cases++;
    if (got != want || !ok) {
        fprintf(stderr, "WIN_RMTREE_UNDER FAIL case=%s rc=%d want=%d state=%s\n", name, got, want, ok ? "ok" : "BAD");
        g_fail = 1;
    }
}
/* the outside must be untouched after every case, including its read-only file: still read-only, same bytes
   (clearing FILE_ATTRIBUTE_READONLY before a delete is for files below the root only) */
static int outside_ok(void) {
    char k[4096], r[4096];
    cat(k, g_out, "keep.txt");
    cat(r, g_out, "ro-out.txt");
    unsigned int attrs = GetFileAttributesA(r);
    return is(k, "keep") && is(r, "ro-out") && attrs != 0xffffffffu && (attrs & 1);
}

/* swap hook: when DIR\NAME is about to be opened, move DIR aside and put a junction to SWAP_TO in its place */
static char g_swap_dir[4096], g_swap_name[256], g_swap_to[4096], g_swap_aside[4096];
static int g_swapped;
static void swap_hook(const char *dir, const char *name) {
    if (g_swapped || strcmp(dir, g_swap_dir) || strcmp(name, g_swap_name)) return;
    g_swapped = 1;
    if (rename(g_swap_dir, g_swap_aside) != 0 || junction(g_swap_dir, g_swap_to) != 0) g_swapped = -1;
}

static void implicit_cases(void) {
    char a[4096], b[4096], c[4096], path[4096];
    snprintf(a, sizeof a, "%s/wrapper", g_root);
    cat(b, a, "child");
    cat(c, b, "data");
    if (mkdir(a, 0700) || mkdir(b, 0700)) { check("implicit-setup", 1, 0, 0); return; }
    put(c, "nested");
    int rc = cx_rmtree(a);
    check("implicit-tree", rc, 0, !exists(a) && outside_ok());
    rc = cx_rmtree(a);
    check("implicit-missing", rc, 0, !exists(a));
    rc = cx_rmtree(c);
    check("implicit-missing-ancestor", rc, 0, !exists(a) && !exists(c) && outside_ok());
    rc = cx_rmtree(g_t);
    check("implicit-temp-root", rc, 3, exists(g_base) && outside_ok());

    cat(a, g_root, "checkout");
    cat(b, a, ".GIT");
    cat(c, a, "src");
    if (mkdir(a, 0700) || mkdir(b, 0700) || mkdir(c, 0700)) { check("implicit-repo-setup", 1, 0, 0); return; }
    rc = cx_rmtree(c);
    check("implicit-repo", rc, 3, exists(c));
    rc = cx_rmtree(b);
    check("implicit-dotgit", rc, 3, exists(b));
    rc = cx_rmtree(a);
    check("implicit-protected-tree", rc, 3, exists(c) && exists(b) && outside_ok());
    cat(c, a, "out");
    cat(path, c, "build");
    if (mkdir(c, 0700) || mkdir(path, 0700)) { check("implicit-out-setup", 1, 0, 0); return; }
    rc = cx_rmtree(path);
    check("implicit-repo-out", rc, 0, !exists(path) && outside_ok());
    rmdir(c); rmdir(b);
}

int main(int argc, char **argv) {
    char a[4096], b[4096], c[4096], d[4096], p[4096];
    const char *raw = getenv("TEMP");
    const char *spec = getenv("ComSpec");
    int i, rc;
    snprintf(g_cmd, sizeof g_cmd, "%s", spec && spec[0] ? spec : "C:\\Windows\\System32\\cmd.exe");
    if (!raw || !realpath(raw, g_t)) { fprintf(stderr, "WIN_RMTREE_UNDER FAIL no canonical TEMP\n"); return 2; }
    /* BASE strictly below temp holds ROOT, so the last case can delete ROOT through the guard (a temp root
       itself is never an allowed root) */
    snprintf(g_base, sizeof g_base, "%s\\cx-rmu-%d", g_t, (int)getpid());
    cat(a, g_base, "r");
    snprintf(g_out, sizeof g_out, "%s\\cx-rmu-out-%d", g_t, (int)getpid());
    if (mkdir(g_base, 0700) || mkdir(a, 0700) || mkdir(g_out, 0700) || !realpath(a, g_root)) {
        fprintf(stderr, "WIN_RMTREE_UNDER FAIL setup\n");
        return 2;
    }
    cat(p, g_out, "keep.txt");
    put(p, "keep");
    cat(p, g_out, "ro-out.txt");
    put(p, "ro-out");
    if (chmod(p, 0400) || !outside_ok()) {
        fprintf(stderr, "WIN_RMTREE_UNDER FAIL setup read-only outside file\n");
        return 2;
    }

    implicit_cases();
    if (argc == 2 && !strcmp(argv[1], "--implicit-only")) {
        rc = cx_rmtree_under(g_base, g_root);
        check("implicit-cleanup", rc, 0, !exists(g_root) && outside_ok());
        rmdir(g_base);
        cat(p, g_out, "keep.txt"); unlink(p);
        cat(p, g_out, "ro-out.txt"); chmod(p, 0600); unlink(p);
        rmdir(g_out);
        if (g_fail) return 1;
        printf("WIN_RMTREE_IMPLICIT PASS cases=%d\n", g_cases);
        return 0;
    }

    /* P1: files, nested and empty directories, a read-only file */
    cat(a, g_root, "t1"); mkdir(a, 0700);
    cat(b, a, "x"); mkdir(b, 0700);
    cat(c, b, "y"); mkdir(c, 0700);
    cat(d, c, "f.txt"); put(d, "f");
    cat(d, a, "ro.txt"); put(d, "ro"); chmod(d, 0400);
    cat(d, a, "empty"); mkdir(d, 0700);
    rc = cx_rmtree_under(g_root, a);
    check("tree", rc, 0, !exists(a) && outside_ok());

    /* P2: a junction inside the tree is removed as itself; its target stays */
    cat(a, g_root, "t2"); mkdir(a, 0700);
    cat(b, a, "j"); junction(b, g_out);
    cat(d, a, "f.txt"); put(d, "f");
    rc = cx_rmtree_under(g_root, a);
    check("inner-junction", rc, 0, !exists(a) && outside_ok());

    /* P3: a missing path; P4: a file as the target */
    cat(a, g_root, "nope");
    check("missing", cx_rmtree_under(g_root, a), 0, outside_ok());
    cat(a, g_root, "f.txt"); put(a, "f");
    rc = cx_rmtree_under(g_root, a);
    check("file", rc, 0, !exists(a));

    /* N1: not strictly below the root */
    check("outside", cx_rmtree_under(g_root, g_out), 3, outside_ok());
    check("root-itself", cx_rmtree_under(g_root, g_root), 3, exists(g_root));
    check("root-parent", cx_rmtree_under(g_root, g_t), 3, exists(g_root));

    /* N2: junctions as an ancestor, as the target, as the root */
    cat(a, g_root, "ja"); junction(a, g_out);
    cat(b, a, "keep.txt");
    check("ancestor-junction", cx_rmtree_under(g_root, b), 3, outside_ok());
    check("target-junction", cx_rmtree_under(g_root, a), 3, exists(a) && outside_ok());
    check("root-junction", cx_rmtree_under(a, b), 3, outside_ok());
    rmdir(a);

    /* N3, N4, N6: lexical forms */
    cat(a, g_root, "z"); mkdir(a, 0700);
    cat(b, a, "zz.txt"); put(b, "z");
    snprintf(c, sizeof c, "%s\\z\\..\\z", g_root);       check("dotdot", cx_rmtree_under(g_root, c), 3, exists(b));
    snprintf(c, sizeof c, "%s\\.\\z", g_root);           check("dot", cx_rmtree_under(g_root, c), 3, exists(b));
    snprintf(c, sizeof c, "%s/z", g_root);               check("slash", cx_rmtree_under(g_root, c), 3, exists(b));
    snprintf(c, sizeof c, "\\\\?\\%s\\z", g_root);       check("device-prefix", cx_rmtree_under(g_root, c), 3, exists(b));
    snprintf(c, sizeof c, "\\\\?\\%s", g_root);          check("device-root", cx_rmtree_under(c, a), 3, exists(b));
    snprintf(c, sizeof c, "\\\\localhost\\%c$%s\\z", g_root[0], g_root + 2);
    check("unc", cx_rmtree_under(g_root, c), 3, exists(b));
    snprintf(c, sizeof c, "%s\\z.", g_root);             check("trailing-dot", cx_rmtree_under(g_root, c), 3, exists(b));
    snprintf(c, sizeof c, "%s\\z ", g_root);             check("trailing-space", cx_rmtree_under(g_root, c), 3, exists(b));
    snprintf(c, sizeof c, "%s\\z:s", g_root);            check("stream", cx_rmtree_under(g_root, c), 3, exists(b));
    snprintf(c, sizeof c, "%s\\z\\", g_root);            check("trailing-sep", cx_rmtree_under(g_root, c), 3, exists(b));
    snprintf(c, sizeof c, "%s", g_root); c[0] = (char)(c[0] | 0x20);
    snprintf(d, sizeof d, "%s", a); d[0] = (char)(d[0] | 0x20);
    check("lower-drive", cx_rmtree_under(c, d), 3, exists(b));

    /* N5: the 8.3 form of TEMP, when the runner's TEMP is one (RUNNER~1) */
    int short83 = strcmp(raw, g_t) != 0;
    if (short83) {
        snprintf(c, sizeof c, "%s\\cx-rmu-%d\\r", raw, (int)getpid());
        snprintf(d, sizeof d, "%s\\z", c);
        check("short-name-root", cx_rmtree_under(c, d), 3, exists(b));
    }

    /* N7: the root reached through a junction */
    cat(c, g_root, "jroot"); junction(c, g_root);
    cat(d, c, "z");
    check("root-via-junction", cx_rmtree_under(c, d), 3, exists(b));
    rmdir(c);

    /* .git anywhere in the tree */
    cat(c, a, ".git"); mkdir(c, 0700);
    check("dot-git", cx_rmtree_under(g_root, a), 3, exists(b) && exists(c));
    rmdir(c);

    /* the entry ceiling: 1000 entries with the target is allowed, 1001 is refused */
    cat(a, g_root, "many"); mkdir(a, 0700);
    for (i = 0; i < 1000; i++) { snprintf(d, sizeof d, "%s\\f%04d", a, i); put(d, "m"); }
    check("ceiling+1", cx_rmtree_under(g_root, a), 3, exists(d));
    unlink(d);
    check("ceiling", cx_rmtree_under(g_root, a), 0, !exists(a));

    /* TOCTOU (section 7, cc): an ancestor swapped for a junction to a directory that holds another link name
       of the same file: the name-opened handle has the listed id, but its final path is outside */
    {
        char o2[4096], f2[4096], h[4096], hf[4096];
        snprintf(o2, sizeof o2, "%s\\cx-rmu-o2-%d", g_t, (int)getpid());
        mkdir(o2, 0700);
        cat(f2, o2, "f"); put(f2, "hard");
        cat(h, g_root, "h"); mkdir(h, 0700);
        cat(hf, h, "f");
        if (!CreateHardLinkA(hf, f2, 0)) { check("hardlink-setup", 1, 0, 0); }
        snprintf(g_swap_dir, sizeof g_swap_dir, "%s", h);
        snprintf(g_swap_name, sizeof g_swap_name, "f");
        snprintf(g_swap_to, sizeof g_swap_to, "%s", o2);
        cat(g_swap_aside, g_root, "h-aside");
        g_swapped = 0;
        cx_rmtree_under_test_hook = swap_hook;
        rc = cx_rmtree_under(g_root, h);
        cx_rmtree_under_test_hook = 0;
        check("swap-ancestor-hardlink", rc, 3, g_swapped == 1 && is(f2, "hard"));
        rmdir(h);
        cat(hf, g_swap_aside, "f"); unlink(hf); rmdir(g_swap_aside);
        unlink(f2); rmdir(o2);
    }
    /* TOCTOU: a directory below the target swapped for a junction to the outside during the count pass */
    {
        char s[4096], sd[4096], sf[4096];
        cat(s, g_root, "s"); mkdir(s, 0700);
        cat(sd, s, "d"); mkdir(sd, 0700);
        cat(sf, sd, "x.txt"); put(sf, "x");
        snprintf(g_swap_dir, sizeof g_swap_dir, "%s", s);
        snprintf(g_swap_name, sizeof g_swap_name, "d");
        snprintf(g_swap_to, sizeof g_swap_to, "%s", g_out);
        cat(g_swap_aside, g_root, "s-aside");
        g_swapped = 0;
        cx_rmtree_under_test_hook = swap_hook;
        rc = cx_rmtree_under(g_root, s);
        cx_rmtree_under_test_hook = 0;
        cat(sf, g_swap_aside, "d\\x.txt");
        check("swap-subdir-junction", rc, 3, g_swapped == 1 && outside_ok() && is(sf, "x"));
        rmdir(s);
    }

    /* partial deletion: a file held open without delete sharing; 1, and the stderr line names it */
    {
        char q[4096], qf[4096];
        unsigned short w[4200];
        void *hold;
        cat(q, g_root, "p"); mkdir(q, 0700);
        cat(qf, q, "held.txt"); put(qf, "h");
        for (i = 0; qf[i]; i++) w[i] = (unsigned char)qf[i];
        w[i] = 0;
        hold = CreateFileW(w, 0x80000000u, 1, 0, 3, 0, 0); /* GENERIC_READ, FILE_SHARE_READ only */
        rc = cx_rmtree_under(g_root, q);
        if (hold != (void *)(long long)-1) CloseHandle(hold);
        check("held-open", rc, 1, exists(qf));
    }

    /* the limits of facts/rmtree-under-caps.tsv, each crossed (3, nothing deleted) or, for names, at its edge */
    {
        static char deep[8000], big[8200], l[8200], nm[300];
        /* path-bytes: a PATH of 4096 bytes or more is refused before anything is opened */
        snprintf(big, sizeof big, "%s\\", g_root);
        for (i = (int)strlen(big); i < 4110; i++) big[i] = 'a';
        big[i] = 0;
        check("path-too-long", cx_rmtree_under(g_root, big), 3, exists(g_root));
        /* path-below-root-bytes: a tree whose paths reach 4096 bytes below an allowed target */
        cat(a, g_root, "lp"); mkdir(a, 0700);
        memset(nm, 'b', 250); nm[250] = 0;
        rc = nest(a, nm, 17, deep);
        check("path-below-root-too-long", rc == 0 ? cx_rmtree_under(g_root, a) : -1, 3, exists(lp(l, deep)));
        unnest(a, deep); rmdir(a);
        /* depth: 127 nested directories are deleted, 128 are refused (SAFEDEL_DEPTH, as on POSIX) */
        cat(a, g_root, "dp"); mkdir(a, 0700);
        rc = nest(a, "d", 127, deep);
        check("depth-127", rc == 0 ? cx_rmtree_under(g_root, a) : -1, 0, !exists(a));
        mkdir(a, 0700);
        rc = nest(a, "d", 128, deep);
        check("depth-128", rc == 0 ? cx_rmtree_under(g_root, a) : -1, 3, exists(lp(l, deep)));
        unnest(a, deep); rmdir(a);
        /* name-bytes: the longest NTFS name (255 UTF-16 units, 510 bytes) is half the 1020-byte limit */
        cat(a, g_root, "nm"); mkdir(a, 0700);
        memset(nm, 'n', 255); nm[255] = 0;
        cat(b, a, nm); put(lp(l, b), "n");
        check("name-255-chars", exists(lp(l, b)) ? cx_rmtree_under(g_root, a) : -1, 0, !exists(a));
    }

    /* a root that is the current directory or an ancestor of it is refused; from elsewhere it is allowed */
    {
        char w0[4096];
        cat(a, g_root, "wd"); mkdir(a, 0700);
        cat(b, a, "in"); mkdir(b, 0700);
        cat(c, a, "x"); mkdir(c, 0700);
        int in = getcwd(w0, sizeof w0) != 0 && chdir(a) == 0;
        check("root-is-cwd", in ? cx_rmtree_under(a, c) : -1, 3, exists(c));
        in = in && chdir(b) == 0;
        check("root-above-cwd", in ? cx_rmtree_under(a, c) : -1, 3, exists(c));
        check("target-above-cwd", in ? cx_rmtree_under(g_root, a) : -1, 3, exists(b) && exists(c));
        rc = in ? cx_rmtree(a) : -1;
        check("implicit-above-cwd", rc, 3, exists(b) && exists(c));
        check("cwd-restored", in ? chdir(w0) : -1, 0, 1);
        check("root-not-cwd", cx_rmtree_under(a, c), 0, !exists(c) && exists(b));
        rmdir(b); rmdir(a);
    }

    /* cleanup through the guard: BASE is strictly below the canonical temp directory */
    check("cleanup", cx_rmtree_under(g_base, g_root), 0, !exists(g_root));
    rmdir(g_base);
    check("outside-read-only", 0, 0, outside_ok());
    cat(p, g_out, "keep.txt"); unlink(p);
    cat(p, g_out, "ro-out.txt"); chmod(p, 0600); unlink(p);
    rmdir(g_out);
    if (g_fail) return 1;
    printf("WIN_RMTREE_UNDER PASS cases=%d short83=%s\n", g_cases, short83 ? "tested" : "untested");
    return 0;
}
