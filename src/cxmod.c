/* ---- .cx modules, slice CX2a (research/cx2-module-design.md 1-4), shared by both drivers like src/fwdstub.c ----
   A .cx unit names the modules it uses with `#pragma unisa use NAME` (NAME = seg(.seg)*, seg = [a-z_][a-z0-9_]*,
   resolved beside the using file only, dots are directories; std and std.cx are the built-in prelude, other std.X
   are refused).  The driver takes the breadth-first closure of the command-line sources over `use` (each module once,
   appended after them), refuses cycles and a used module that defines main, and gives every .cx unit its forced
   includes: cx.h, the -include list, then the derived interface (CXIF v0) of each module in its use closure in
   dependency order -- the whole CXIF of a direct use, only the type part of a transitive one.
   CXIF v0 is text: one pass over the module source (splices joined, comments removed, strings respected) that splits
   file-scope items at a depth-0 ';' or at the '}' closing a function body, and exports the prototype of each
   non-static function definition and every typedef / struct-union-enum definition, whitespace collapsed.
   `#pragma cx export` lists functions, types (a typedef name or a tag), enum constants and macros.  It is the whole
   list of the public functions; a listed macro is written in the type part, and a type that is not listed still is,
   for the programs of v0.5.159.  A listed name counts before a macro another module keeps to itself.  When
   cxpack.tsv sits in the module file's directory and a row's path matches that file, only the comma-separated
   public names on that row are exported; a module with no such row still exports every non-static function.
   An exported
   object, a prototype the module does not define, a module macro inside an exported item, an export under #if and a
   reserved name prefix are refused by name.  Collisions (one function exported by two modules, a unit defining a
   name a module exports, one type name from two modules a unit can see) are refused before compilation.
   Each CXIF is written once, content-addressed, to <tmp>/ua-cxif-<user>/<sha16>.h, <tmp> the first of $TMPDIR,
   %TEMP%, %TMP% that is set and not a file-system root, else /tmp (a 0700 directory the invoking
   user owns; a temp file renamed into place, so concurrent invocations never see a partial file, and an entry whose
   bytes differ is a miss that is replaced); its bytes depend on the module
   bytes, this generator, and a matching cxpack.tsv row when one exists.  .c units are never scanned and their include list is exactly the -include list.
   The driver supplies cxm_rd (length, -1 ENOENT only, -2 too large, -3 other read/open/close error), cxm_wr (write a file) and cxm_say
   (bytes to fd 1 or 2).  Inspection: -cx-interface M.cx prints the CXIF, -cx-plan prints the units as TSV:
   index, compile path, forced includes. */
/* Use the driver runtime when available. Standalone C drivers link the
   planner without that runtime and need the portable implementation. */
#ifdef __UNISA__
#define cxm_sha256_hex cx_sha256_hex
#ifndef CXM_DRIVER_MODULE
int word_span(const char *, int, int);
int word_sign(int, int);
const unsigned char *word_classes(void);
#endif

#else
#include "../include/unisa_sha256.h"
#include "cx_word.cx"
#define cxm_sha256_hex unisa_sha256_hex
#endif
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "cxmod_host.h"

/* The compiler binds these to its CxHostV2 slots before planning. Drivers
   linking just this file use the same native implementations directly. */
int (*cxm_path_identity)(const char *, long long *) = cxm_native_identity;
int (*cxm_stat_errno)(void) = cxm_native_errno;
int (*cxm_link_probe)(const char *) = cxm_native_symlink;
#ifdef CXM_DRIVER_MODULE
static int (*cxm_rd)(char *, char *, int);
static int (*cxm_wr)(char *, char *, int);
static int (*cxm_say)(int, char *, int);
static void (*cxm_dep)(int, const char *, const char *, int);

void cxm_bind_io(int (*read_file)(char *, char *, int), int (*write_file)(char *, char *, int),
                 int (*emit)(int, char *, int), void (*depend)(int, const char *, const char *, int)) {
    cxm_rd = read_file;
    cxm_wr = write_file;
    cxm_say = emit;
    cxm_dep = depend;
}
#else
int cxm_rd(char *path, char *buf, int cap);
int cxm_wr(char *path, char *buf, int n);
int cxm_say(int fd, char *s, int n);
/* Tells the driver what an answer depended on: 'L' PATH is no symbolic link, 'C' the entries of PATH like NAME.
   'G': PATH is written by this module and named by its content, so its sources stand for it. */
void cxm_dep(int kind, const char *path, const char *name, int len);
#endif

#define CXM_MAXEXP_INIT 128
#define CXM_MAXEXP 128
#define CXM_PATHW 512
#define CXM_NAMEW 128
#define CXM_SRCMAX_INIT 1048576
#define CXM_IFMAX_INIT 262144
#define CXM_ITEMS_INIT 8192
#define CXM_SYMS_INIT 4096
/* a name of the program: the kept copy (cxm_keepn), as long as the name is */
typedef char *cxm_str;
#define CXM_WHYW 64 /* the token a message about an #if quotes, cut there */
#define CXM_MACROS_INIT 1024

int cxm_wantplan; int cxm_wantif;
/* The record of a library module (plans/fe-cache-design.md 4.1): what the plan finds in the file, so that a later plan has not to
   scan it.  The driver keeps the records and sets both.  cxm_rec_get: the size of the record *DATA for the bytes SRC[0..N) of PATH, used
   as NAME beside the package list PACK (its size, -1 for none); 0 for no record, with KEY empty when none can be kept.
   cxm_rec_put: a new record under the key it gave; DATA 0: the one it gave is no record. */
int (*cxm_rec_get)(const char *path, const char *name, const char *pack, int npack, const char *src, int n, char *key, char **data);
void (*cxm_rec_put)(const char *key, const char *data, int n);
static int cxm_recu = -1, cxm_recbad; /* the unit that a record is made of; no record: the scan said something, or it depends on another file */
char *cxm_src; int cxm_nsrc; int cxm_srccap;
char *cxm_out; int cxm_nout; int cxm_outcap;
char cxm_msg[2048]; int cxm_nmsg;
int cxm_n; int cxm_on;
/* The tables of units have room for cxm_cap units and one more (cxm_room grows them; no fixed number of units) */
static int cxm_cap;
int *cxm_warn_last; /* per unit: the last warning shown */
char **cxm_arg;
char (*cxm_path)[CXM_PATHW];
char (*cxm_name)[CXM_NAMEW];
char (*cxm_stem)[CXM_NAMEW];
int *cxm_iscx; int *cxm_lib;
static char *cxm_lists; /* the file has an export list, used as a module or not */
static char ***cxm_check_names; /* explicit exports retained for command-line modules in cx check */
static char *cxm_module_decl; /* the file declares a module, even without an export list */
/* A C module (CX-M-7): a used .c file with a module line.  Its text is C, so the scan of this file reads its
   directives only; what it defines is read after the preprocessor.  cxm_seen: the uses of a unit were read. */
static int *cxm_cmod, *cxm_seen;
int **cxm_use; int *cxm_nuse; static int *cxm_usecap; /* the uses of each unit: a row grows as it fills */
/* per use, the imported symbol and its alias (both empty = import the whole module) */
cxm_str **cxm_usym; cxm_str **cxm_ualias;
int **cxm_uline;
char **cxm_reach; /* 2: the file uses that one itself, 1: only through others */
int *cxm_topo; int cxm_ntopo; int *cxm_color; int *cxm_stk; int cxm_nstk;
char *cxm_ift; int cxm_nift; int cxm_iftcap;
int *cxm_tb; int *cxm_te; int *cxm_fb; int *cxm_fe;
char (*cxm_sha)[17];
char (*cxm_full)[CXM_PATHW]; char (*cxm_typ)[CXM_PATHW];
int **cxm_inc; int *cxm_ninc; static int *cxm_inccap; /* the interfaces that each unit includes; a row grows as it fills */
/* renamed-CXIF path pool; cxm_inc[u][k] < 0 means cxm_renpool[-(x)-1] */
char (*cxm_renpool)[CXM_PATHW]; int cxm_nren; static int cxm_rencap;
/* body-symbol rename: cxm_bodysrc[v] is a rewritten source of module v ("#define sym alias" head),
   empty = compile the original source.  One rename per module (the common case).
   Only for a compiler that takes every file on its own (cxm_separate, set by tools/cxcc.cx): cx reads all files as one
   text, where such a macro would reach the names of the files that use the module, and asks cxm_fn_home instead. */
char (*cxm_bodysrc)[CXM_PATHW];
int cxm_separate;
/* 1 + the first unit that names the functions of module v one by one, 0 for none (cxm_alone); cxm_named: a use names one */
static int *cxm_namer; static int cxm_named;
/* `#pragma unisa export NAME[,NAME...]` of the unit being scanned (reset by every cxm_scan): the public names,
   and the line of each (cxm_expl).  cxm_modseen: the unit's `#pragma unisa module` line was already read. */
cxm_str *cxm_exp; static int *cxm_expl; int cxm_nexp; int cxm_expcap; int cxm_modseen;
/* `#pragma unisa owns NAME [NAME...]` of the unit being scanned (mode 0, reset by every cxm_scan): functions that
   return an owned block (prd_cx.md 11.7); cxm_ownl is the pragma line.  A unit without owns never reads these. */
cxm_str *cxm_own; int *cxm_ownl; int cxm_nown; int cxm_owncap;
/* `#pragma unisa safe` (cxm_safe: its line) and `#pragma unisa unsafe NAME...` of the scanned unit (plans/v0.0.77.md
   P5); cxf_rel: one-line `#define NAME(x) free(x)` releaser macros seen by the scan (blanked lines keep no text) */
int (*cxm_packaged)(const char *path); /* `cx check`, where a .cx unit without safe is warned of what is proved: PATH is of the library, whose users cannot change it */
int cxm_unproven, cxm_list; /* what `cx check` counts in the files of the command line, and whether it names each */
int cxm_safe; cxm_str *cxm_uns; int *cxm_unsl; int cxm_nuns; int cxm_unscap;
cxm_str *cxm_imp; int cxm_nimp; int cxm_impcap;
#define CXF_R 32
static char *cxf_rel[CXF_R]; static int cxf_nrel;
/* exported and defined names: kind 0 a module's function, 1 a module's type name (typedef, "struct T", enum
   constant), 2 a non-static function defined by a unit that is not a module, 3 a module's non-static function
   that is not public (no prototype in the interface; only names the owner of a refused call), 4 a macro and
   5 a type name, tag or enum constant that the module lists in `#pragma cx export` (a tag without its keyword) */
cxm_str *cxm_sym; int *cxm_symu; int *cxm_syml; int *cxm_symk;
int *cxm_symb; int *cxm_syme; int cxm_nsym; int cxm_symcap;
static int cxm_hd[512], *cxm_hn, *cxm_cb; /* name hash chains: index + 1, zero is end */
/* the file being scanned: its items and macros */
int *cxm_ib; int *cxm_ie; int *cxm_ibody; int *cxm_iline; int *cxm_icond;
int *cxm_ikind; int cxm_nitem; int cxm_icap;
static int *cxm_pk;
cxm_str *cxm_mac; int cxm_nmac; int cxm_maccap;
/* the text of each #define after the word (cxm_macb: its place in cxm_mact), its line, and whether it stands under #if or an
   #undef follows */
static int *cxm_macb, *cxm_macln; static char *cxm_macbad; /* 1: defined or undefined under #if, 2: undefined after it, 4: being read */
static char *cxm_mact; static int cxm_nmact, cxm_mactcap;
/* the macros of all units of the plan, for the calls of them in other units: name, unit, and what cxm_macgives says */
static cxm_str *cxm_seenm; static int *cxm_seenmu, cxm_nseenm, cxm_seenmcap;
static int cxm_nlisted; /* symbols that an export list names */
int cxm_nsplit; /* pairs of types with one name in two units that a file reaches, not both public or one of them renamed there */
int cxm_ntalias; /* uses that give a type another name */
int cxm_nqual; /* uses that give a module another name */
static char *cxm_haslist;
/* -funit: cxm_expand keeps only the command-line units. Their direct `use`
   still yields a CXIF declaration; the used modules' bodies stay out of the
   object, so their functions are undefined references for the link. */
int cxm_funit; int cxm_rootn;
/* function declarators this unit itself writes (a prototype or a definition). A call is visible when the
   name is here or exported by a module this unit directly uses. */
#define CXM_LOCS_INIT 4096
cxm_str *cxm_locn; int cxm_nloc; int cxm_loccap;
int cxm_badcalls;
enum { CXM_MISS_ALIAS, CXM_MISS_CALL, CXM_MISS_USE }; /* q::name; a call of the plain name; #pragma cx use module::name */
int cxm_missing(int owner, const char *path, int line, const char *said, const char *name, int way);
int cxm_missed(void);
int cxm_tokb; int cxm_tokl;

int cxm_len(char *s) { int n; n = 0; while (s[n]) n = n + 1; return n; }
int cxm_eq(char *a, char *b) { int k; k = 0; while (a[k] && a[k] == b[k]) k = k + 1; return a[k] == b[k]; }
int cxm_eqsn(char *a, char *b, int n) { int k = 0; while (a[k]) k++; if (k != n) return 0; for (k = 0; k < n; k++) if (a[k] != b[k]) return 0; return 1; }
int cxm_eqn(char *a, int n, char *b) { int k; k = 0; while (k < n && b[k] && a[k] == b[k]) k = k + 1; return k == n && b[k] == 0; }
/* What the plan holds of a unit, so that it reads each file once and scans it once: TEXT is what cxm_load made after the scan blanked
   its directives, RAW the NRAW bytes before that: all of them when WHOLE, else only the runs that differ, each as its place, its
   size and its bytes.  TABLES are the results of that scan.  INC: the unit has an #include.
   REC: the record of the unit, taken (REC_HAVE, then RAW is the file as it was read) or in the making (REC_MAKE, under KEY). */
enum { REC_NONE, REC_HAVE, REC_MAKE };
static struct cxm_hold {
    char *raw, *text, *tables, *rec; int nraw, whole, nruns, n, inc, nitem, nmac, nmact, nexp, modseen, state, nrec, reccap; char key[65];
} *cxm_held;
static void cxm_rec_forget(int u) {
    struct cxm_hold *h = &cxm_held[u];
    free(h->rec); h->rec = 0; h->nrec = h->reccap = 0; h->state = REC_NONE;
}
static void cxm_forget(int u) {
    free(cxm_held[u].raw); free(cxm_held[u].text); free(cxm_held[u].tables); free(cxm_held[u].rec);
    memset(&cxm_held[u], 0, sizeof cxm_held[u]);
}
/* A record is a row of parts, in this order: H the digest of the text; U each use; M each macro and what it gives; P whether the
   module has an export list; S each symbol; I the interface text and the size of its types; L each function that the file declares
   and C each one that it calls, as they come; E the end.  A part is its letter, then its numbers, 4 bytes each, then its strings,
   each with its size in front and a zero byte behind. */
static int cxm_rec_shape(int tag, int *ints) {
    *ints = tag == 'S' ? 4 : tag == 'U' || tag == 'M' || tag == 'P' || tag == 'I';
    return tag == 'U' ? 3 : tag != 'P' && tag != 'E';
}
static void cxm_rec_bytes(const char *s, int n) {
    if (cxm_recu < 0 || cxm_recbad) return;
    struct cxm_hold *h = &cxm_held[cxm_recu];
    if (n > (1 << 24) - h->nrec) { cxm_recbad = 1; return; }
    if (h->nrec + n > h->reccap) {
        int cap = h->reccap ? h->reccap : 4096;
        while (cap < h->nrec + n) cap *= 2;
        char *p = (char *)realloc(h->rec, (size_t)cap);
        if (!p) { cxm_recbad = 1; return; }
        h->rec = p; h->reccap = cap;
    }
    memcpy(h->rec + h->nrec, s, (size_t)n); h->nrec = h->nrec + n;
}
static void cxm_rec_tag(int tag) { char c = (char)tag; cxm_rec_bytes(&c, 1); }
static void cxm_rec_int(int v) { char b[4]; for (int k = 0; k < 4; k++) b[k] = (char)((unsigned)v >> 8 * k & 255); cxm_rec_bytes(b, 4); }
static void cxm_rec_str(const char *s, int n) { cxm_rec_int(n); cxm_rec_bytes(s, n); cxm_rec_bytes("", 1); }
/* the plan works on unit U for its record, if one is made */
static void cxm_rec_on(int u) { cxm_recbad = 0; cxm_recu = cxm_held[u].state == REC_MAKE ? u : -1; }
static void cxm_rec_off(void) { if (cxm_recu >= 0 && cxm_recbad) cxm_rec_forget(cxm_recu); cxm_recu = -1; }
/* the part at AT of a record: 0 when it is not whole */
struct cxm_part { int at, tag, v[4], l[3]; char *s[3]; };
static int cxm_rec_num(const char *p) { return (int)((p[0] & 255u) | (p[1] & 255u) << 8 | (p[2] & 255u) << 16 | (p[3] & 255u) << 24); }
static int cxm_rec_next(char *p, int n, struct cxm_part *r) {
    int ints, strs, at = r->at;
    if (at >= n) return 0;
    r->tag = p[at++]; strs = cxm_rec_shape(r->tag, &ints);
    for (int k = 0; k < ints; k++, at += 4) { if (n - at < 4) return 0; r->v[k] = cxm_rec_num(p + at); }
    for (int k = 0; k < strs; k++) {
        if (n - at < 5) return 0;
        int l = r->l[k] = cxm_rec_num(p + at);
        if (l < 0 || l > n - at - 5 || p[at + 4 + l] || memchr(p + at + 4, 0, (size_t)l)) return 0;
        r->s[k] = p + at + 4; at += l + 5;
    }
    r->at = at;
    return 1;
}
/* 1 when P[0..N) is a record that the plan can use: every part in its place, each number and size in its range */
static int cxm_rec_ok(char *p, int n) {
    static const char order[] = "HUMPSILCE";
    struct cxm_part r; int stage = 0, far = 0, seen[9] = {0};
    r.at = 0;
    while (cxm_rec_next(p, n, &r)) {
        const char *in = r.tag ? strchr(order, r.tag) : 0;
        int k = in ? (int)(in - order) : 0, a = r.v[0];
        if (!in || k < stage) return 0;
        stage = k - (r.tag == 'C');                  /* L and C come in any order */
        if (seen[k]++ && !strchr("UMSLC", r.tag)) return 0;
        if (r.tag == 'H' && r.l[0] != 16) return 0;
        if (r.tag == 'U' && (a < 1 || r.l[0] < 1 || r.l[0] >= CXM_NAMEW)) return 0;
        if ((r.tag == 'M' && (a < 0 || a > 2)) || (r.tag == 'P' && (a < 0 || a > 1))) return 0;
        if (strchr("MSLC", r.tag) && r.l[0] < 1) return 0;
        if (r.tag == 'S') {
            int b = r.v[2], e = r.v[3];
            if (a < 0 || r.v[1] < -1 || r.v[1] > 5 || r.v[1] == 2 || (b < 0 ? b != -1 || e != -1 || r.v[1] != 1 : e < b)) return 0;
            if (e > far) far = e;
        }
        if (r.tag == 'I' && (a < 0 || a > r.l[0] || far > r.l[0])) return 0;
        if (r.tag == 'E') return r.at == n && seen[0] && seen[3] && seen[5];
    }
    return 0;
}

/* ASCII identifier bytes. Non-ASCII entries are zero-initialized. */
static const char cxm_idchars[256] =
    "0000000000000000" /* 00-0f */
    "0000000000000000" /* 10-1f */
    "0000000000000000" /* 20-2f */
    "1111111111000000" /* 30-3f */
    "0111111111111111" /* 40-4f */
    "1111111111100001" /* 50-5f */
    "0111111111111111" /* 60-6f */
    "1111111111100000"; /* 70-7f */
#define cxm_idch(c) (cxm_idchars[(unsigned char)(c)] == '1')
int cxm_cpy(char *d, char *s, int cap) { int k; k = 0; while (s[k] && k < cap - 1) { d[k] = s[k]; k = k + 1; } d[k] = 0; return k; }
int cxm_cpyn(char *d, char *s, int n, int cap) { int k; k = 0; while (k < n && k < cap - 1) { d[k] = s[k]; k = k + 1; } d[k] = 0; return k; }
/* the message buffer: "cx: ..." lines to stderr */
int cxm_m(char *s) { while (*s && cxm_nmsg < 2000) { cxm_msg[cxm_nmsg] = *s; cxm_nmsg = cxm_nmsg + 1; s = s + 1; } return 0; }
int cxm_mn(char *s, int n) { int k; k = 0; while (k < n && cxm_nmsg < 2000) { cxm_msg[cxm_nmsg] = s[k]; cxm_nmsg = cxm_nmsg + 1; k = k + 1; } return 0; }
int cxm_md(int v) { char d[16]; int n; n = 0; if (v == 0) { d[0] = '0'; n = 1; } while (v > 0) { d[n] = '0' + v % 10; v = v / 10; n = n + 1; } while (n > 0) { n = n - 1; cxm_mn(d + n, 1); } return 0; }
int cxm_start(int u, int line) {         /* "cx: PATH:LINE: " (no location when u < 0) */
    cxm_nmsg = 0; cxm_recbad = 1; cxm_m("cx: ");
    if (u >= 0) { cxm_m(cxm_arg[u]); cxm_m(":"); cxm_md(line); cxm_m(": "); }
    return 0;
}
int cxm_fail(void) { cxm_m("\n"); cxm_say(2, cxm_msg, cxm_nmsg); return 1; }
/* P, a table of OLD elements of SIZE bytes, with room for CAP: the new ones zero, or 0 when out of memory (P stays) */
static void *cxm_more(void *p, size_t size, int old, int cap) {
    char *q = (char *)realloc(p, size * (size_t)cap);
    if (q && cap > old) memset(q + size * (size_t)old, 0, size * (size_t)(cap - old));
    return q;
}
static int cxm_nomem(char *what) { cxm_start(0 - 1, 0); cxm_m("out of memory growing "); cxm_m(what); cxm_m(" to "); cxm_md(cxm_cap); cxm_m(" units"); return cxm_fail(); }
#define CXM_GROW(t) do { void *q_ = cxm_more((void *)(t), sizeof *(t), old + 1, cap + 1); if (!q_) return cxm_nomem(#t); (t) = q_; } while (0)
/* room for unit U and the one after it in every table of units, each grown to twice its size as often as needed;
   1 after a message when out of memory */
int cxm_room(int u) {
    int old = cxm_cap, cap = cxm_cap ? cxm_cap : 4, k; /* most programs are one unit: a cold start zeroes little */
    if (u < cxm_cap) return 0;
    while (cap <= u) cap = cap * 2;
    if (!old) old = 0 - 1; /* nothing to keep */
    CXM_GROW(cxm_arg); CXM_GROW(cxm_path); CXM_GROW(cxm_name); CXM_GROW(cxm_stem); CXM_GROW(cxm_iscx); CXM_GROW(cxm_lib);
    CXM_GROW(cxm_lists); CXM_GROW(cxm_module_decl); CXM_GROW(cxm_cmod); CXM_GROW(cxm_seen); CXM_GROW(cxm_use); CXM_GROW(cxm_nuse);
    CXM_GROW(cxm_usym); CXM_GROW(cxm_ualias); CXM_GROW(cxm_uline); CXM_GROW(cxm_topo); CXM_GROW(cxm_color); CXM_GROW(cxm_stk);
    CXM_GROW(cxm_tb); CXM_GROW(cxm_te); CXM_GROW(cxm_fb); CXM_GROW(cxm_fe); CXM_GROW(cxm_sha); CXM_GROW(cxm_full); CXM_GROW(cxm_typ);
    CXM_GROW(cxm_ninc); CXM_GROW(cxm_bodysrc); CXM_GROW(cxm_namer); CXM_GROW(cxm_haslist); CXM_GROW(cxm_held); CXM_GROW(cxm_warn_last);
    CXM_GROW(cxm_reach); CXM_GROW(cxm_inc); CXM_GROW(cxm_inccap); CXM_GROW(cxm_usecap);
    CXM_GROW(cxm_check_names);
    if (old < 0) old = 0; else old = old + 1;
    for (k = 0; k <= cap; k++) { /* the rows of the square table, one more column each for every unit */
        void *r = cxm_more(cxm_reach[k], 1, k < old ? cxm_cap + 1 : 0, cap + 1);
        if (!r) return cxm_nomem("cxm_reach");
        cxm_reach[k] = r;
    }
    cxm_cap = cap;
    return 0;
}
/* room for one more interface in the row of unit U */
static int cxm_incroom(int u) {
    int cap = cxm_inccap[u] ? cxm_inccap[u] * 2 : 8;
    if (cxm_ninc[u] < cxm_inccap[u]) return 0;
    void *q = cxm_more((void *)cxm_inc[u], sizeof(int), cxm_inccap[u], cap);
    if (!q) return cxm_nomem("cxm_inc");
    cxm_inc[u] = q; cxm_inccap[u] = cap;
    return 0;
}
/* room for one more use in the row of unit U: the uses of a unit have no fixed number */
static int cxm_useroom(int u) {
    int old = cxm_usecap[u], cap = old ? old * 2 : 8;
    void *q;
    if (cxm_nuse[u] < old) return 0;
    if (!(q = cxm_more((void *)cxm_use[u], sizeof(int), old, cap))) return cxm_nomem("cxm_use");
    cxm_use[u] = q;
    if (!(q = cxm_more((void *)cxm_uline[u], sizeof(int), old, cap))) return cxm_nomem("cxm_uline");
    cxm_uline[u] = q;
    if (!(q = cxm_more((void *)cxm_usym[u], sizeof(cxm_str), old, cap))) return cxm_nomem("cxm_usym");
    cxm_usym[u] = q;
    if (!(q = cxm_more((void *)cxm_ualias[u], sizeof(cxm_str), old, cap))) return cxm_nomem("cxm_ualias");
    cxm_ualias[u] = q;
    cxm_usecap[u] = cap;
    return 0;
}
/* room for one more renamed interface path */
static int cxm_renroom(void) {
    int cap = cxm_rencap ? cxm_rencap * 2 : 64;
    if (cxm_nren < cxm_rencap) return 0;
    void *q = cxm_more((void *)cxm_renpool, sizeof *cxm_renpool, cxm_rencap, cap);
    if (!q) return cxm_nomem("cxm_renpool");
    cxm_renpool = q; cxm_rencap = cap;
    return 0;
}
/* Bound warning bytes as well as lines so a later error fits in a 4 KiB receipt. */
#define CXM_WARN_MAX 4
#define CXM_WARN_PATH 384

int cxm_warn_shown, cxm_warn_hidden;

static void cxm_warn_reset(void) {
    for (int u = 0; u < cxm_cap; u++) cxm_warn_last[u] = 0;
    cxm_warn_shown = 0;
    cxm_warn_hidden = 0;
}

static void cxm_warn_old(int u, int line) {
    /* Explicit inputs can name the same normalized file more than once. */
    for (int v = 0; v < u; v++) {
        if (cxm_eq(cxm_path[v], cxm_path[u])) { u = v; break; }
    }
    int last = cxm_warn_last[u];
    cxm_recbad = 1;
    if (line <= last) return; /* Later scans revisit the same file from line 1. */
    cxm_warn_last[u] = line;
    if (last || cxm_warn_shown >= CXM_WARN_MAX) {
        cxm_warn_hidden++;
        return;
    }
    cxm_warn_shown++;
    int length = cxm_len(cxm_arg[u]);
    cxm_start(-1, 0);
    cxm_mn(cxm_arg[u], length > CXM_WARN_PATH ? CXM_WARN_PATH : length);
    if (length > CXM_WARN_PATH) cxm_m("...");
    cxm_m(":"); cxm_md(line); cxm_m(": ");
    cxm_m("warning: #pragma unisa is deprecated. Use #pragma cx instead.\n");
    cxm_say(2, cxm_msg, cxm_nmsg);
}

static void cxm_warn_summary(void) {
    if (!cxm_warn_hidden) return;
    cxm_start(-1, 0);
    cxm_m("warning: "); cxm_md(cxm_warn_hidden);
    cxm_m(" more old-spelling pragmas. Use #pragma cx instead.\n");
    cxm_say(2, cxm_msg, cxm_nmsg);
}
static void cxm_warn_line(int u, int line, const char *text) {
    cxm_start(u, line);
    cxm_m("warning: ");
    cxm_m((char *)text);
    cxm_m("\n");
    cxm_say(2, cxm_msg, cxm_nmsg);
}
/* the out buffer: generated text */
static int cxm_grow_src(int need) {
    int ncap = cxm_srccap ? cxm_srccap : CXM_SRCMAX_INIT;
    while (ncap < need) { if (ncap > (1 << 29)) return 1; ncap *= 2; }
    char *p = (char *)realloc(cxm_src, (size_t)ncap + 1);
    if (!p) return 1;
    cxm_src = p; cxm_srccap = ncap; return 0;
}
static char *cxm_cmp_dyn;
static int cxm_cmp_cap;
static int cxm_out_err;
static int cxm_grow_cmp(int need) {
    int ncap = cxm_cmp_cap ? cxm_cmp_cap : CXM_IFMAX_INIT;
    while (ncap < need) { if (ncap > (1 << 29)) return 1; ncap *= 2; }
    char *p = (char *)realloc(cxm_cmp_dyn, (size_t)ncap + 1);
    if (!p) return 1;
    cxm_cmp_dyn = p; cxm_cmp_cap = ncap; return 0;
}
static int cxm_rd_cmp(char *path) {
    if (!cxm_cmp_cap && cxm_grow_cmp(CXM_IFMAX_INIT)) return 0 - 2;
    for (;;) {
        int n = cxm_rd(path, cxm_cmp_dyn, cxm_cmp_cap);
        if (n != 0 - 2) return n;
        if (cxm_cmp_cap > (1 << 29) || cxm_grow_cmp(cxm_cmp_cap * 2)) return 0 - 2;
    }
}
static int cxm_rd_dyn(char *path) {
    if (!cxm_srccap && cxm_grow_src(CXM_SRCMAX_INIT)) return 0 - 2;
    for (;;) {
        int n = cxm_rd(path, cxm_src, cxm_srccap);
        if (n != 0 - 2) return n;
        if (cxm_srccap > (1 << 29) || cxm_grow_src(cxm_srccap * 2)) return 0 - 2;
    }
}
static int cxm_grow_out(int need) {
    int ncap = cxm_outcap ? cxm_outcap : CXM_IFMAX_INIT;
    while (ncap < need) { if (ncap > (1 << 29)) { cxm_out_err = 1; return 1; } ncap *= 2; }
    char *p = (char *)realloc(cxm_out, (size_t)ncap + 1);
    if (!p) { cxm_out_err = 1; return 1; }
    cxm_out = p; cxm_outcap = ncap; return 0;
}
static int cxm_grow_ift(int need) {
    int ncap = cxm_iftcap ? cxm_iftcap : CXM_IFMAX_INIT;
    while (ncap < need) { if (ncap > (1 << 29)) return 1; ncap *= 2; }
    char *p = (char *)realloc(cxm_ift, (size_t)ncap + 1);
    if (!p) return 1;
    cxm_ift = p; cxm_iftcap = ncap; return 0;
}
static int cxm_grow_exp(int u, int line) {
    int ncap = cxm_expcap ? cxm_expcap * 2 : CXM_MAXEXP_INIT;
    if (ncap <= cxm_expcap) { cxm_start(u, line); cxm_m("out of memory growing CXM_MAXEXP"); return cxm_fail(); }
    cxm_str *p = (cxm_str *)realloc(cxm_exp, (size_t)ncap * sizeof(cxm_str));
    if (!p) { cxm_start(u, line); cxm_m("out of memory growing CXM_MAXEXP"); return cxm_fail(); }
    cxm_exp = p;
    int *pl = (int *)realloc(cxm_expl, (size_t)ncap * sizeof(int));
    if (!pl) { cxm_start(u, line); cxm_m("out of memory growing CXM_MAXEXP"); return cxm_fail(); }
    cxm_expl = pl; cxm_expcap = ncap; return 0;
}
static int cxm_grow_own(int u, int line) {
    int ncap = cxm_owncap ? cxm_owncap * 2 : CXM_MAXEXP_INIT;
    cxm_str *p = (cxm_str *)realloc(cxm_own, (size_t)ncap * sizeof(cxm_str));
    if (!p) { cxm_start(u, line); cxm_m("out of memory growing CXM_MAXEXP (owns)"); return cxm_fail(); } cxm_own = p;
    int *pl = (int *)realloc(cxm_ownl, (size_t)ncap * sizeof(int));
    if (!pl) { cxm_start(u, line); cxm_m("out of memory growing CXM_MAXEXP (owns)"); return cxm_fail(); } cxm_ownl = pl;
    cxm_owncap = ncap; return 0;
}
static int cxm_grow_uns(int u, int line) {
    int ncap = cxm_unscap ? cxm_unscap * 2 : CXM_MAXEXP_INIT;
    cxm_str *p = (cxm_str *)realloc(cxm_uns, (size_t)ncap * sizeof(cxm_str));
    if (!p) { cxm_start(u, line); cxm_m("out of memory growing CXM_MAXEXP (unsafe)"); return cxm_fail(); } cxm_uns = p;
    int *pl = (int *)realloc(cxm_unsl, (size_t)ncap * sizeof(int));
    if (!pl) { cxm_start(u, line); cxm_m("out of memory growing CXM_MAXEXP (unsafe)"); return cxm_fail(); } cxm_unsl = pl;
    cxm_unscap = ncap; return 0;
}
static int cxm_grow_imp(int u, int line) {
    int ncap = cxm_impcap ? cxm_impcap * 2 : CXM_MAXEXP_INIT;
    cxm_str *p = (cxm_str *)realloc(cxm_imp, (size_t)ncap * sizeof(cxm_str));
    if (!p) { cxm_start(u, line); cxm_m("out of memory growing CXM_MAXEXP (import)"); return cxm_fail(); }
    cxm_imp = p; cxm_impcap = ncap; return 0;
}
static int cxm_grow_syms(int u, int line) {
    int ncap = cxm_symcap ? cxm_symcap * 2 : CXM_SYMS_INIT;
    cxm_str *ps = (cxm_str *)realloc(cxm_sym, (size_t)ncap * sizeof(cxm_str));
    if (!ps) { cxm_start(u, line); cxm_m("out of memory growing CXM_SYMS"); return cxm_fail(); } cxm_sym = ps;
    int *p;
    p = (int *)realloc(cxm_symu, (size_t)ncap * sizeof(int)); if (!p) { cxm_start(u, line); cxm_m("out of memory growing CXM_SYMS"); return cxm_fail(); } cxm_symu = p;
    p = (int *)realloc(cxm_syml, (size_t)ncap * sizeof(int)); if (!p) { cxm_start(u, line); cxm_m("out of memory growing CXM_SYMS"); return cxm_fail(); } cxm_syml = p;
    p = (int *)realloc(cxm_symk, (size_t)ncap * sizeof(int)); if (!p) { cxm_start(u, line); cxm_m("out of memory growing CXM_SYMS"); return cxm_fail(); } cxm_symk = p;
    p = (int *)realloc(cxm_symb, (size_t)ncap * sizeof(int)); if (!p) { cxm_start(u, line); cxm_m("out of memory growing CXM_SYMS"); return cxm_fail(); } cxm_symb = p;
    p = (int *)realloc(cxm_syme, (size_t)ncap * sizeof(int)); if (!p) { cxm_start(u, line); cxm_m("out of memory growing CXM_SYMS"); return cxm_fail(); } cxm_syme = p;
    p = (int *)realloc(cxm_hn, (size_t)ncap * sizeof(int)); if (!p) { cxm_start(u, line); cxm_m("out of memory growing CXM_SYMS"); return cxm_fail(); } cxm_hn = p;
    p = (int *)realloc(cxm_cb, (size_t)ncap * sizeof(int)); if (!p) { cxm_start(u, line); cxm_m("out of memory growing CXM_SYMS"); return cxm_fail(); } cxm_cb = p;
    cxm_symcap = ncap; return 0;
}
static int cxm_grow_macros(int u, int line) {
    int ncap = cxm_maccap ? cxm_maccap * 2 : CXM_MACROS_INIT;
    cxm_str *p = (cxm_str *)realloc(cxm_mac, (size_t)ncap * sizeof(cxm_str));
    if (p) cxm_mac = p;
    int *pb = p ? (int *)realloc(cxm_macb, (size_t)ncap * sizeof(int)) : 0;
    if (pb) cxm_macb = pb;
    int *pl = pb ? (int *)realloc(cxm_macln, (size_t)ncap * sizeof(int)) : 0;
    if (pl) cxm_macln = pl;
    char *pc = pl ? (char *)realloc(cxm_macbad, (size_t)ncap) : 0;
    if (!pc) { cxm_start(u, line); cxm_m("out of memory growing CXM_MACROS"); return cxm_fail(); }
    cxm_macbad = pc; cxm_maccap = ncap; return 0;
}
/* keep s[b..e), the text of the newest macro, and a newline: a scan of one text stops there */
static int cxm_mackeep(int u, int line, char *s, int b, int e) {
    int n = e - b + 1;
    if (cxm_nmact > (1 << 29) - n) { cxm_start(u, line); cxm_m("out of memory growing CXM_MACROS"); return cxm_fail(); }
    if (cxm_nmact + n > cxm_mactcap) {
        int ncap = cxm_mactcap ? cxm_mactcap : 16384;
        while (ncap < cxm_nmact + n) ncap *= 2;
        char *p = (char *)realloc(cxm_mact, (size_t)ncap);
        if (!p) { cxm_start(u, line); cxm_m("out of memory growing CXM_MACROS"); return cxm_fail(); }
        cxm_mact = p; cxm_mactcap = ncap;
    }
    memcpy(cxm_mact + cxm_nmact, s + b, (size_t)n - 1);
    cxm_mact[cxm_nmact + n - 1] = '\n';
    cxm_macb[cxm_nmac - 1] = cxm_nmact; cxm_macln[cxm_nmac - 1] = line;
    cxm_nmact = cxm_nmact + n;
    return 0;
}
static int cxm_grow_locs(int u) {
    int ncap = cxm_loccap ? cxm_loccap * 2 : CXM_LOCS_INIT;
    cxm_str *pn = (cxm_str *)realloc(cxm_locn, (size_t)ncap * sizeof(cxm_str));
    if (!pn) { cxm_start(u, 1); cxm_m("out of memory growing CXM_LOCS"); return cxm_fail(); } cxm_locn = pn;
    cxm_loccap = ncap; return 0;
}
int cxm_o(char *s) { if (cxm_out_err) return 1; while (*s) { if (cxm_nout >= cxm_outcap && cxm_grow_out(cxm_nout + 1)) { cxm_out_err = 1; return 1; } cxm_out[cxm_nout] = *s; cxm_nout = cxm_nout + 1; s = s + 1; } return 0; }
int cxm_on2(char *s, int n) { int k = 0; if (cxm_out_err) return 1; if (cxm_nout + n > cxm_outcap && cxm_grow_out(cxm_nout + n)) { cxm_out_err = 1; return 1; } while (k < n) { cxm_out[cxm_nout] = s[k]; cxm_nout = cxm_nout + 1; k = k + 1; } return 0; }
/* decimal v into the out buffer (cxm_md writes the message buffer, not generated text) */
int cxm_od(int v) { char d[16]; int n; n = 0; if (v == 0) { d[0] = '0'; n = 1; } while (v > 0) { d[n] = '0' + v % 10; v = v / 10; n = n + 1; } while (n > 0) { n = n - 1; cxm_on2(d + n, 1); } return 0; }
/* like cxm_on2 over s[b..e), but every identifier token equal to SYM is written as
   ALIAS (both NUL-terminated; ALIAS empty means drop the rename).  Whitespace is
   copied as-is, so the rename is token-exact and never touches a longer name. */
int cxm_on_rename(char *s, int b, int e, char *sym, char *alias) {
    int i;
    i = b;
    while (i < e) {
        if (cxm_idch(s[i] & 255)) {
            int j = i; while (j < e && cxm_idch(s[j] & 255)) j = j + 1;
            if (sym && sym[0] && alias && alias[0] && cxm_eqn(s + i, j - i, sym)) { cxm_o(alias); }
            else { cxm_on2(s + i, j - i); }
            i = j;
        } else { cxm_on2(s + i, 1); i = i + 1; }
    }
    return 0;
}

/* lexical normalisation: no "." or empty segments, "x/.." folded; no filesystem query */
int cxm_norm(char *in, char *out) {
    int i; int o; int seg[256]; int ns; int b; int l;
    i = 0; o = 0; ns = 0;
    if (in[0] == '/') { out[0] = '/'; o = 1; i = 1; }
    while (in[i]) {
        b = i; while (in[i] && in[i] != '/') i = i + 1;
        l = i - b;
        if (in[i] == '/') i = i + 1;
        if (l == 0) continue;
        if (l == 1 && in[b] == '.') continue;
        if (l == 2 && in[b] == '.' && in[b + 1] == '.' && ns > 0) {
            if (!(out[seg[ns - 1]] == '.' && out[seg[ns - 1] + 1] == '.' && (out[seg[ns - 1] + 2] == '/' || seg[ns - 1] + 2 == o))) {
                ns = ns - 1; o = seg[ns]; out[o] = 0; continue;
            }
        }
        if (ns > 0 || (o > 0 && out[o - 1] != '/')) { out[o] = '/'; o = o + 1; }
        if (o + l >= CXM_PATHW - 4 || ns >= 255) return 1;
        seg[ns] = o; ns = ns + 1;
        while (l > 0) { out[o] = in[b]; o = o + 1; b = b + 1; l = l - 1; }
    }
    if (o == 0) { out[0] = '.'; o = 1; }
    out[o] = 0;
    return 0;
}
int cxm_iscxpath(char *p) { int n; n = cxm_len(p); return n >= 3 && p[n - 3] == '.' && p[n - 2] == 'c' && p[n - 1] == 'x'; }
int cxm_stemof(char *p, char *out) {
    int n; int b; n = cxm_len(p); b = n;
    while (b > 0 && p[b - 1] != '/') b = b - 1;
    if (n - b >= 3 && p[n - 3] == '.' && p[n - 2] == 'c' && p[n - 1] == 'x') n = n - 3;
    return cxm_cpyn(out, p + b, n - b, CXM_NAMEW);
}
/* a cx unit: the .cx suffix, or a suffix other than .c .h .s .S .o .a and a first line that is a shebang holding
   -run (a .c script with a shebang stays C).  The file is read here and again by cxm_load; a file that cannot be
   read is not a cx unit.  Named outside the cxm_ family on purpose: the projection (tools/cx0-extract.cx) makes
   every cxm_ function public in cx/compiler/cxmod.cx, and this helper is not part of that interface. */
static int cxu_iscxunit(char *p) {
    int n; int i; char *s;
    if (cxm_iscxpath(p)) return 1;
    n = cxm_len(p);
    if (n >= 2 && p[n - 2] == '.' && (p[n - 1] == 'c' || p[n - 1] == 'h' || p[n - 1] == 's' || p[n - 1] == 'S' || p[n - 1] == 'o' || p[n - 1] == 'a')) return 0;
    n = cxm_rd_cmp(p);
    if (n < 6) return 0;
    s = cxm_cmp_dyn; i = 0;
    if ((s[0] & 255) == 239 && (s[1] & 255) == 187 && (s[2] & 255) == 191) i = 3;
    if (s[i] != '#' || s[i + 1] != '!') return 0;
    i = i + 2;
    while (i + 3 < n && s[i] != '\n') {
        if (s[i] == '-' && s[i + 1] == 'r' && s[i + 2] == 'u' && s[i + 3] == 'n') return 1;
        i = i + 1;
    }
    return 0;
}
/* a module's compile path, kept for the whole process: the driver's unit cache keys on the path string, and a
   second plan in the same process (the forwarding restart) must hand out the same strings */
static char **cxm_kept; static int cxm_nkept, cxm_keptcap; /* the kept strings, open addressing in a power of two */
static unsigned cxm_hashn(char *s, int n) { unsigned h = 2166136261u; for (int k = 0; k < n; k++) h = (h ^ (unsigned char)s[k]) * 16777619u; return h; }
/* the kept copy of the N bytes at P (a name of any length, a path), or 0 when out of memory */
char *cxm_keepn(char *p, int n) {
    int i;
    if (2 * (cxm_nkept + 1) > cxm_keptcap) {
        int cap = cxm_keptcap ? cxm_keptcap * 2 : 256;
        char **t = (char **)calloc((size_t)cap, sizeof *t);
        if (!t) return 0;
        for (int k = 0; k < cxm_keptcap; k++) if (cxm_kept[k]) {
            i = (int)(cxm_hashn(cxm_kept[k], cxm_len(cxm_kept[k])) & (unsigned)(cap - 1));
            while (t[i]) i = (i + 1) & (cap - 1);
            t[i] = cxm_kept[k];
        }
        free(cxm_kept); cxm_kept = t; cxm_keptcap = cap;
    }
    i = (int)(cxm_hashn(p, n) & (unsigned)(cxm_keptcap - 1));
    while (cxm_kept[i]) { if (cxm_eqn(p, n, cxm_kept[i])) return cxm_kept[i]; i = (i + 1) & (cxm_keptcap - 1); }
    char *s = (char *)malloc((size_t)n + 1);
    if (!s) return 0;
    memcpy(s, p, (size_t)n); s[n] = 0;
    cxm_kept[i] = s; cxm_nkept = cxm_nkept + 1;
    return s;
}
char *cxm_keep(char *p) { return cxm_keepn(p, cxm_len(p)); }
/* the kept copy of the AN bytes at A and the BN bytes at B, one after the other */
static char *cxm_keep2(char *a, int an, char *b, int bn) {
    char *t = (char *)malloc((size_t)an + (size_t)bn + 1), *k;
    if (!t) return 0;
    memcpy(t, a, (size_t)an); memcpy(t + an, b, (size_t)bn);
    k = cxm_keepn(t, an + bn);
    free(t);
    return k;
}
/* the kept copy of the N bytes at P where no error can be handed back: out of memory ends the run */
static char *cxm_keepx(const char *p, int n) {
    char *k = cxm_keepn((char *)p, n);
    if (!k) { cxm_say(2, "cx: out of memory keeping a name\n", 33); exit(2); }
    return k;
}
/* the kept "WORD NAME" of a tag: struct, union or enum, one blank, the name */
static char *cxm_keeptag(const char *w, int wl, const char *n, int nl) {
    char *k = cxm_keep2((char *)w, wl, " ", 1), *t = k ? cxm_keep2(k, wl + 1, (char *)n, nl) : 0;
    if (!t) { cxm_say(2, "cx: out of memory keeping a name\n", 33); exit(2); }
    return t;
}
int cxm_find(char *path) { int u; u = 0; if (cxm_on == 0) return 0 - 1; while (u < cxm_n) { if (cxm_eq(cxm_arg[u], path) || (cxm_bodysrc[u][0] && cxm_eq(cxm_bodysrc[u], path))) return u; u = u + 1; } return 0 - 1; }
int cxm_flag(char *a) {
    if (cxm_eq(a, "-cx-plan")) { cxm_wantplan = 1; return 1; }
    if (cxm_eq(a, "-cx-interface")) { cxm_wantif = 1; return 1; }
    return 0;
}

/* The path of a .c file, for the lookup of `use` */
static int cxu_iscpath(const char *p) { int n = cxm_len((char *)p); return n >= 2 && p[n - 2] == '.' && p[n - 1] == 'c'; }

/* the length of the splice, a backslash and its line end, at S[I], or 0; S ends in a zero byte */
static int cxm_splice(const char *s, int i) {
    if (s[i] != '\\') return 0;
    return s[i + 1] == '\n' ? 2 : s[i + 1] == '\r' && s[i + 2] == '\n' ? 3 : 0;
}
static int cxm_unsplice(const char *s, int i) {
    for (int k; (k = cxm_splice(s, i)) != 0;) i += k;
    return i;
}
/* the length of the mark that cxm_clean leaves for a splice at S[I], or 0 */
static int cxm_mark(const char *s, int i) {
    if (s[i] != 1) return 0;
    return s[i + 1] == '\n' ? 2 : s[i + 1] == 1 && s[i + 2] == '\n' ? 3 : 0;
}
/* The end of the comment that starts at S[I], or I.  Its marks may be cut by splices, and a line comment that ends in
   one goes on in the next line (C99 5.1.1.2). */
static int cxm_comment(const char *s, int i, int n) {
    if (s[i] != '/') return i;
    int j = cxm_unsplice(s, i + 1);
    if (s[j] == '/') {
        for (j++; j < n && s[j] != '\n';) {
            int k = cxm_splice(s, j);
            j += k ? k : 1;
        }
        return j;
    }
    if (s[j] != '*') return i;
    for (j++; j < n; j++) {
        if (s[j] != '*') continue;
        int k = cxm_unsplice(s, j + 1);
        if (s[k] == '/') return k + 1;
    }
    return n;
}
/* clean the N bytes of cxm_src in place: each splice becomes \001, twice for a \r\n, + its newline, comments become blanks (their
   newlines and splices kept), a shebang line is blanked; strings and character constants are kept as they are */
static void cxm_clean(int n) {
    const unsigned char *classes = word_classes();
    char *s = cxm_src;
    int i = 0;
    cxm_nsrc = n; s[n] = 0;
    /* Match E2 P0S: only a complete UTF-8 BOM at physical source start. */
    if (n >= 3 && (s[0] & 255) == 239 && (s[1] & 255) == 187 && (s[2] & 255) == 191) { s[0] = ' '; s[1] = ' '; s[2] = ' '; i = 3; }
    if (i + 1 < n && s[i] == '#' && s[i + 1] == '!') { while (i < n && s[i] != '\n') { s[i] = ' '; i = i + 1; } }
    while (i < n) {
        int c = (unsigned char)s[i], kind = classes[c];
        if (!(kind & 32)) { i++; continue; }
        if (kind & 16) {
            int next = cxm_unsplice(s, i + 1);
            int sign = word_sign(c, s[next]);
            if (sign) {
                /* Preserve offsets and physical line numbers for the planner. */
                s[i] = sign;
                while (++i <= next) if (s[i] != '\n') s[i] = ' ';
                continue;
            }
            if (s[next] == c && c == '<') { i = next + 1; continue; }
        }
        if (c == '"' || c == 39) {
            i = i + 1;
            while (i < n && s[i] != c && s[i] != '\n') { if (s[i] == '\\' && i + 1 < n) i = i + 1; i = i + 1; }
            if (i < n && s[i] == c) i = i + 1;
            continue;
        }
        if (c != '/' && c != '\\') { i = i + 1; continue; }
        int end = cxm_comment(s, i, n), comment = end > i;
        if (!comment) end = i + 1;
        while (i < end) {
            int k = cxm_splice(s, i);
            if (k) {
                s[i] = s[i + k - 2] = 1; /* no blank for the \r: a name may go on behind the splice */
                i += k;
            } else {
                if (comment && s[i] != '\n') s[i] = ' ';
                i++;
            }
        }
    }
}
/* read unit u into cxm_src as it is */
static int cxm_fetch(char *path, int u) {
    int n = cxm_rd_dyn(path);
    if (n == 0 - 2) { cxm_start(u, 1); cxm_m("source too large for the module scan"); return cxm_fail(); }
    if (n < 0) return 0 - 1;
    cxm_nsrc = n; cxm_src[n] = 0;
    return 0;
}
/* read unit u into cxm_src and clean it */
int cxm_load(char *path, int u) {
    int r = cxm_fetch(path, u);
    if (r == 0) cxm_clean(cxm_nsrc);
    return r;
}
/* one token of s[i..e): an identifier or number, a string or character constant, or one punctuator; whitespace
   (and the splice mark) is skipped.  Sets cxm_tokb/cxm_tokl (0 at the end) and returns the index after it. */
int cxm_tok(char *s, int i, int e) {
    /* A module probe may tokenize a slice before any unit is cleaned. */
    static const unsigned char *cxm_classes;
    if (!cxm_classes) cxm_classes = word_classes();
    while (i < e && (s[i] & 255) <= 32) i++;
    cxm_tokb = i;
    if (i < e) {
        int kind = cxm_classes[(unsigned char)s[i]];
        if (kind & 1) {
            do { i++; } while (i < e && (cxm_classes[(unsigned char)s[i]] & 3));
        } else if (kind & 6) i += word_span(s + i, e - i, 0);
        else i++;
    }
    cxm_tokl = i - cxm_tokb;
    return i;
}
int cxm_is(char *s, char *w) { return cxm_eqn(s + cxm_tokb, cxm_tokl, w); }
/* 1 when the .c file PATH starts with `#pragma cx module NAME`; only blanks and comments may stand before it.
   NAME is checked by the scan of the unit. */
static int cxu_marked(char *path) {
    int n = cxm_rd_cmp(path), i = 0;
    char *s = cxm_cmp_dyn;
    if (n < 0) return 0;
    if (n >= 3 && (s[0] & 255) == 239 && (s[1] & 255) == 187 && (s[2] & 255) == 191) i = 3;
    for (;;) {
        while (i < n && (s[i] & 255) <= 32) i++;
        int after = i < n ? cxm_comment(s, i, n) : i;
        if (after > i) { i = after; continue; }
        if (i >= n || s[i] != '#') return 0;
        int e = i;
        while (e < n && s[e] != '\n') e++;
        i = cxm_tok(s, i + 1, e);
        if (!cxm_is(s, "pragma")) return 0;
        i = cxm_tok(s, i, e);
        if (!cxm_is(s, "cx")) return 0;
        cxm_tok(s, i, e);
        return cxm_is(s, "module");
    }
}
/* Storage classes and type specifiers; sizeof is not a declaration opener. */
int cxm_declword(char *t, int l) {
    if (l < 3) return 0;
    switch (t[0]) {
    case 'a':
        return (l == 4 && cxm_eqn(t, l, "auto"));
    case 'c':
        return (l == 4 && cxm_eqn(t, l, "char")) ||
               (l == 5 && cxm_eqn(t, l, "const"));
    case 'd':
        return (l == 6 && cxm_eqn(t, l, "double"));
    case 'e':
        return (l == 4 && cxm_eqn(t, l, "enum")) ||
               (l == 6 && cxm_eqn(t, l, "extern"));
    case 'f':
        return (l == 5 && cxm_eqn(t, l, "float"));
    case 'i':
        return (l == 6 && cxm_eqn(t, l, "inline")) ||
               (l == 3 && cxm_eqn(t, l, "int"));
    case 'l':
        return (l == 4 && cxm_eqn(t, l, "long"));
    case 'r':
        return (l == 8 && cxm_eqn(t, l, "register")) ||
               (l == 8 && cxm_eqn(t, l, "restrict"));
    case 's':
        return (l == 5 && cxm_eqn(t, l, "short")) ||
               (l == 6 && cxm_eqn(t, l, "signed")) ||
               (l == 6 && cxm_eqn(t, l, "static")) ||
               (l == 6 && cxm_eqn(t, l, "struct"));
    case 't':
        return (l == 7 && cxm_eqn(t, l, "typedef"));
    case 'u':
        return (l == 5 && cxm_eqn(t, l, "union")) ||
               (l == 8 && cxm_eqn(t, l, "unsigned"));
    case 'v':
        return (l == 4 && cxm_eqn(t, l, "void")) ||
               (l == 8 && cxm_eqn(t, l, "volatile"));
    case '_':
        return (l == 5 && cxm_eqn(t, l, "_Bool")) ||
               (l == 8 && cxm_eqn(t, l, "_Complex")) ||
               (l == 10 && cxm_eqn(t, l, "_Imaginary")) ||
               (l == 9 && cxm_eqn(t, l, "_Noreturn")) ||
               (l == 8 && cxm_eqn(t, l, "__inline")) ||
               (l == 10 && cxm_eqn(t, l, "__inline__")) ||
               (l == 10 && cxm_eqn(t, l, "__restrict")) ||
               (l == 12 && cxm_eqn(t, l, "__restrict__")) ||
               (l == 7 && cxm_eqn(t, l, "__const")) ||
               (l == 12 && cxm_eqn(t, l, "__volatile__")) ||
               (l == 10 && cxm_eqn(t, l, "__signed__")) ||
               (l == 13 && cxm_eqn(t, l, "__extension__")) ||
               (l == 13 && cxm_eqn(t, l, "_Thread_local"));
    default: return 0;
    }
}
int cxm_kw(char *t, int l) {
    return cxm_declword(t, l) || (l == 6 && cxm_eqn(t, l, "sizeof"));
}
/* skip a balanced group opened by the token just read (s[cxm_tokb] is the opener) */
int cxm_skipgrp(char *s, int i, int e) {
    int d; int o; int c;
    o = s[cxm_tokb]; c = o == '(' ? ')' : (o == '[' ? ']' : '}'); d = 1;
    while (i < e && d > 0) {
        i = cxm_tok(s, i, e); if (cxm_tokl == 0) break;
        if (cxm_tokl == 1 && s[cxm_tokb] == o) d = d + 1;
        if (cxm_tokl == 1 && s[cxm_tokb] == c) d = d - 1;
    }
    return i;
}
/* If the current token is a declaration annotation, consume its argument group. */
static int cxm_decl_annotation(char *s, int i, int e) {
    if (!cxm_is(s, "__attribute__") && !cxm_is(s, "__attribute") && !cxm_is(s, "__asm__")
        && !cxm_is(s, "__asm") && !cxm_is(s, "asm") && !cxm_is(s, "__declspec")
        && !cxm_is(s, "_Alignas")) return 0;
    int j = cxm_tok(s, i, e);
    return cxm_tokl == 1 && s[cxm_tokb] == '(' ? cxm_skipgrp(s, j, e) : i;
}

/* the declarator name of the declaration s[b..e): the first identifier that is not a keyword, a tag or a type
   name (an identifier followed by an identifier, '*' or "( *").  *isfn: the name is followed by '(' */
int cxm_dname(char *s, int b, int e, int *nb, int *nl, int *isfn) {
    int i; int j; int tb; int tl;
    i = b;
    while (i < e) {
        i = cxm_tok(s, i, e); if (cxm_tokl == 0) return 0;
        tb = cxm_tokb; tl = cxm_tokl;
        if (tl == 1 && s[tb] == '=') return 0;
        if (tl == 1 && (s[tb] == '{' || s[tb] == '[')) { i = cxm_skipgrp(s, i, e); continue; }
        if (!cxm_idch(s[tb] & 255) || (s[tb] >= '0' && s[tb] <= '9')) continue;
        if (cxm_eqn(s + tb, tl, "struct") || cxm_eqn(s + tb, tl, "union") || cxm_eqn(s + tb, tl, "enum")) {
            j = cxm_tok(s, i, e); if (cxm_tokl > 0 && cxm_idch(s[cxm_tokb] & 255)) i = j;
            continue;
        }
        j = cxm_decl_annotation(s, i, e);
        if (j) { i = j; continue; }
        if (cxm_kw(s + tb, tl)) continue;
        j = cxm_tok(s, i, e);
        int after;
        while ((after = cxm_decl_annotation(s, j, e)) != 0) j = cxm_tok(s, after, e);
        if (cxm_tokl > 0 && cxm_idch(s[cxm_tokb] & 255)) continue;
        if (cxm_tokl == 1 && s[cxm_tokb] == '*') continue;
        if (cxm_tokl == 1 && s[cxm_tokb] == '(') { cxm_tok(s, j, e); if (cxm_tokl == 1 && s[cxm_tokb] == '*') continue; cxm_tokb = j - 1; cxm_tokl = 1; }
        *nb = tb; *nl = tl; *isfn = cxm_tokl == 1 && s[cxm_tokb] == '(';
        return 1;
    }
    return 0;
}
/* keyword w at paren/brace depth 0 of s[b..e) (before an initializer) */
int cxm_haskw(char *s, int b, int e, char *w) {
    int i; int d;
    i = b; d = 0;
    while (i < e) {
        i = cxm_tok(s, i, e); if (cxm_tokl == 0) return 0;
        if (cxm_tokl == 1) {
            if (s[cxm_tokb] == '(' || s[cxm_tokb] == '[' || s[cxm_tokb] == '{') d = d + 1;
            if (s[cxm_tokb] == ')' || s[cxm_tokb] == ']' || s[cxm_tokb] == '}') d = d - 1;
            if (s[cxm_tokb] == '=' && d == 0) return 0;
        }
        if (d == 0 && cxm_is(s, w)) return 1;
    }
    return 0;
}
int cxm_firstis(char *s, int b, int e, char *w) {
    int i; i = b;
    while (i < e) {
        i = cxm_tok(s, i, e); if (cxm_tokl == 0) return 0;
        if (cxm_is(s, "const") || cxm_is(s, "volatile") || cxm_is(s, "__extension__")) continue;
        return cxm_is(s, w);
    }
    return 0;
}

/* the module name grammar: seg(.seg)*, seg = [a-z_][a-z0-9_]* */
int cxm_goodname(char *w, int n) {
    int i; int st;
    if (n <= 0 || n >= CXM_NAMEW) return 0;
    i = 0; st = 1;
    while (i < n) {
        if (w[i] == '.') { if (st) return 0; st = 1; i = i + 1; continue; }
        if (st) { if (!((w[i] >= 'a' && w[i] <= 'z') || w[i] == '_')) return 0; st = 0; }
        else { if (!((w[i] >= 'a' && w[i] <= 'z') || (w[i] >= '0' && w[i] <= '9') || w[i] == '_')) return 0; }
        i = i + 1;
    }
    return st == 0;
}
static int cxm_sameid(const char *a, const char *b) {
    long long x[7], y[7];
    return cxm_path_identity(a, x) > 0 && cxm_path_identity(b, y) > 0 &&
           x[0] == y[0] && x[1] == y[1];
}

/* Only a regular file with both timestamps has a cacheable identity. */
int cxm_identity(const char *path, long long id[7]) {
    return cxm_path_identity(path, id) == 2;
}

/* A lexical alias can still have different relative use dependencies. The
   caller checks those before merging units. An absent identity isn't equal. */
int cxm_samefile(char *a, char *b) {
    if (cxm_eq(a, b)) return 1;
    /* Avoid stat calls for unrelated basenames during the unit scan. */
    int i = cxm_len(a), j = cxm_len(b);
    while (i && a[i - 1] != '/') i--;
    while (j && b[j - 1] != '/') j--;
    if (!cxm_eq(a + i, b + j)) return 0;
    return cxm_sameid(a, b);
}
/* Two lexical entries of one physical module resolve their `use` names
   beside their own directories.  Equal resolved targets may merge; any
   differing target keeps the ambiguity and is refused by the caller. */
int cxm_deps_same(char *a, char *b) {
    char da[CXM_PATHW], db[CXM_PATHW], cand[CXM_PATHW], norm[CXM_PATHW];
    int n, k, la, lb, p, q;
    n = cxm_rd_cmp(a);
    if (n < 0) return 0;
    char *text = cxm_cmp_dyn;
    la = cxm_len(a); while (la > 0 && a[la - 1] != '/') la = la - 1;
    lb = cxm_len(b); while (lb > 0 && b[lb - 1] != '/') lb = lb - 1;
    if (la >= CXM_PATHW || lb >= CXM_PATHW) return 0;
    k = 0; while (k < la) { da[k] = a[k]; k = k + 1; } da[la] = 0;
    k = 0; while (k < lb) { db[k] = b[k]; k = k + 1; } db[lb] = 0;
    k = 0;
    while (k < n) {
        int start = k, end, at;
        while (k < n && text[k] != '\n') k = k + 1;
        end = k; if (k < n) k = k + 1;
        at = start; while (at < end && (text[at] == ' ' || text[at] == '\t')) at++;
        if (at >= end || text[at] != '#') continue;
        at++; while (at < end && (text[at] == ' ' || text[at] == '\t')) at++;
        if (at + 6 > end || !cxm_eqn(text + at, 6, "pragma")) continue;
        at += 6; while (at < end && (text[at] == ' ' || text[at] == '\t')) at++;
        if (at + 5 > end || !cxm_eqn(text + at, 5, "unisa")) continue;
        at += 5; while (at < end && (text[at] == ' ' || text[at] == '\t')) at++;
        if (at + 3 > end || !cxm_eqn(text + at, 3, "use")) continue;
        at += 3; while (at < end && (text[at] == ' ' || text[at] == '\t')) at++;
        { int mb = at; while (at < end && (text[at] == '.' || cxm_idch(text[at] & 255))) at++;
          if (at == mb || la + at - mb + 4 > CXM_PATHW || lb + at - mb + 4 > CXM_PATHW) return 0;
          p = 0; q = 0; while (p < la) cand[q++] = da[p++];
          p = mb; while (p < at) { cand[q++] = text[p] == '.' ? '/' : text[p]; p++; }
          cand[q++] = '.'; cand[q++] = 'c'; cand[q++] = 'x'; cand[q] = 0;
          if (cxm_norm(cand, norm)) return 0;
          p = 0; q = 0; while (p < lb) cand[q++] = db[p++];
          p = mb; while (p < at) { cand[q++] = text[p] == '.' ? '/' : text[p]; p++; }
          cand[q++] = '.'; cand[q++] = 'c'; cand[q++] = 'x'; cand[q] = 0;
          if (!cxm_samefile(norm, cand)) return 0;
        }
    }
    return 1;
}
/* Package root (spec CX-U-7).  A use NAME with no file beside the using unit is looked up through the
   nearest ancestor directory of that unit holding cxroot.tsv: "CXROOT1\n", then rows
   R rows map relative to this table; P rows map relative to CX_PKGS
   (default $HOME/repos/cx-pkgs). Both use TYPE<TAB>PREFIX<TAB>DIR.
   DIR has no empty, "." or ".." segment. The longest PREFIX maps NAME to
   DIR/<the remaining segments, '.' as '/'>.cx.  The nearest cxroot.tsv decides alone: a NAME none of its
   rows covers is not looked up further up.  A malformed file, a malformed row and a PREFIX given twice
   are refused by name; rows are never skipped.
   cxm_rootrow and cxm_rootfind return 0 with out set, 1 when no root or no row covers NAME, and -1 after
   the refusal was reported. */
static int cxm_shadow_scan;
int cxm_rootbad(int u, int line, char *file, char *why) {
    if (cxm_shadow_scan) return -1;
    cxm_start(u, line); cxm_m(file); cxm_m(": "); cxm_m(why); cxm_fail(); return 0 - 1;
}
int cxm_rootbad_line(int u, int line, char *file, int fline, char *why) {
    if (cxm_shadow_scan) return -1;
    char lbuf[32]; int k = 0; int t = fline; char rev[32]; int r = 0;
    if (t <= 0) rev[r++] = '0';
    else { while (t > 0 && r < 30) { rev[r++] = '0' + (t % 10); t = t / 10; } }
    while (r > 0) lbuf[k++] = rev[--r];
    lbuf[k] = 0;
    cxm_start(u, line); cxm_m(file); cxm_m(":"); cxm_m(lbuf); cxm_m(": "); cxm_m(why); cxm_fail();
    return 0 - 1;
}
int cxm_is_std_prefix(char *p, int n) {
    return (n == 3 && p[0] == 's' && p[1] == 't' && p[2] == 'd') ||
           (n > 4 && p[0] == 's' && p[1] == 't' && p[2] == 'd' && p[3] == '.');
}
/* A module path of cx.lock, without its .cx: pkgs/ or std/, then names of letters, digits, '_', '-' and inner '.'.
   No name is empty, so the path is relative, is in its shortest form and stays below the package root. */
int cxm_lock_path_ok(const char *s, int n) {
    int i;
    if (!(n > 5 && cxm_eqn((char *)s, 5, "pkgs/")) && !(n > 4 && cxm_eqn((char *)s, 4, "std/"))) return 0;
    for (i = 0; i < n; i++) {
        char c = s[i];
        if (c == '/' || c == '.') {
            if (!i || i + 1 == n || s[i - 1] == '/' || s[i + 1] == '/') return 0;
        } else if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '-')) {
            return 0;
        }
    }
    return 1;
}
int cxm_valid_reldir(char *s, int b, int e) {
    int k; int p;
    if (b >= e || s[b] == '/' || s[e - 1] == '/') return 0;
    k = b;
    while (k < e) {
        p = k;
        while (p < e && s[p] != '/') {
            if (s[p] == '\t' || (s[p] & 255) < 32) return 0;
            p = p + 1;
        }
        if (p == k || (p - k == 1 && s[k] == '.') || (p - k == 2 && s[k] == '.' && s[k + 1] == '.')) return 0;
        k = p + 1;
    }
    return 1;
}
int cxm_is_symlink(char *path) {
    int link = cxm_link_probe(path);
    cxm_dep('L', path, 0, 0);
    return link;
}
int cxm_is_hex64(char *s, int n) {
    int i;
    if (n != 64) return 0;
    for (i = 0; i < 64; i++) {
        char c = s[i];
        if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F'))) return 0;
    }
    return 1;
}
int cxm_toml_root(int u, int line, char *w, int n, char *dir, int dl, int len, char *file, char *out, int locked) {
    char cand[CXM_PATHW]; char lockfile[CXM_PATHW]; char pkg[CXM_PATHW];
    char *s = cxm_cmp_dyn; int i = 0; int fline = 0; int sec = 0;
    int bl = 0 - 1; int bdb = 0; int bde = 0; int k; int p;
    char best_dir[CXM_PATHW]; best_dir[0] = 0;
    while (i < len) {
        int ls = i; int le; fline = fline + 1;
        while (i < len && s[i] != '\n') i = i + 1;
        le = i; if (i < len) i = i + 1;
        if (le > ls && s[le - 1] == '\r') le = le - 1;
        p = ls; while (p < le && (s[p] == ' ' || s[p] == '\t')) p = p + 1;
        if (p >= le || s[p] == '#') continue;
        if (s[p] == '[') {
            int sb = p + 1; int se = sb;
            while (se < le && s[se] != ']') se = se + 1;
            if (se >= le) return cxm_rootbad_line(u, line, file, fline, "unclosed section header");
            k = se + 1; while (k < le && (s[k] == ' ' || s[k] == '\t')) k = k + 1;
            if (k < le && s[k] != '#') return cxm_rootbad_line(u, line, file, fline, "trailing tokens after section header");
            if (se - sb == 7 && cxm_eqn(s + sb, 7, "package")) sec = 1;
            else if (se - sb == 8 && cxm_eqn(s + sb, 8, "registry")) sec = 2;
            else if (se - sb == 12 && cxm_eqn(s + sb, 12, "dependencies")) sec = 3;
            else if (se - sb == 5 && cxm_eqn(s + sb, 5, "paths")) sec = 4;
            else return cxm_rootbad_line(u, line, file, fline, "unknown section");
            continue;
        }
        if (sec == 0) return cxm_rootbad_line(u, line, file, fline, "key outside section");
        int kb; int ke;
        if (s[p] == '"') {
            kb = p + 1; ke = kb;
            while (ke < le && s[ke] != '"') ke = ke + 1;
            if (ke >= le) return cxm_rootbad_line(u, line, file, fline, "unclosed quoted key");
            p = ke + 1;
        } else {
            kb = p; ke = kb;
            while (ke < le && s[ke] != '=' && s[ke] != ' ' && s[ke] != '\t') ke = ke + 1;
            p = ke;
        }
        if (ke <= kb) return cxm_rootbad_line(u, line, file, fline, "empty key");
        while (p < le && (s[p] == ' ' || s[p] == '\t')) p = p + 1;
        if (p >= le || s[p] != '=') return cxm_rootbad_line(u, line, file, fline, "expected '='");
        p = p + 1; while (p < le && (s[p] == ' ' || s[p] == '\t')) p = p + 1;
        if (p >= le || s[p] != '"') return cxm_rootbad_line(u, line, file, fline, "expected quoted string value");
        int vb = p + 1; int ve = vb;
        while (ve < le && s[ve] != '"') ve = ve + 1;
        if (ve >= le) return cxm_rootbad_line(u, line, file, fline, "unclosed string value");
        k = ve + 1; while (k < le && (s[k] == ' ' || s[k] == '\t')) k = k + 1;
        if (k < le && s[k] != '#') return cxm_rootbad_line(u, line, file, fline, "trailing tokens after value");
        if (sec == 1) {
            if (!((ke - kb == 4 && cxm_eqn(s + kb, 4, "name")) ||
                  (ke - kb == 7 && cxm_eqn(s + kb, 7, "version")) ||
                  (ke - kb == 6 && cxm_eqn(s + kb, 6, "min_cx"))))
                return cxm_rootbad_line(u, line, file, fline, "unknown key in [package]");
        } else if (sec == 2) {
            if (!((ke - kb == 4 && cxm_eqn(s + kb, 4, "repo")) ||
                  (ke - kb == 6 && cxm_eqn(s + kb, 6, "commit"))))
                return cxm_rootbad_line(u, line, file, fline, "unknown key in [registry]");
        } else if (sec == 3) {
            if (!cxm_goodname(s + kb, ke - kb)) return cxm_rootbad_line(u, line, file, fline, "bad dependency module name");
            if (cxm_is_std_prefix(s + kb, ke - kb)) return cxm_rootbad_line(u, line, file, fline, "std.* cannot be shadowed in [dependencies]");
        } else if (sec == 4) {
            if (!cxm_goodname(s + kb, ke - kb)) return cxm_rootbad_line(u, line, file, fline, "bad [paths] prefix");
            if (cxm_is_std_prefix(s + kb, ke - kb)) return cxm_rootbad_line(u, line, file, fline, "std.* cannot be shadowed in [paths]");
            if (!cxm_valid_reldir(s, vb, ve)) return cxm_rootbad_line(u, line, file, fline, "bad [paths] directory");
            if (ke - kb == n || (ke - kb < n && w[ke - kb] == '.')) {
                k = 0; while (k < ke - kb && w[k] == s[kb + k]) k = k + 1;
                if (k == ke - kb) {
                    if (k == bl) return cxm_rootbad_line(u, line, file, fline, "duplicate [paths] prefix");
                    if (k > bl) {
                        bl = k; bdb = vb; bde = ve;
                        if (ve - vb < CXM_PATHW) {
                            int ci; for (ci = 0; ci < ve - vb; ci++) best_dir[ci] = s[vb + ci];
                            best_dir[ve - vb] = 0;
                        }
                    }
                }
            }
        }
    }
    /* Validate cx.lock if present in the same project root and allow module lookup from it. */
    int lock_matched = 0; int lock_fline = 0; char lock_path[CXM_PATHW]; char lock_sha[65];
    lock_path[0] = 0; lock_sha[0] = 0;
    if (dl + 8 < CXM_PATHW) {
        int lr;
        for (k = 0; k < dl; k++) lockfile[k] = dir[k];
        cxm_cpy(lockfile + dl, "cx.lock", CXM_PATHW - dl);
        lr = cxm_rd_cmp(lockfile);
        s = cxm_cmp_dyn; /* reading the lock can move the buffer that held cx.toml */
        if (lr == 0 - 2) return cxm_rootbad(u, line, lockfile, "too large");
        if (lr < 0 && lr != 0 - 1) return cxm_rootbad(u, line, lockfile, "read error");
        if (lr >= 0) {
            if (lr < 8 || !cxm_eqn(s, 8, "CXLOCK1\n")) return cxm_rootbad_line(u, line, lockfile, 1, "first line is not CXLOCK1");
            i = 8; fline = 1;
            while (i < lr) {
                int ls = i; int le; fline = fline + 1;
                while (i < lr && s[i] != '\n') i = i + 1;
                le = i; if (i < lr) i = i + 1; else return cxm_rootbad_line(u, line, lockfile, fline, "last row has no newline");
                if (le == ls || s[ls] == '#') continue;
                if (le - ls > 9 && cxm_eqn(s + ls, 9, "registry\t")) continue;
                if (le - ls > 7 && cxm_eqn(s + ls, 7, "module\t")) {
                    int mb = ls + 7; int me = mb;
                    while (me < le && s[me] != '\t') me = me + 1;
                    int pb = me + 1; int pe = pb;
                    while (pe < le && s[pe] != '\t') pe = pe + 1;
                    int sb = pe + 1; int se = le;
                    if (me >= le || pe >= le || pb >= pe || !cxm_goodname(s + mb, me - mb))
                        return cxm_rootbad_line(u, line, lockfile, fline, "malformed module row");
                    if (!cxm_lock_path_ok(s + pb, pe - pb))
                        return cxm_rootbad_line(u, line, lockfile, fline, "module path is not below pkgs/ or std/");
                    if (!cxm_is_hex64(s + sb, se - sb))
                        return cxm_rootbad_line(u, line, lockfile, fline, "bad sha256 in module row");
                    if (me - mb == n && pe - pb < CXM_PATHW) {
                        int ci = 0;
                        while (ci < n && s[mb + ci] == w[ci]) ci = ci + 1;
                        if (ci == n) {
                            for (ci = 0; ci < pe - pb; ci++) lock_path[ci] = s[pb + ci];
                            lock_path[pe - pb] = 0;
                            for (ci = 0; ci < 64; ci++) lock_sha[ci] = s[sb + ci];
                            lock_sha[64] = 0;
                            lock_fline = fline;
                            lock_matched = 1;
                        }
                    }
                    continue;
                }
                return cxm_rootbad_line(u, line, lockfile, fline, "unknown cx.lock row");
            }
        }
    }
    if (cxm_is_std_prefix(w, n)) {
        char *root = getenv("CX_PKGS");
        int default_path = !root || !*root;
        if (default_path) { root = getenv("HOME"); if (!root || !*root) root = getenv("USERPROFILE"); }
        if (!root || !*root) return cxm_rootbad(u, line, file, "set CX_PKGS or HOME");
        int rdl = cxm_len(root);
        if (rdl + 16 + n + 4 >= CXM_PATHW) return cxm_rootbad(u, line, file, "std path too long");
        for (k = 0; k < rdl; k++) pkg[k] = root[k] == '\\' ? '/' : root[k];
        if (pkg[rdl - 1] != '/') pkg[rdl++] = '/';
        if (default_path) { cxm_cpy(pkg + rdl, "repos/cx-pkgs/", CXM_PATHW - rdl); rdl += 14; }
        p = 0; for (k = 0; k < rdl; k++) cand[p++] = pkg[k];
        for (k = 0; k < n; k++) cand[p++] = w[k] == '.' ? '/' : w[k];
        cand[p++] = '.'; cand[p++] = 'c'; cand[p++] = 'x'; cand[p] = 0;
        if (cxm_norm(cand, out)) return cxm_rootbad(u, line, file, "module path too long");
        return 0;
    }
    if (!locked && bl >= 0) {
        int bdl = bde - bdb;
        if (dl + bdl + 1 + (n - bl) + 4 >= CXM_PATHW) return cxm_rootbad(u, line, file, "module path too long");
        p = 0; for (k = 0; k < dl; k++) cand[p++] = dir[k];
        for (k = 0; k < bdl; k++) cand[p++] = best_dir[k];
        cand[p] = 0;
        if (cxm_is_symlink(cand)) return cxm_rootbad(u, line, file, "symlinked [paths] directory refused");
        for (k = bl; k < n; k++) cand[p++] = w[k] == '.' ? '/' : w[k];
        cand[p++] = '.'; cand[p++] = 'c'; cand[p++] = 'x'; cand[p] = 0;
        if (cxm_is_symlink(cand)) return cxm_rootbad(u, line, file, "symlinked module file refused");
        if (cxm_norm(cand, out)) return cxm_rootbad(u, line, file, "module path too long");
        return 0;
    }
    if (locked && lock_matched) {
        char *root = getenv("CX_PKGS");
        int default_path = !root || !*root;
        if (default_path) { root = getenv("HOME"); if (!root || !*root) root = getenv("USERPROFILE"); }
        if (!root || !*root) return cxm_rootbad(u, line, lockfile, "set CX_PKGS or HOME");
        int rdl = cxm_len(root); int lpl = cxm_len(lock_path);
        if (rdl + 16 + lpl + 4 >= CXM_PATHW) return cxm_rootbad(u, line, lockfile, "module path too long");
        for (k = 0; k < rdl; k++) pkg[k] = root[k] == '\\' ? '/' : root[k];
        if (pkg[rdl - 1] != '/') pkg[rdl++] = '/';
        if (default_path) { cxm_cpy(pkg + rdl, "repos/cx-pkgs/", CXM_PATHW - rdl); rdl += 14; }
        p = 0; for (k = 0; k < rdl; k++) cand[p++] = pkg[k];
        for (k = 0; k < lpl; k++) cand[p++] = lock_path[k];
        cand[p++] = '.'; cand[p++] = 'c'; cand[p++] = 'x'; cand[p] = 0;
        if (cxm_norm(cand, out)) return cxm_rootbad(u, line, lockfile, "module path too long");
        if (cxm_is_symlink(out)) return cxm_rootbad_line(u, line, lockfile, lock_fline, "symlinked locked module refused");
        {
            int fr = cxm_rd_cmp(out);
            char got_sha[65];
            if (fr == 0 - 1) return cxm_rootbad_line(u, line, lockfile, lock_fline, "missing locked module in offline cache; run cx pkg fetch");
            if (fr < 0) return cxm_rootbad_line(u, line, lockfile, lock_fline, "cannot read locked module");
            cxm_sha256_hex(cxm_cmp_dyn, (size_t)fr, got_sha);
            if (!cxm_eqn(got_sha, 64, lock_sha))
                return cxm_rootbad_line(u, line, lockfile, lock_fline, "sha256 mismatch for locked module");
        }
        return 0;
    }
    return 1;
}
int cxm_rootrow(int u, int line, char *w, int n, char *dir, int dl, int len, char *file, char *out) {
    char cand[CXM_PATHW]; char *s; int i; int ls; int le; int pb; int pe; int db; int k; int p;
    char pkg[CXM_PATHW]; int bl; int bdb; int bde; int external;
    s = cxm_cmp_dyn; bl = 0 - 1; bdb = 0; bde = 0; external = 0;
    if (len < 8 || !cxm_eqn(s, 8, "CXROOT1\n")) return cxm_rootbad(u, line, file, "first line is not CXROOT1");
    i = 8;
    while (i < len) {
        ls = i; while (i < len && s[i] != '\n') i = i + 1;
        le = i; if (i < len) i = i + 1; else return cxm_rootbad(u, line, file, "last row has no newline");
        if (le == ls || s[ls] == '#') continue;
        if (le - ls < 5 || (s[ls] != 'R' && s[ls] != 'P') || s[ls + 1] != '\t') return cxm_rootbad(u, line, file, "row is not R/P<TAB>PREFIX<TAB>DIR");
        pb = ls + 2; pe = pb; while (pe < le && s[pe] != '\t') pe = pe + 1;
        if (pe >= le) return cxm_rootbad(u, line, file, "row is not R/P<TAB>PREFIX<TAB>DIR");
        if (!cxm_goodname(s + pb, pe - pb)) return cxm_rootbad(u, line, file, "bad PREFIX");
        db = pe + 1;
        if (db >= le || s[db] == '/' || s[le - 1] == '/') return cxm_rootbad(u, line, file, "bad DIR");
        k = db;
        while (k < le) {                                   /* every DIR segment: not empty, not "." or "..", no tab */
            p = k; while (p < le && s[p] != '/') { if (s[p] == '\t' || (s[p] & 255) < 32) return cxm_rootbad(u, line, file, "bad DIR"); p = p + 1; }
            if (p == k || (p - k == 1 && s[k] == '.') || (p - k == 2 && s[k] == '.' && s[k + 1] == '.')) return cxm_rootbad(u, line, file, "bad DIR");
            k = p + 1;
        }
        if (pe - pb == n || (pe - pb < n && w[pe - pb] == '.')) {
            k = 0; while (k < pe - pb && w[k] == s[pb + k]) k = k + 1;
            if (k == pe - pb) {
                if (k == bl) return cxm_rootbad(u, line, file, "PREFIX given twice");
                if (k > bl) { bl = k; bdb = db; bde = le; external = s[ls] == 'P'; }
            }
        }
    }
    if (bl < 0) return 1;
    if (external) {
        char *root = getenv("CX_PKGS");
        int default_path = !root || !*root;
        if (default_path) {
            root = getenv("HOME");
            if (!root || !*root) root = getenv("USERPROFILE");
        }
        if (!root || !*root) return cxm_rootbad(u, line, file, "set CX_PKGS or HOME");
        dl = cxm_len(root);
        if (dl + 16 >= CXM_PATHW) return cxm_rootbad(u, line, file, "CX_PKGS path too long");
        for (k = 0; k < dl; k++) pkg[k] = root[k] == '\\' ? '/' : root[k];
        if (pkg[dl - 1] != '/') pkg[dl++] = '/';
        if (default_path) {
            cxm_cpy(pkg + dl, "repos/cx-pkgs/", CXM_PATHW - dl);
            dl += 14;
        }
        pkg[dl] = 0;
        dir = pkg;
    }
    if (dl + (bde - bdb) + 1 + (n - bl) + 4 >= CXM_PATHW) return cxm_rootbad(u, line, file, "module path too long");
    p = 0; k = 0; while (k < dl) { cand[p] = dir[k]; p = p + 1; k = k + 1; }
    k = bdb; while (k < bde) { cand[p] = s[k]; p = p + 1; k = k + 1; }
    k = bl; while (k < n) { cand[p] = w[k] == '.' ? '/' : w[k]; p = p + 1; k = k + 1; }
    cand[p] = '.'; cand[p + 1] = 'c'; cand[p + 2] = 'x'; cand[p + 3] = 0;
    if (cxm_norm(cand, out)) return cxm_rootbad(u, line, file, "module path too long");
    return 0;
}
static int cxm_rootfind(int u, int line, char *w, int n, char *out, int tier) {
    char dir[CXM_PATHW]; char file[CXM_PATHW]; int dl; int k; int r; int depth;
    dl = cxm_len(cxm_path[u]);
    while (dl > 0 && cxm_path[u][dl - 1] != '/') dl = dl - 1;
    k = 0; while (k < dl) { dir[k] = cxm_path[u][k]; k = k + 1; }
    dir[dl] = 0; depth = 0;
    while (depth < 64) {                                   /* a relative unit path walks up with "../" */
        if (dl + 11 >= CXM_PATHW) return 1;
        k = 0; while (k < dl) { file[k] = dir[k]; k = k + 1; }
        cxm_cpy(file + dl, tier == 2 ? "cxroot.tsv" : "cx.toml", CXM_PATHW - dl);
        r = cxm_rd_cmp(file);
        if (r >= 0) {
            if (tier == 2) return cxm_rootrow(u, line, w, n, dir, dl, r, file, out);
            return cxm_toml_root(u, line, w, n, dir, dl, r, file, out, tier == 1);
        }
        if (r == 0 - 2) return cxm_rootbad(u, line, file, "too large");
        if (r != 0 - 1 || errno != ENOENT) return cxm_rootbad(u, line, file, "read error");
        if (dl == 1 && dir[0] == '/') return 1;            /* "/" searched */
        if (dir[0] != '/' && (dl == 0 || (dl >= 3 && dir[dl - 3] == '.' && dir[dl - 2] == '.' && (dl == 3 || dir[dl - 4] == '/')))) {
            dir[dl] = '.'; dir[dl + 1] = '.'; dir[dl + 2] = '/'; dl = dl + 3;
        } else {
            dl = dl - 1; while (dl > 0 && dir[dl - 1] != '/') dl = dl - 1;
        }
        dir[dl] = 0; depth = depth + 1;
    }
    return 1;
}
/* The entries of a directory, read once for a plan: every use looks for its module there, so a directory of N modules would
   otherwise be read N times.  The names are chained by a hash in which '-' and '_' are one character. */
static struct cxm_dl { char *dir; char **nm; int *len, *next, *head; int n, nh; struct cxm_dl *up; } *cxm_dls;
static unsigned cxm_dlhash(const char *s, int n) {
    unsigned h = 2166136261u;
    for (int i = 0; i < n; i++) h = (h ^ (unsigned char)(s[i] == '-' ? '_' : s[i])) * 16777619u;
    return h;
}
static void cxm_dl_free(struct cxm_dl *d) {
    for (int i = 0; i < d->n; i++) free(d->nm[i]);
    free(d->nm); free(d->len); free(d->next); free(d->head); free(d->dir); free(d);
}
/* the directories are read again by the next plan */
static void cxm_dl_forget(void) { while (cxm_dls) { struct cxm_dl *d = cxm_dls; cxm_dls = d->up; cxm_dl_free(d); } }
/* the entries of DIR, or 0 with *ERR the errno (ENOMEM when out of memory) */
static struct cxm_dl *cxm_dl_read(const char *dir, int *err) {
    struct cxm_dl *d;
    for (d = cxm_dls; d; d = d->up) if (cxm_eq(d->dir, (char *)dir)) return d;
    DIR *dp = opendir(dir);
    if (!dp) { *err = errno; return 0; }
    int cap = 0, bad = 0;
    d = (struct cxm_dl *)calloc(1, sizeof *d);
    if (!d || !(d->dir = strdup(dir))) bad = ENOMEM;
    struct dirent *de;
    while (!bad && (errno = 0, de = readdir(dp))) {
        if (d->n == cap) {
            cap = cap ? cap * 2 : 64;
            char **nm = (char **)realloc(d->nm, sizeof *nm * (size_t)cap); if (nm) d->nm = nm;
            int *len = (int *)realloc(d->len, sizeof *len * (size_t)cap); if (len) d->len = len;
            if (!nm || !len) { bad = ENOMEM; break; }
        }
        if (!(d->nm[d->n] = strdup(de->d_name))) { bad = ENOMEM; break; }
        d->len[d->n] = cxm_len(d->nm[d->n]);
        d->n = d->n + 1;
    }
    if (!bad && errno) bad = errno;
    closedir(dp);
    if (!bad) {
        d->nh = 16; while (d->nh < 2 * d->n) d->nh = d->nh * 2;
        d->head = (int *)calloc((size_t)d->nh, sizeof(int)); d->next = (int *)calloc((size_t)d->n + 1, sizeof(int));
        if (!d->head || !d->next) bad = ENOMEM;
    }
    if (bad) { if (d) cxm_dl_free(d); *err = bad; return 0; }
    for (int i = d->n - 1; i >= 0; i--) { /* each chain in the order of the directory */
        unsigned h = cxm_dlhash(d->nm[i], d->len[i]) & (unsigned)(d->nh - 1);
        d->next[i] = d->head[h]; d->head[h] = i + 1;
    }
    d->up = cxm_dls; cxm_dls = d;
    return d;
}
/* The next entry of DIR after the one at *AT (0: the first) whose name has N bytes and is NAME with '-' and '_' alike,
   or 0 at the end; when DIR cannot be read, 0 with *ERR its errno (else *ERR is 0). */
const char *cxm_dir_match(const char *dir, const char *name, int n, int *at, int *err) {
    struct cxm_dl *d = cxm_dl_read(dir, err);
    if (!d) return 0;
    *err = 0;
    int i = *at ? d->next[*at - 1] : d->head[cxm_dlhash(name, n) & (unsigned)(d->nh - 1)];
    for (; i; i = d->next[i - 1]) {
        const char *a = d->nm[i - 1];
        int k = 0;
        if (d->len[i - 1] != n) continue;
        while (k < n && (a[k] == name[k] || ((a[k] == '-' || a[k] == '_') && (name[k] == '-' || name[k] == '_')))) k++;
        if (k == n) { *at = i; return a; }
    }
    *at = 0;
    return 0;
}
/* Files at one level that PATH (NAME.cx) may mean: NAME.cx and the C module NAME.c, with '-' and '_' alike. */
static char cxm_unmarked[CXM_PATHW]; /* a NAME.c without the module line, for the message */
static int cxm_candidates(int u, int line, char *w, int n, char *path, char *pick, int hint, int found) {
    int len = cxm_len(path), slash = len;
    while (slash && path[slash - 1] != '/') slash--;
    char dir[CXM_PATHW];
    if (slash) cxm_cpyn(dir, path, slash, CXM_PATHW);
    else cxm_cpy(dir, ".", CXM_PATHW);
    cxm_dep('C', dir, path + slash, len - slash);
    cxm_dep('C', dir, path + slash, len - slash - 1);
    char full[CXM_PATHW];
    cxm_cpyn(full, path, slash, CXM_PATHW);
    int at = 0, err = 0, l = len - slash; /* NAME.cx, then NAME.c */
    for (;;) {
        const char *name = cxm_dir_match(dir, path + slash, l, &at, &err);
        if (err) {
            if (hint || err == ENOENT) return found;
            return cxm_rootbad(u, line, dir, err == ENOMEM ? "out of memory reading module candidate directory" : "cannot read module candidate directory");
        }
        if (!name) { if (l == len - slash) { l = l - 1; continue; } break; }
        cxm_cpy(full + slash, (char *)name, CXM_PATHW - slash);
        struct stat st;
        if (stat(full, &st) != 0) {
            if (hint || cxm_stat_errno() == ENOENT) continue;
            return cxm_rootbad(u, line, full, "cannot stat module candidate");
        }
        if (l != len - slash && !cxu_marked(full)) {
            if (!cxm_unmarked[0]) cxm_cpy(cxm_unmarked, full, CXM_PATHW);
            continue;
        }
        if (hint || found) {
            /* Candidate aliases can have unrelated basenames (e.g. cx.lock). */
            if (cxm_eq(pick, full) || cxm_sameid(pick, full)) continue;
        }
        if (!hint && !found) cxm_cpy(pick, full, CXM_PATHW);
        else {
            if (found == (hint ? 0 : 1)) {
                cxm_start(u, line); cxm_m("module "); cxm_mn(w, n);
                cxm_m(hint ? " selected " : cxu_iscpath(pick) != cxu_iscpath(full) ?
                      " is ambiguous (a .cx file beside a C module): " : " is ambiguous (hyphen/underscore collision): ");
                cxm_m(pick);
                cxm_m(hint ? "; shadows: " : ", ");
                cxm_say(2, cxm_msg, cxm_nmsg);
            } else cxm_say(2, ", ", 2);
            cxm_say(2, full, cxm_len(full));
        }
        found++;
    }
    return found;
}

/* `#pragma unisa use NAME` in unit u at line: resolve beside the using file and add the module */
/* `#pragma unisa use NAME` (optionally `NAME::sym as alias`) in unit u at line */
int cxm_adduse(int u, char *w, int n, int line, char *sym, int sn, char *alias, int an) {
    char cand[CXM_PATHW]; char norm[CXM_PATHW]; int dl; int k; int v; int p;
    int rr = -1;
    if (!cxm_goodname(w, n)) { cxm_start(u, line); cxm_m("bad module name \""); cxm_mn(w, n); cxm_m("\""); return cxm_fail(); }
    if (cxm_eqn(w, n, "std") || cxm_eqn(w, n, "std.cx")) return 0;        /* the prelude: always there */
    if (n > 4 && w[0] == 's' && w[1] == 't' && w[2] == 'd' && w[3] == '.') {
        cxm_start(u, line); cxm_m("unknown std module "); cxm_mn(w, n); return cxm_fail();
    }
    v = 0; while (v < cxm_n && !(cxm_name[v][0] && cxm_eqn(w, n, cxm_name[v]))) v = v + 1; /* cxm_name[v][0] */
    if (v == cxm_n) { /* cxm_name[v][0] */
    dl = cxm_len(cxm_path[u]);
    while (dl > 0 && cxm_path[u][dl - 1] != '/') dl = dl - 1;
    if (dl + n + 4 >= CXM_PATHW) { cxm_start(u, line); cxm_m("module path too long [CXM_PATHW=512]"); return cxm_fail(); }
    p = 0; k = 0;
    while (k < dl) { cand[p] = cxm_path[u][k]; p = p + 1; k = k + 1; }
    k = 0; while (k < n) { cand[p] = w[k] == '.' ? '/' : w[k]; p = p + 1; k = k + 1; }
    cand[p] = '.'; cand[p + 1] = 'c'; cand[p + 2] = 'x'; cand[p + 3] = 0;
    if (cxm_norm(cand, norm)) { cxm_start(u, line); cxm_m("module path too long [CXM_PATHW=512]"); return cxm_fail(); }
    {
        int chosen = 0, shadows = 0, package = 0;
        int hint = u < cxm_rootn && getenv("CX_LINT_LOOKUP") != 0;
        char path[CXM_PATHW], pick[CXM_PATHW];
        cxm_cpy(path, norm, CXM_PATHW);
        cxm_unmarked[0] = 0;
        for (int t = -1; t < 3; t++) {
            if (chosen && !hint) break;
            if (t >= 0) {
                cxm_shadow_scan = chosen != 0;
                rr = cxm_rootfind(u, line, w, n, path, t);
                cxm_shadow_scan = 0;
                if (rr < 0 && !chosen) return 1;
                if (rr != 0) continue;
            }
            int count = cxm_candidates(u, line, w, n, path, chosen ? norm : pick, chosen,
                                       chosen ? shadows : t == 2 ? package : 0);
            if (count < 0) return 1;
            if (chosen) { shadows = count; continue; }
            if (t == 1) { package = count; continue; } /* lock and cxroot share a tier */
            if (t == 2) package = 0;
            if (count > 1) { cxm_say(2, "\n", 1); return 1; }
            if (count == 1) {
                cxm_cpy(norm, pick, CXM_PATHW);
                chosen = 1;
            }
        }
        if (package > 1) { cxm_say(2, "\n", 1); return 1; }
        if (package == 1) cxm_cpy(norm, pick, CXM_PATHW);
        if (shadows) cxm_say(2, "\n", 1);
        v = 0; while (v < cxm_n && !cxm_samefile(cxm_path[v], norm)) v = v + 1;
    }
    if (v < cxm_n && !cxm_eq(cxm_path[v], norm) && !cxm_deps_same(cxm_path[v], norm)) {
        cxm_start(u, line); cxm_m("module "); cxm_mn(w, n); cxm_m(" has two lexical entries: ");
        cxm_m(cxm_path[v]); cxm_m(" and "); cxm_m(norm); cxm_m(" with use dependencies"); return cxm_fail();
    }
    if (v == cxm_n) {
        if (cxm_rd(norm, cand, 1) == 0 - 1) {
            cxm_start(u, line); cxm_m("module "); cxm_mn(w, n); cxm_m(": no file "); cxm_m(norm);
            cxm_m("; searched "); cxm_m(norm);
            if (cxm_unmarked[0]) {
                cxm_m("; "); cxm_m(cxm_unmarked);
                cxm_m(" is not a C module: only comments and empty lines may stand before its line "
                      "\"#pragma cx module NAME\"");
            }
            if (rr != 0) cxm_m("; no cxroot.tsv in any ancestor directory resolving this module");
            k = 0; while (k < n && w[k] != '.') k = k + 1;
            if (k == n) cxm_m("; the package table matches leading segments only: for a single-segment name add a whole-name row R<TAB>NAME<TAB>FILE_WITHOUT_SUFFIX to cxroot.tsv (path to the file without .cx/.c, not a directory) or use a two-segment prefix");
            return cxm_fail();
        }
        if (cxm_room(v)) return 1; /* a new unit: the tables may move, and no caller holds a place in them */
        cxm_cpy(cxm_path[v], norm, CXM_PATHW); cxm_arg[v] = cxm_keep(norm);
        if (cxm_arg[v] == 0) { cxm_start(u, line); cxm_m("out of memory keeping the path of a module"); return cxm_fail(); }
        cxm_cpyn(cxm_name[v], w, n, CXM_NAMEW); cxm_stemof(norm, cxm_stem[v]);
        cxm_iscx[v] = 1; cxm_lib[v] = 0; cxm_nuse[v] = 0; cxm_cmod[v] = 0; cxm_seen[v] = 0;
        cxm_n = cxm_n + 1;
    }
    if (cxu_iscpath(cxm_path[v]) && !cxm_cmod[v]) {  /* also a .c file of the command line that is used here */
        cxm_iscx[v] = cxm_cmod[v] = 1; cxm_seen[v] = 0;
        cxm_stem[v][cxm_len(cxm_stem[v]) - 2] = 0;
    }
    } /* cxm_name[v][0] reuse */
    if (!cxm_lib[v]) cxm_cpyn(cxm_name[v], w, n, CXM_NAMEW);   /* a command-line unit used by name takes that name */
    cxm_lib[v] = 1;
    k = 0;
    while (k < cxm_nuse[u]) {
        if (cxm_use[u][k] == v && cxm_eqsn(cxm_usym[u][k], sym, sn) &&
            cxm_eqsn(cxm_ualias[u][k], alias, an)) return 0;
        k = k + 1;
    }
    if (cxm_useroom(u)) return 1;
    cxm_use[u][cxm_nuse[u]] = v;
    cxm_uline[u][cxm_nuse[u]] = line;
    cxm_usym[u][cxm_nuse[u]] = cxm_keepn(sym, sn);
    cxm_ualias[u][cxm_nuse[u]] = cxm_keepn(alias, an);
    if (!cxm_usym[u][cxm_nuse[u]] || !cxm_ualias[u][cxm_nuse[u]]) { cxm_start(u, line); cxm_m("out of memory keeping a used name"); return cxm_fail(); }
    cxm_nuse[u] = cxm_nuse[u] + 1;
    if (sn > 0 || an > 0) cxm_named = 1;
    return 0;
}
/* a word on a directive line: the next run of non-blank bytes */
int cxm_word(char *s, int i, int e, int *wb) {
    while (i < e && (s[i] & 255) <= 32) i = i + 1;
    *wb = i;
    while (i < e && (s[i] & 255) > 32) i = i + 1;
    return i;
}
int cxm_id(char *s, int i, int e, int *wb) {
    while (i < e && (s[i] & 255) <= 32) i = i + 1;
    *wb = i;
    while (i < e && cxm_idch(s[i] & 255)) i = i + 1;
    return i;
}
/* the operand of `#pragma unisa export` at s[i..e): NAME[,NAME...], identifiers only, into cxm_exp.  In a C module
   NAME may be `struct TAG`, `union TAG` or `enum TAG`, which is kept with one blank. */
int cxm_exportline(int u, int line, int i, int e) {
    char *s; int b; int k; int q; char tagw[8]; char *name;
    s = cxm_src;
    while (i < e && (s[i] & 255) <= 32) i = i + 1;
    if (i >= e) { cxm_start(u, line); cxm_m("unisa export takes a name"); return cxm_fail(); }
    if (!cxm_modseen) { cxm_start(u, line); cxm_m("export outside module"); return cxm_fail(); }
    while (1) {
        while (i < e && (s[i] & 255) <= 32) i = i + 1;
        b = i; while (i < e && cxm_idch(s[i] & 255)) i = i + 1;
        q = i; while (q < e && (s[q] & 255) <= 32) q = q + 1;
        int tag = 0;
        if (cxm_cmod[u] && q < e && (cxm_eqn(s + b, i - b, "struct") || cxm_eqn(s + b, i - b, "union") || cxm_eqn(s + b, i - b, "enum"))) {
            tag = cxm_cpyn(tagw, s + b, i - b, 7); tagw[tag++] = ' ';
            b = i = q; while (i < e && cxm_idch(s[i] & 255)) i = i + 1;
            q = i; while (q < e && (s[q] & 255) <= 32) q = q + 1;
        }
        if (i == b || (q < e && s[q] != ',')) {
            if (i > b) b = q;    /* a good name followed by something else: name that */
            q = b; while (q < e && (s[q] & 255) > 32) q = q + 1;
            cxm_start(u, line); cxm_m("bad export name \""); cxm_mn(s + b, q - b); cxm_m("\""); return cxm_fail();
        }
        name = cxm_keep2(tagw, tag, s + b, i - b);
        if (!name) { cxm_start(u, line); cxm_m("out of memory keeping an export name"); return cxm_fail(); }
        k = 0;
        while (k < cxm_nexp) {
            if (cxm_eq(name, cxm_exp[k])) {
                cxm_start(u, line); cxm_m("module "); cxm_m(cxm_stem[u]); cxm_m(" exports "); cxm_mn(s + b, i - b); cxm_m(" twice"); return cxm_fail();
            }
            k = k + 1;
        }
        if (cxm_nexp >= cxm_expcap && cxm_grow_exp(u, line)) return 1;
        cxm_exp[cxm_nexp] = name; cxm_expl[cxm_nexp] = line; cxm_nexp = cxm_nexp + 1;
        if (q >= e) return 0;
        i = q + 1;
    }
}
int cxm_exported(char *nm, int nl) { int k; k = 0; while (k < cxm_nexp) { if (cxm_eqn(nm, nl, cxm_exp[k])) return 1; k = k + 1; } return 0; }
/* ---- `#pragma unisa safe` (plans/v0.0.77.md 2.3, P5): use after free (E2) and double free (E2b) by a structured,
   intraprocedural walk of each function body of a safe unit.  The rules are those of tools/own-flow.cx (the oracle,
   tests/cases/own-flow/expected.tsv): subjects are local names (parameters included) handed alone to free, mm_free
   or a one-line releaser macro; a name is freed after its release until it is assigned as a whole, declared again or
   its address is taken; any later occurrence is E2, a second release E2b; branches, case groups, loop exits and goto
   labels join their predecessors (freed on any is freed); a loop body is read twice when the back edge adds a
   release; return, break, continue, goto and no-return calls end a path.  `#pragma unisa unsafe NAME` exempts a
   function.  Limits (silent misses): aliases, a macro that gives more than a name or a call of one, fields, globals, function pointers, cross-function transfer; the
   `own-flow: releases` comment of the prototype has no product form (comments are blanked before the scan).
   Only a unit that declares safe reaches cxf_unit.
   Capacity (plans/v0.0.78.md items 1-3): a limit is never a silent pass, each one refuses the unit by name.
     4096 nested brackets, unbalanced brackets (also across #if branches, whose directive lines
       are blank): "unisa safe: brackets unbalanced or nested deeper than 4096 for the flow check in unit"
     the released names of a function have no fixed number: the tables of names grow with them (cxf_widen)
     32 goto labels per function (CXF_L): "more than 32 goto labels for the flow check in FUNC"
     64 nested loops and switches (CXF_D): "loops or switches nested deeper than 64 for the flow check in FUNC"
     goto: the body is walked again until the label states are stable, at most 64 walks (CXF_GP):
       "goto labels not stable after 64 walks for the flow check in FUNC"
     the live shadowing declarations have no fixed number: their stack grows with them (cxf_shadow)
     512 flow states (CXF_S): "FUNC is too deep for the flow check"
   A declaration in an inner block gives the name its own slot: the outer state is saved and comes back when the
   block ends.  The operand of sizeof (with or without parentheses) is not a use.
   A name freed on some of the paths to a join keeps what a local was equal to there (`free(p); r = -3;`): on the arm of a
   later `if (r < 0)` that this value does not take, the name is not freed.
   A .cx unit without safe is looked at in `cx check` alone (cxm_packaged) and refused nothing.  It gets a warning where the release is proved: every path has
   it, or one with no other choice than the statement of the release (another test, a loop that may be over and a call that
   may not return end that proof).  The other findings are counted for `cx check`.  A function with an #if in it, or
   beyond a capacity, is left out. ---- */
#define CXF_D 64
#define CXF_L 32
#define CXF_S 512
#define CXF_NR 256
#define CXF_GP 64
static int *cxf_k; static int *cxf_o; static int *cxf_n; static int *cxf_ln; static int *cxf_mt; static int cxf_cap;
static int cxf_nt; static int cxf_stk[4096];
static int cxf_nro[CXF_NR]; static int cxf_nrn[CXF_NR]; static int cxf_nnr;
static int *cxf_vo; static int *cxf_vl; static int *cxf_vd; static int cxf_nv;
/* flow states: slot 0 is the current state, 1..CXF_L the goto labels, the rest a stack for joins */
static int *cxf_st; static int *cxf_fl; static int cxf_dd[CXF_S]; static int cxf_ns; static int cxf_over;
/* the copy of a name that it shares its block with, per state (-1: none); two paths that meet keep only a copy both have */
static int *cxf_al;
static int cxf_frk[CXF_D]; static int cxf_frdef[CXF_D]; static int cxf_frb[CXF_D]; static int cxf_frc[CXF_D]; static int cxf_fre[CXF_D]; static int cxf_nfr;
static int cxf_lbo[CXF_L]; static int cxf_lbn[CXF_L]; static int cxf_nlb;
static int cxf_depth; static int cxf_hit; static int cxf_hv; static int cxf_hl; static int cxf_fo; static int cxf_fn;
/* shadowing: the outer state of a name declared again in a deeper block, restored when that block ends */
static int *cxf_shv; static int *cxf_shs; static int *cxf_shf; static int *cxf_shd; static int cxf_nsh, cxf_shcap;
/* the names of the function by their text: bucket heads (name + 1) and the chain of each name (cxf_var) */
static int cxf_vhead[4096]; static int *cxf_vnext; static int *cxf_vhash;
/* label states before a goto walk, to see whether another walk can change them */
/* cxf_pf: 1 freed on every path, 2 on a proved one.  cxf_et, cxf_ev: a local and the token of the constant it is equal to;
   cxf_gt, cxf_gv: the same, but only on the paths that freed the name */
static int *cxf_pf; static int cxf_et[CXF_S][2]; static int cxf_ev[CXF_S][2]; static int *cxf_gt; static int *cxf_gv;
static int *cxf_ownr; static int cxf_owncap; /* the answer of cxf_own for each entry of cxf_owns */
static int cxf_quiet; static int *cxf_doubt; static int cxf_lb; static int cxf_rb; static int cxf_u;
static int *cxf_gs; static int cxf_gd[CXF_L + 1];
/* the first capacity limit met (1 states, 2 names, 3 labels, 4 nesting, 5 goto walks, 6 shadowing) */
static int cxf_ov(int r) { if (!cxf_over) cxf_over = r; return 0; }
/* The tables of names of the flow check: for each of CXF_S states (CXF_L + 1 label states for cxf_gs) one row of cxf_w
   names, so that a walk over the names of a state reads one row.  More names widen every row; a new name has the state of
   a name that nothing has touched: not freed, no copy (-1). */
#define CXF_AT(t, a, v) (t)[(size_t)(a) * (size_t)cxf_w + (size_t)(v)]
#define CXF_GAT(t, l, v) (t)[(size_t)(l) * (size_t)cxf_w + (size_t)(v)]
static int *cxf_rl; static int cxf_w;
static int cxf_grown(int **t, size_t per, int w, int fill) {
    int *p = (int *)malloc(per * (size_t)w * sizeof(int));
    if (!p) return 1;
    for (size_t r = 0; r < per; r++) {
        size_t i = 0;
        for (; i < (size_t)cxf_w; i++) p[r * (size_t)w + i] = (*t)[r * (size_t)cxf_w + i];
        for (; i < (size_t)w; i++) p[r * (size_t)w + i] = fill;
    }
    free(*t); *t = p; return 0;
}
/* room for one more name; 1 when out of memory, which the unit is refused for */
static int cxf_widen(void) {
    int w = cxf_w ? cxf_w * 2 : 16;
    if (cxf_nv < cxf_w) return 0;
    if (cxf_grown(&cxf_st, CXF_S, w, 0) || cxf_grown(&cxf_fl, CXF_S, w, 0) || cxf_grown(&cxf_al, CXF_S, w, 0 - 1) ||
        cxf_grown(&cxf_pf, CXF_S, w, 0) || cxf_grown(&cxf_gt, CXF_S, w, 0) || cxf_grown(&cxf_gv, CXF_S, w, 0) ||
        cxf_grown(&cxf_gs, CXF_L + 1, w, 0) || cxf_grown(&cxf_vo, 1, w, 0) || cxf_grown(&cxf_vl, 1, w, 0) ||
        cxf_grown(&cxf_vd, 1, w, 0) || cxf_grown(&cxf_doubt, 1, w, 0) || cxf_grown(&cxf_rl, 1, w, 0) ||
        cxf_grown(&cxf_vnext, 1, w, 0) || cxf_grown(&cxf_vhash, 1, w, 0)) return 1;
    cxf_w = w;
    return 0;
}
static int cxf_sk(char *s, int j, int e) { while (j < e && (s[j] == ' ' || s[j] == '\t')) j = j + 1; return j; }
static int cxf_wd(char *s, int j, int e) { while (j < e && cxm_idch(s[j] & 255)) j = j + 1; return j; }
static int cxf_isrel(char *p, int n) {
    int r;
    if (cxm_eqn(p, n, "free") || cxm_eqn(p, n, "mm_free")) return 1;
    r = 0; while (r < cxf_nrel) { if (cxm_eqn(p, n, cxf_rel[r])) return 1; r = r + 1; }
    return 0;
}
/* `#define NAME(x) R(x)` with R a releaser, an optional `;`; s[b..e) follows the word define */
static int cxf_define(int u, int line, char *s, int b, int e) {
    int j; int a; int nb; int pa; int pb; int ra; int rb; int k;
    j = cxf_sk(s, b, e); a = j; j = cxf_wd(s, j, e); nb = j;
    if (nb == a || j >= e || s[j] != '(') return 0;
    j = cxf_sk(s, j + 1, e); pa = j; j = cxf_wd(s, j, e); pb = j; j = cxf_sk(s, j, e);
    if (pb == pa || j >= e || s[j] != ')') return 0;
    j = cxf_sk(s, j + 1, e); ra = j; j = cxf_wd(s, j, e); rb = j;
    if (!cxf_isrel(s + ra, rb - ra)) return 0;
    j = cxf_sk(s, j, e);
    if (j >= e || s[j] != '(') return 0;
    j = cxf_sk(s, j + 1, e);
    if (j + (pb - pa) > e) return 0;
    k = 0; while (k < pb - pa) { if (s[j + k] != s[pa + k]) return 0; k = k + 1; }
    j = cxf_sk(s, j + (pb - pa), e);
    if (j >= e || s[j] != ')') return 0;
    j = cxf_sk(s, j + 1, e);
    if (j < e && s[j] == ';') j = cxf_sk(s, j + 1, e);
    if (j < e && s[j] != '\n' && s[j] != '\r') return 0;
    if (cxf_nrel >= CXF_R) { cxm_start(u, line); cxm_m("CXF_R=32 releaser macro limit exceeded"); return cxm_fail(); }
    if (!(cxf_rel[cxf_nrel] = cxm_keepn(s + a, nb - a))) { cxm_start(u, line); cxm_m("out of memory keeping a releaser macro"); return cxm_fail(); }
    cxf_nrel = cxf_nrel + 1;
    return 0;
}
/* Macros that stand for a name, such as `#define F free`, or make one with ##, so that the walk follows what they give.  Kept
   are the ones whose text is only names, ##, parentheses and commas, in the order of the file; any other text and an #undef
   are kept as CXF_NOT.  In use after the line of the directive.  The preprocessor of a build is not at hand here: a macro
   of another unit or of the command line is not seen. */
enum { CXF_OBJECT = -1, CXF_NOT = -2, CXF_MT = 512 };
struct cxf_mac { char *name; int np, line, cond, text, next, call; }; /* np: parameters, whose names and a ')' precede the text; call: it takes arguments */
static struct cxf_mac *cxf_ma; static int cxf_nma, cxf_macap, cxf_mh[256]; /* hash chains, the last first: index + 1 */
static char *cxf_mx; static int cxf_nmx, cxf_mxcap;
static int cxf_steps;
static int cxf_mhash(const char *p, int n) { unsigned h = 0; for (int i = 0; i < n; i++) h = h * 31 + (p[i] & 255); return (int)(h & 255); }
static void cxf_nomacros(void) { if (cxf_nma) memset(cxf_mh, 0, sizeof cxf_mh); cxf_nma = cxf_nmx = 0; }
/* the directive at LINE, `define` or, with UNDEF, `undef`; s[b..e) follows the word */
static int cxf_macro(int u, int line, const char *s, int b, int e, int cond, int undef) {
    char t[CXF_MT];
    int n = 0, np = undef ? CXF_NOT : CXF_OBJECT;
    for (; b < e && n < CXF_MT - 1; b++) if (s[b] != 1 && s[b] != '\n') t[n++] = (s[b] & 255) <= 32 ? ' ' : s[b];
    if (b < e) np = CXF_NOT; /* too long to be a name */
    while (n && t[n - 1] == ' ') n--;
    t[n] = 0;
    int a = cxf_sk(t, 0, n), z = cxf_wd(t, a, n), from = z, body = z;
    if (z == a) return 0;
    int call = np == CXF_OBJECT && t[z] == '(';
    if (call) {
        from = z + 1; np = 0; body = cxf_sk(t, from, n);
        while (np >= 0 && t[body] != ')') {
            int w = cxf_wd(t, body, n), c = cxf_sk(t, w, n);
            np = w == body || (t[c] != ',' && t[c] != ')') ? CXF_NOT : np + 1;
            body = t[c] == ',' ? cxf_sk(t, c + 1, n) : c;
        }
        body++;
    }
    if (np > CXF_NOT && cxf_sk(t, body, n) == n) np = CXF_NOT;
    for (int i = body; i < n && np > CXF_NOT; i++) {
        if (t[i] == '#' && t[i + 1] == '#') i++;
        else if (!cxm_idch(t[i] & 255) && t[i] != ' ' && t[i] != '(' && t[i] != ')' && t[i] != ',' && t[i] != ';') np = CXF_NOT;
    }
    if (cxf_nma == cxf_macap) {
        int cap = cxf_macap ? cxf_macap * 2 : 64;
        struct cxf_mac *p = realloc(cxf_ma, (size_t)cap * sizeof *p);
        if (!p) { cxm_start(u, line); cxm_m("out of memory for macros"); return cxm_fail(); }
        cxf_ma = p; cxf_macap = cap;
    }
    if (cxf_nmx + n + 1 > cxf_mxcap) {
        int cap = (cxf_nmx + n + 1) * 2;
        char *p = realloc(cxf_mx, (size_t)cap);
        if (!p) { cxm_start(u, line); cxm_m("out of memory for macros"); return cxm_fail(); }
        cxf_mx = p; cxf_mxcap = cap;
    }
    struct cxf_mac *m = &cxf_ma[cxf_nma++];
    int *head = &cxf_mh[cxf_mhash(t + a, z - a)];
    if (!(m->name = cxm_keepn(t + a, z - a))) { cxf_nma--; cxm_start(u, line); cxm_m("out of memory for macros"); return cxm_fail(); }
    m->np = np; m->line = line; m->cond = cond; m->text = cxf_nmx; m->next = *head; *head = cxf_nma; m->call = call;
    if (np > CXF_NOT) { memcpy(cxf_mx + cxf_nmx, t + from, (size_t)(n - from + 1)); cxf_nmx += n - from + 1; }
    return 0;
}
static int cxf_replace(char *t, int line);
static struct cxf_mac *cxf_taken; /* what the next look for a macro finds: one of the branches, to see what it gives */
static int cxf_deep;
/* stands for an argument, whatever it is: no file can have it in a name or in the text of a macro kept here */
#define CXF_ARG "\2"
/* a call of M, or of the name that it gives, with one argument (behind the call, when M takes none) calls a releaser */
static int cxf_frees(struct cxf_mac *m, int line) {
    char t[CXF_MT];
    if (cxf_deep == 8 || ++cxf_steps > 200) return 0;
    snprintf(t, sizeof t, m->np ? "%s(" CXF_ARG ")" : "%s()(" CXF_ARG ")", m->name);
    cxf_deep++; cxf_taken = m;
    int ok = cxf_replace(t, line);
    cxf_deep--;
    int n = cxm_len(t), a = cxf_sk(t, 0, n), z = cxf_wd(t, a, n);
    return ok && t[cxf_sk(t, z, n)] == '(' && cxf_isrel(t + a, z - a);
}
/* The macro that the name P[0..N) is at LINE, or 0.  Under #if more than one may be in use: when they differ, it is the one
   that cxf_frees, as cxf_isrel takes every releaser macro, and none when none does.  A releaser's own name stays. */
static struct cxf_mac *cxf_macro_at(const char *p, int n, int line) {
    struct cxf_mac *found = 0;
    int differ = 0;
    if (cxf_taken) { found = cxf_taken; cxf_taken = 0; return found; }
    if (cxf_isrel((char *)p, n)) return 0;
    for (int pass = 0; pass <= differ; pass++) for (int i = cxf_mh[cxf_mhash(p, n)]; i; i = cxf_ma[i - 1].next) {
        struct cxf_mac *m = &cxf_ma[i - 1];
        if (m->line >= line || !cxm_eqn((char *)p, n, m->name)) continue;
        if (m->np > CXF_NOT) {
            if (pass && cxf_frees(m, line)) return m;
            if (!found) found = m;
            else if (found->np != m->np || strcmp(cxf_mx + found->text, cxf_mx + m->text)) differ = 1;
        }
        if (!m->cond) break;
    }
    return differ ? 0 : found;
}
/* The macros in the text T are replaced, and the ones in what they give.  0: it is none of the texts looked for here, as it is
   too long or does not end (a macro that names itself). */
static int cxf_replace(char *t, int line) {
    for (int i = 0; t[i];) {
        if (!cxm_idch(t[i] & 255)) { i++; continue; }
        int b = i, n = cxm_len(t), arg[16], end[16], na = 0;
        i = cxf_wd(t, b, n);
        struct cxf_mac *m = cxf_macro_at(t + b, i - b, line);
        int z = i;
        if (!m) continue;
        if (++cxf_steps > 200) return 0;
        if (m->np >= 0) {
            int depth = 1;
            z = cxf_sk(t, i, n);
            if (t[z] != '(') continue;
            arg[0] = ++z;
            for (; t[z]; z++) {
                if (t[z] == '(') depth++;
                else if (t[z] == ')' && !--depth) break;
                else if (t[z] == ',' && depth == 1) { if (na == 15) return 0; end[na++] = z; arg[na] = z + 1; }
            }
            if (depth) return 0;
            end[na++] = z++;
            if (na != (m->np ? m->np : 1)) return 0;
        }
        char r[CXF_MT], *head = cxf_mx + m->text, *p = head;
        int k = 0, glue = 0;
        if (m->np >= 0) { while (*p != ')') p++; p++; }
        for (int e = cxm_len(head) - (int)(p - head); e > 0;) {
            int w = cxf_wd(p, 0, e), q = -1;
            if (!w && p[0] == '#') {
                while (k && r[k - 1] == ' ') k--;
                w = cxf_sk(p, 2, e); glue = 1; p += w; e -= w;
                continue;
            }
            char one[CXF_MT];
            const char *from = p;
            int len = w ? w : 1;
            if (w && m->np > 0) for (int j = cxf_sk(head, 0, CXF_MT), at = 0; at < m->np; at++) {
                int y = cxf_wd(head, j, CXF_MT);
                if (y - j == w && !strncmp(head + j, p, (size_t)w)) q = at;
                j = cxf_sk(head, cxf_sk(head, y, CXF_MT) + 1, CXF_MT);
            }
            if (q >= 0) {
                int a = cxf_sk(t, arg[q], end[q]), y = end[q];
                while (y > a && t[y - 1] == ' ') y--;
                from = one; len = y - a;
                memcpy(one, t + a, (size_t)len); one[len] = 0;
                if (!glue && p[cxf_sk(p, w, e)] != '#') { if (!cxf_replace(one, line)) return 0; len = cxm_len(one); }
            }
            if (k + len >= CXF_MT) return 0;
            memcpy(r + k, from, (size_t)len); k += len;
            glue = 0; w = w ? w : 1; p += w; e -= w;
        }
        if (b + k + n - z >= CXF_MT) return 0;
        memmove(t + b + k, t + z, (size_t)(n - z + 1));
        memcpy(t + b, r, (size_t)k);
        i = b;
    }
    return 1;
}
static int cxf_tis(int i, char *w) { return i >= 0 && i < cxf_nt && cxm_eqn(cxm_src + cxf_o[i], cxf_n[i], w); }
static int cxf_tp(int i, int c) { return i >= 0 && i < cxf_nt && cxf_k[i] == 2 && cxm_src[cxf_o[i]] == c; }
static int cxf_tid(int i) { return i >= 0 && i < cxf_nt && cxf_k[i] == 1; }
static int cxf_same(int i, int o, int n) {
    int k;
    if (cxf_n[i] != n) return 0;
    k = 0; while (k < n) { if (cxm_src[cxf_o[i] + k] != cxm_src[o + k]) return 0; k = k + 1; }
    return 1;
}
static int cxf_grow(void) {
    int **of[5]; int k; int cap;
    of[0] = &cxf_k; of[1] = &cxf_o; of[2] = &cxf_n; of[3] = &cxf_ln; of[4] = &cxf_mt;
    cap = cxf_cap ? 2 * cxf_cap : 4096; k = 0;
    while (k < 5) {
        int *p = (int *)realloc(*of[k], (size_t)cap * sizeof(int));
        if (!p) return 1;
        *of[k] = p; k = k + 1;
    }
    cxf_cap = cap;
    return 0;
}
/* Token K, a name or a number, ends at I, or a splice cuts it there.  Then its text in one piece is put to *ROOM, behind
   the text of the unit, and is the token.  The end of it in the unit, or -1 without memory. */
static int cxf_wordch(int k, int c) { return cxm_idch(c & 255) || (c == '.' && cxf_k[k] == 3); }
static int cxf_joined(int k, int i, int *room) {
    int o = cxf_o[k], to = *room, end = i;
    for (int j = i;;) {
        for (int m; (m = cxm_mark(cxm_src, j)) != 0;) j += m;
        if (j == end || !cxf_wordch(k, cxm_src[j])) break;
        while (cxf_wordch(k, cxm_src[j])) j++;
        end = j;
    }
    if (end == i) return i;
    if (to + end - o > cxm_srccap && cxm_grow_src(to + end - o)) return 0 - 1;
    for (int j = o; j < end; j++) if ((cxm_src[j] & 255) > 32) cxm_src[to++] = cxm_src[j];
    cxf_o[k] = *room; cxf_n[k] = to - *room; *room = to;
    return end;
}
static int cxf_allocname(char *p, int n) {
    return cxm_eqn(p, n, "malloc") || cxm_eqn(p, n, "calloc") || cxm_eqn(p, n, "strdup") || cxm_eqn(p, n, "cx_read") || cxm_eqn(p, n, "mm_alloc")
        || cxm_eqn(p, n, "mm_zalloc") || cxm_eqn(p, n, "mm_strdup") || cxm_eqn(p, n, "realloc") || cxm_eqn(p, n, "mm_grow");
}
/* T is one name, its place, or 0 */
static char *cxf_onename(char *t) {
    int n = cxm_len(t), a = cxf_sk(t, 0, n), z = cxf_wd(t, a, n);
    if (z == a || (t[a] >= '0' && t[a] <= '9') || cxf_sk(t, z, n) != n) return 0;
    t[z] = 0;
    return t + a;
}
/* T is NAME ( REST ), an optional `;`: both are put to one string each, and REST is given, else 0 */
static char *cxf_onecall(char *t, char **name) {
    int n = cxm_len(t);
    while (n && (t[n - 1] == ' ' || t[n - 1] == ';')) n--;
    t[n] = 0;
    int a = cxf_sk(t, 0, n), z = cxf_wd(t, a, n), q = cxf_sk(t, z, n);
    if (z == a || t[q] != '(' || t[n - 1] != ')') return 0;
    for (n--; t[n - 1] == ' '; n--) { }
    t[n] = 0; t[q] = 0; t[z] = 0;
    *name = t + a;
    return t + q + 1;
}
/* token K is the name P, put to *ROOM as in cxf_joined */
static int cxf_rename(int k, char *p, int *room) {
    int n = cxm_len(p);
    if (*room + n > cxm_srccap && cxm_grow_src(*room + n)) return 1;
    memcpy(cxm_src + *room, p, (size_t)n);
    cxf_o[k] = *room; cxf_n[k] = n; *room += n;
    return 0;
}
/* Each macro that gives one name, or a call of one name with one name, gives its tokens.  Nothing else is replaced, and no
   name of an allocator is: what a file may do with a macro of its own for one stays as it is.  1 without memory. */
/* the name P[0..N) at LINE is, at its last definition before LINE, a macro of the file that takes arguments */
static int cxf_callmacro(const char *p, int n, int line) {
    for (int i = cxf_mh[cxf_mhash(p, n)]; i; i = cxf_ma[i - 1].next) {
        struct cxf_mac *m = &cxf_ma[i - 1];
        if (m->line < line && cxm_eqn((char *)p, n, m->name)) return m->call;
    }
    return 0;
}
/* the ')' that closes the '(' at token I + 1, or -1 */
static int cxf_callend(int i) {
    for (int j = i + 1, depth = 0; j < cxf_nt; j++) {
        if (cxf_tp(j, '(')) depth++;
        else if (cxf_tp(j, ')') && !--depth) return j;
    }
    return -1;
}
/* the call of a macro at token *I, whose ')' is token END, stands as NAME ( ) at *OUT on */
static void cxf_noargs(int *i, int *out, int end) {
    int o = *out, at = *i;
    o++; cxf_k[o] = cxf_k[at + 1]; cxf_o[o] = cxf_o[at + 1]; cxf_n[o] = 1; cxf_ln[o] = cxf_ln[at + 1];
    o++; cxf_k[o] = cxf_k[end]; cxf_o[o] = cxf_o[end]; cxf_n[o] = 1; cxf_ln[o] = cxf_ln[end];
    *out = o; *i = end;
}
/* Macros of the file: a name that gives a releaser or an allocator is renamed to it.  In the file as it is (not after the
   preprocessor), the arguments of a call of another macro that takes arguments are taken out: what the macro makes of
   them (sizeof(*(x)), #x, nothing) is seen only after the preprocessor, where a safe file is read too (cxm_released). */
static unsigned cxf_hash(int i) {
    unsigned h = 2166136261u; int k = 0;
    while (k < cxf_n[i]) { h = (h ^ (unsigned char)cxm_src[cxf_o[i] + k]) * 16777619u; k = k + 1; }
    return h & 4095;
}
/* tokens by their text: bucket heads (entry + 1), the token and the next entry of each entry */
typedef struct { int head[4096]; int *tok; int *next; int n, cap; } CxfSet;
static void cxfs_clear(CxfSet *s) { if (s->n) { memset(s->head, 0, sizeof s->head); s->n = 0; } }
/* the entry of a token written as the one at K, or -1 */
static int cxfs_find(CxfSet *s, int k) {
    int e = s->head[cxf_hash(k)];
    while (e && !(s->tok[e - 1] == k || (k > 0 && s->tok[e - 1] > 0 && cxf_same(s->tok[e - 1], cxf_o[k], cxf_n[k])))) e = s->next[e - 1];
    return e - 1;
}
/* a new entry for the token at K; -1 when out of memory */
static int cxfs_add(CxfSet *s, int k) {
    if (s->n == s->cap) {
        int cap = s->cap ? s->cap * 2 : 64;
        int *t = (int *)realloc(s->tok, (size_t)cap * sizeof(int));
        if (t) s->tok = t;
        int *n = t ? (int *)realloc(s->next, (size_t)cap * sizeof(int)) : 0;
        if (!n) return 0 - 1;
        s->next = n; s->cap = cap;
    }
    unsigned h = cxf_hash(k);
    s->tok[s->n] = k; s->next[s->n] = s->head[h]; s->n = s->n + 1; s->head[h] = s->n;
    return s->n - 1;
}
/* the declared names of the body cxf_dlb..cxf_drb and the names whose address it takes from LB on */
static CxfSet cxf_decl; static CxfSet cxf_addr; static CxfSet cxf_owns; static int cxf_dlb = -1, cxf_drb = -1;
static int cxf_macros(int *room) {
    int out = 0;
    for (int i = 0; i < cxf_nt; i++, out++) {
        char t[CXF_MT], name[CXF_MT], *p;
        cxf_steps = 0;
        struct cxf_mac *m = cxf_k[i] == 1 ? cxf_macro_at(cxm_src + cxf_o[i], cxf_n[i], cxf_ln[i]) : 0;
        int k = out, skip = 0, line = cxf_ln[i];
        cxf_k[k] = cxf_k[i]; cxf_o[k] = cxf_o[i]; cxf_n[k] = cxf_n[i]; cxf_ln[k] = line; cxf_mt[k] = cxf_mt[i];
        int end = cxf_k[i] == 1 && cxf_tp(i + 1, '(') && cxf_callmacro(cxm_src + cxf_o[i], cxf_n[i], line) ? cxf_callend(i) : -1;
        if (!m) { if (end > 0) cxf_noargs(&i, &out, end); continue; }
        cxm_cpyn(name, cxm_src + cxf_o[i], cxf_n[i], CXF_MT);
        if (m->np == CXF_OBJECT) {
            if (!cxf_replace(name, line) || (p = cxf_onename(name)) == 0) continue;
            memmove(name, p, (size_t)cxm_len(p) + 1);
            m = cxf_macro_at(name, cxm_len(name), line);
        }
        char *arg = 0;
        if (m && m->np >= 0 && cxf_tp(i + 1, '(')) {
            p = 0;
            if (m->np == 1 && cxm_len(name) + 4 < CXF_MT) { /* NAME(x) is R(x) for every x: the argument stays as it is */
                snprintf(t, sizeof t, "%s(" CXF_ARG ")", name);
                char *x = cxf_replace(t, line) ? cxf_onecall(t, &p) : 0;
                if (!x || strcmp(x + cxf_sk(x, 0, cxm_len(x)), CXF_ARG)) p = 0;
            }
            if (!p) {
                int n = (int)strlen(name), depth = 0, j = i + 1;
                memcpy(t, name, (size_t)n);
                for (; j < cxf_nt; j++) {
                    if (n + cxf_n[j] + 2 > CXF_MT) { depth = -1; break; }
                    t[n++] = ' '; memcpy(t + n, cxm_src + cxf_o[j], (size_t)cxf_n[j]); n += cxf_n[j];
                    if (cxf_tp(j, '(')) depth++;
                    else if (cxf_tp(j, ')') && !--depth) break;
                }
                t[n] = 0;
                if (!depth && j < cxf_nt && cxf_replace(t, line)) {
                    if ((p = cxf_onename(t)) != 0) skip = j - i;
                    else if (j > i + 2 && (arg = cxf_onecall(t, &p)) != 0 && (arg = cxf_onename(arg)) != 0) skip = j - i;
                    else p = 0;
                }
            }
            if (!p) { if (end > 0) cxf_noargs(&i, &out, end); continue; } /* a call that gives no name */
        } else p = name;
        if (cxf_allocname(p, cxm_len(p))) continue;
        if (cxf_rename(k, p, room)) return 1;
        if (arg) { /* NAME ( ... ) is R ( ARG ): four tokens of the ones that were there */
            int last = i + skip;
            out++; cxf_k[out] = 2; cxf_o[out] = cxf_o[i + 1]; cxf_n[out] = 1; cxf_ln[out] = line;
            out++; cxf_k[out] = 1; cxf_ln[out] = line;
            if (cxf_rename(out, arg, room)) return 1;
            out++; cxf_k[out] = 2; cxf_o[out] = cxf_o[last]; cxf_n[out] = 1; cxf_ln[out] = cxf_ln[last];
        }
        i += skip;
    }
    cxf_nt = out;
    cxf_dlb = cxf_drb = -1;
    return 0;
}
/* cxm_released: the line of the file where each line of the text after the preprocessor begins, and MARKS pairs of an offset
   and the line of the file from there on: a call or a spliced line over several lines moves the rest of a line of the text */
static const int *cxf_lines, *cxf_marks;
static int cxf_nmarks;
/* tokens of the cleaned unit (comments and directive lines are blanks already); 1 bracket mismatch, 2 out of memory */
static int cxf_lex(void) {
    const unsigned char *cxm_classes = word_classes();
    char *s; int n; int i; int line; int c; int sp; int k; int o; int room;
    s = cxm_src; n = cxm_nsrc; i = 0; line = 1; cxf_nt = 0; room = n + 1;
    cxf_dlb = cxf_drb = -1; /* new tokens: the table of declarations is of no body */
    int fl = cxf_lines ? cxf_lines[0] : 0, mk = 0;
    while (i < n) {
        c = s[i] & 255;
        if (cxf_lines) while (mk < cxf_nmarks && cxf_marks[2 * mk] <= i) { fl = cxf_marks[2 * mk + 1]; mk++; }
        if (c == '\n') { line = line + 1; i = i + 1; if (cxf_lines) fl = cxf_lines[line - 1]; continue; }
        if (c <= 32) { i = i + 1; continue; }
        if (cxf_nt >= cxf_cap && cxf_grow()) return 2;
        cxf_o[cxf_nt] = i; cxf_ln[cxf_nt] = cxf_lines ? fl : line; cxf_mt[cxf_nt] = 0 - 1;
        int kind = cxm_classes[c], start = i;
        if (kind & 1) {
            do { i++; } while (cxm_classes[(unsigned char)s[i]] & 3);
            cxf_k[cxf_nt] = 1;
        } else if (kind & 6) {
            i += word_span(s + i, n - i, 0);
            cxf_k[cxf_nt] = c == '.' && i == start + 1 ? 2 : 3;
        } else {
            i++;
            cxf_k[cxf_nt] = 2;
        }
        cxf_n[cxf_nt] = i - start;
        if (s[i] == 1 && cxm_idch(c)) {
            o = i; i = cxf_joined(cxf_nt, i, &room); s = cxm_src;
            if (i < 0) return 2;
            while (o < i) { if (s[o] == '\n') line = line + 1; o = o + 1; }
        }
        cxf_nt = cxf_nt + 1;
    }
    if (cxf_nma) { if (cxf_macros(&room)) return 2; s = cxm_src; }
    sp = 0; k = 0;
    while (k < cxf_nt) {
        if (cxf_k[k] == 2) {
            c = s[cxf_o[k]];
            if (c == '(' || c == '[' || c == '{') { if (sp >= 4096) return 1; cxf_stk[sp] = k; sp = sp + 1; }
            else if (c == ')' || c == ']' || c == '}') { if (sp <= 0) return 1; sp = sp - 1; o = cxf_stk[sp]; cxf_mt[o] = k; cxf_mt[k] = o; }
        }
        k = k + 1;
    }
    return sp != 0;
}
static int cxf_releaser(int i) { return cxf_tid(i) && cxf_isrel(cxm_src + cxf_o[i], cxf_n[i]); }
/* the token of the plain name that tokens A..E (inclusive) are, parentheses and one cast stripped, or -1 */
static int cxf_plainarg(int a, int e) {
    int c; int j; int typ;
    while (a < e && cxf_tp(a, '(') && cxf_mt[a] == e) { a = a + 1; e = e - 1; }
    if (a < e && cxf_tp(a, '(') && cxf_mt[a] > a && cxf_mt[a] < e && cxf_tid(a + 1)) {
        c = cxf_mt[a]; typ = 1; j = a + 1;
        while (j < c) { if (!(cxf_tid(j) || cxf_tp(j, '*'))) typ = 0; j = j + 1; }
        if (typ) a = c + 1;
        while (a < e && cxf_tp(a, '(') && cxf_mt[a] == e) { a = a + 1; e = e - 1; }
    }
    if (a == e && cxf_tid(a)) return a;
    return 0 - 1;
}
/* releaser call at I: the token of its single plain-name argument, or -1 */
static int cxf_relarg(int i) {
    if (!cxf_releaser(i) || cxf_tp(i - 1, '.') || cxf_tp(i - 1, '>')) return -1;
    int left = i, call = i + 1;
    while (cxf_tp(left - 1, '(') && cxf_mt[left - 1] == call) { left--; call++; }
    if (!cxf_tp(call, '(') || cxf_mt[call] < 0) return -1;
    return cxf_plainarg(call + 1, cxf_mt[call] - 1);
}
/* Functions of this unit that release a parameter on every path (item 5): the name and a bit per parameter.
   A parameter P of function F is released when a statement of the body of F at its own level (after `;`, `{`
   or `}` of the body, outside every parenthesis and brace) is free(P) or a call of such a function with P in
   the released place, and no `return` or `goto` and no write of P comes before it. */
static int cxf_sfo[CXF_NR]; static int cxf_sfn[CXF_NR]; static int cxf_sfm[CXF_NR]; static int cxf_nsf;
/* the call at K: the bits of the parameters its function releases, or 0 */
static int cxf_relmask(int k) {
    int s;
    if (!cxf_tid(k) || !cxf_tp(k + 1, '(') || cxf_mt[k + 1] < 0 || cxf_tp(k - 1, '.') || cxf_tp(k - 1, '>')) return 0;
    s = 0; while (s < cxf_nsf) { if (cxf_same(k, cxf_sfo[s], cxf_sfn[s])) return cxf_sfm[s]; s = s + 1; }
    return 0;
}
/* the inclusive range of argument N of the parenthesis at P into *A, *E; 0 when there is none */
static int cxf_nth(int p, int n, int *a, int *e) {
    int j; int c; int s;
    c = cxf_mt[p]; j = p + 1; s = j;
    while (j <= c) {
        if ((cxf_tp(j, '(') || cxf_tp(j, '[') || cxf_tp(j, '{')) && cxf_mt[j] > j) { j = cxf_mt[j] + 1; continue; }
        if (cxf_tp(j, ',') || j == c) { if (!n) { *a = s; *e = j - 1; return s <= j - 1; } n = n - 1; s = j + 1; }
        j = j + 1;
    }
    return 0;
}
/* the call at K: the token of the plain name in its released place N, or -1 */
static int cxf_relparam(int k, int n) {
    int a; int e;
    if (!(cxf_relmask(k) >> n & 1) || !cxf_nth(k + 1, n, &a, &e)) return 0 - 1;
    return cxf_plainarg(a, e);
}
static int cxf_has(int i, char *w) {
    int n; int j; int k;
    n = 0; while (w[n]) n = n + 1;
    if (!cxf_tid(i)) return 0;
    j = 0;
    while (j + n <= cxf_n[i]) { k = 0; while (k < n && cxm_src[cxf_o[i] + j + k] == w[k]) k = k + 1; if (k == n) return 1; j = j + 1; }
    return 0;
}
static int cxf_locnr(int i) { int r; r = 0; while (r < cxf_nnr) { if (cxf_same(i, cxf_nro[r], cxf_nrn[r])) return 1; r = r + 1; } return 0; }
static int cxf_noret(int i) {
    return cxf_tis(i, "exit") || cxf_tis(i, "abort") || cxf_tis(i, "_exit") || cxf_tis(i, "_Exit") || cxf_tis(i, "sy_exit") ||
           cxf_tis(i, "die") || cxf_tis(i, "fatal") || cxf_tis(i, "longjmp") || cxf_tis(i, "siglongjmp") || cxf_has(i, "panic") ||
           cxf_has(i, "die_") || cxf_has(i, "fatal_") || cxf_has(i, "_die") || cxf_locnr(i);
}
static int cxf_kw(int i) {
    return cxf_tis(i, "return") || cxf_tis(i, "else") || cxf_tis(i, "case") || cxf_tis(i, "do") || cxf_tis(i, "sizeof") || cxf_tis(i, "goto");
}
static int cxf_var(int i, int add) {
    int v;
    unsigned h = cxf_hash(i);
    v = cxf_vhead[h] - 1; while (v >= 0) { if (cxf_same(i, cxf_vo[v], cxf_vl[v])) return v; v = cxf_vnext[v] - 1; }
    if (!add) return 0 - 1;
    if (cxf_widen()) { cxf_ov(2); return 0 - 1; }
    cxf_vnext[cxf_nv] = cxf_vhead[h]; cxf_vhash[cxf_nv] = (int)h; cxf_vhead[h] = cxf_nv + 1;
    cxf_vo[cxf_nv] = cxf_o[i]; cxf_vl[cxf_nv] = cxf_n[i]; cxf_vd[cxf_nv] = 0; CXF_AT(cxf_st, 0, cxf_nv) = 0; CXF_AT(cxf_fl, 0, cxf_nv) = 0; cxf_doubt[cxf_nv] = 0;
    cxf_nv = cxf_nv + 1;
    return cxf_nv - 1;
}
/* the first finding of the unit (kind 1 E2, 2 E2b); nothing at an unreachable point */
static int cxf_report(int v, int line, int kind) {
    if (cxf_dd[0] || cxf_hit || cxf_quiet) return 0;
    if (!cxm_safe && !CXF_AT(cxf_pf, 0, v)) {
        if (!cxf_doubt[v] && cxf_u < cxm_rootn) {
            cxm_unproven = cxm_unproven + 1;
            if (cxm_list) {
                cxm_start(cxf_u, line); cxm_m(kind == 2 ? "note: unproven double free of " : "note: unproven use after free of ");
                cxm_mn(cxm_src + cxf_vo[v], cxf_vl[v]); cxm_m(" in "); cxm_mn(cxm_src + cxf_fo, cxf_fn); cxm_fail();
            }
        }
        cxf_doubt[v] = 1;
        return 0;
    }
    cxf_hit = kind; cxf_hv = v; cxf_hl = line;
    return 0;
}
static int cxf_cpy(int a, int b) {
    int v;
    v = 0;
    while (v < cxf_nv) {
        CXF_AT(cxf_st, a, v) = CXF_AT(cxf_st, b, v); CXF_AT(cxf_fl, a, v) = CXF_AT(cxf_fl, b, v); CXF_AT(cxf_pf, a, v) = CXF_AT(cxf_pf, b, v); CXF_AT(cxf_al, a, v) = CXF_AT(cxf_al, b, v);
        CXF_AT(cxf_gt, a, v) = CXF_AT(cxf_gt, b, v); CXF_AT(cxf_gv, a, v) = CXF_AT(cxf_gv, b, v); v = v + 1;
    }
    v = 0; while (v < 2) { cxf_et[a][v] = cxf_et[b][v]; cxf_ev[a][v] = cxf_ev[b][v]; v = v + 1; }
    cxf_dd[a] = cxf_dd[b];
    return 0;
}
static int cxf_samet(int a, int b) { return a == b || (a > 0 && b > 0 && cxf_same(a, cxf_o[b], cxf_n[b])); }
/* the constants at tokens A and B are written alike */
static int cxf_samev(int a, int b) { return cxf_samet(a, b) && (!cxf_tp(a, '-') || cxf_samet(a + 1, b + 1)); }
/* a test that both arms can take: what one path proved holds no longer (ALL: whatever it was) */
static int cxf_choice(int a, int all) { int v; v = 0; while (v < cxf_nv) { if (all) CXF_AT(cxf_pf, a, v) = CXF_AT(cxf_pf, a, v) & 1; else if (!(CXF_AT(cxf_pf, a, v) & 1)) CXF_AT(cxf_pf, a, v) = 0; v = v + 1; } return 0; }
static int cxf_join(int a, int b) {
    int v;
    if (cxf_dd[b]) return 0;
    if (cxf_dd[a]) return cxf_cpy(a, b);
    v = 0;
    while (v < cxf_nv) {
        int f = CXF_AT(cxf_st, a, v) ? a : b;
        if (CXF_AT(cxf_st, a, v) && CXF_AT(cxf_st, b, v)) {
            if (CXF_AT(cxf_gt, a, v) && (!cxf_samet(CXF_AT(cxf_gt, a, v), CXF_AT(cxf_gt, b, v)) || !cxf_samev(CXF_AT(cxf_gv, a, v), CXF_AT(cxf_gv, b, v)))) CXF_AT(cxf_gt, a, v) = 0;
        } else if (CXF_AT(cxf_st, f, v)) {
            int e = cxf_et[f][0] ? 0 : 1;
            if (CXF_AT(cxf_gt, f, v)) { CXF_AT(cxf_gt, a, v) = CXF_AT(cxf_gt, f, v); CXF_AT(cxf_gv, a, v) = CXF_AT(cxf_gv, f, v); }
            else { CXF_AT(cxf_gt, a, v) = cxf_et[f][e]; CXF_AT(cxf_gv, a, v) = cxf_ev[f][e]; }
        }
        CXF_AT(cxf_pf, a, v) = (CXF_AT(cxf_pf, a, v) & CXF_AT(cxf_pf, b, v) & 1) | ((CXF_AT(cxf_pf, a, v) | CXF_AT(cxf_pf, b, v)) & 2);
        if (!CXF_AT(cxf_st, a, v) && CXF_AT(cxf_st, b, v)) { CXF_AT(cxf_st, a, v) = 1; CXF_AT(cxf_fl, a, v) = CXF_AT(cxf_fl, b, v); }
        if (CXF_AT(cxf_al, a, v) != CXF_AT(cxf_al, b, v)) CXF_AT(cxf_al, a, v) = 0 - 1;
        v = v + 1;
    }
    v = 0;
    while (v < 2) {
        int w = 0; /* without an equality its value is a token of a walk before, perhaps of another unit */
        while (cxf_et[a][v] && w < 2 && !(cxf_samet(cxf_et[a][v], cxf_et[b][w]) && cxf_samev(cxf_ev[a][v], cxf_ev[b][w]))) w = w + 1;
        if (w == 2) cxf_et[a][v] = 0;
        v = v + 1;
    }
    return 0;
}
static int cxf_kill(int a) { int v; v = 0; while (v < cxf_w) { CXF_AT(cxf_st, a, v) = 0; CXF_AT(cxf_fl, a, v) = 0; CXF_AT(cxf_pf, a, v) = 0; CXF_AT(cxf_gt, a, v) = 0; CXF_AT(cxf_al, a, v) = 0 - 1; v = v + 1; } cxf_et[a][0] = 0; cxf_et[a][1] = 0; cxf_dd[a] = 1; return 0; }
static int cxf_adds(int a, int b) {
    int v;
    if (cxf_dd[b]) return 0;
    v = 0; while (v < cxf_nv) { if (CXF_AT(cxf_st, b, v) && (cxf_dd[a] || !CXF_AT(cxf_st, a, v))) return 1; v = v + 1; }
    return 0;
}
static int cxf_new(void) { if (cxf_ns >= CXF_S) { cxf_ov(1); return CXF_S - 1; } cxf_ns = cxf_ns + 1; return cxf_ns - 1; }
/* a declaration of V at the current depth: a deeper block saves the outer state of V first */
static int cxf_shadow(int v) {
    if (cxf_vd[v] >= cxf_depth) return 0;
    if (cxf_nsh == cxf_shcap) {
        int cap = cxf_shcap ? cxf_shcap * 2 : 64;
        int **t[4] = {&cxf_shv, &cxf_shs, &cxf_shf, &cxf_shd};
        for (int k = 0; k < 4; k++) {
            int *p = (int *)realloc(*t[k], (size_t)cap * sizeof(int));
            if (!p) { cxf_ov(6); return 0; }
            *t[k] = p;
        }
        cxf_shcap = cap;
    }
    cxf_shv[cxf_nsh] = v; cxf_shs[cxf_nsh] = CXF_AT(cxf_st, 0, v); cxf_shf[cxf_nsh] = CXF_AT(cxf_fl, 0, v); cxf_shd[cxf_nsh] = cxf_vd[v];
    cxf_nsh = cxf_nsh + 1;
    cxf_vd[v] = cxf_depth;
    return 0;
}
/* the end of the operand of the sizeof at K (not evaluated, not a use) */
static int cxf_szend(int k, int b) {
    int j;
    j = k + 1;
    if (cxf_tp(j, '(') && cxf_mt[j] > j) return cxf_mt[j] + 1;
    while (j < b && (cxf_tp(j, '*') || cxf_tp(j, '&') || cxf_tp(j, '!') || cxf_tp(j, '~') || cxf_tp(j, '-') || cxf_tp(j, '+'))) j = j + 1;
    if (j < b && cxf_tp(j, '(') && cxf_mt[j] > j) return cxf_mt[j] + 1;
    if (j < b && cxf_tid(j)) j = j + 1;
    while (j < b) {
        if ((cxf_tp(j, '[') || cxf_tp(j, '(')) && cxf_mt[j] > j) { j = cxf_mt[j] + 1; continue; }
        if (cxf_tp(j, '.') && cxf_tid(j + 1)) { j = j + 2; continue; }
        if (cxf_tp(j, '-') && cxf_tp(j + 1, '>') && cxf_tid(j + 2)) { j = j + 3; continue; }
        break;
    }
    return j;
}
/* first token of the last statement before the closing brace RB, or -1 */
static int cxf_last(int lb, int rb) {
    int j;
    j = rb - 1;
    if (!cxf_tp(j, ';')) return 0 - 1;
    j = j - 1;
    while (j > lb) {
        if ((cxf_tp(j, ')') || cxf_tp(j, ']')) && cxf_mt[j] >= 0) { j = cxf_mt[j] - 1; continue; }
        if (cxf_tp(j, ';') || cxf_tp(j, '{') || cxf_tp(j, '}')) break;
        j = j - 1;
    }
    return j + 1;
}
static int cxf_isdecl(int k) {
    if (!(cxf_tp(k + 1, ';') || cxf_tp(k + 1, ',') || cxf_tp(k + 1, '=') || cxf_tp(k + 1, '[') || cxf_tp(k + 1, ')'))) return 0;
    if (cxf_tid(k - 1) && !cxf_kw(k - 1)) return 1;
    return cxf_tp(k - 1, '*') && (cxf_tid(k - 2) || cxf_tp(k - 2, '*') || cxf_tp(k - 2, ',')) && !cxf_kw(k - 2);
}
/* the table of the declarations of [LB, RB), read once for the body; 1 when out of memory */
static int cxf_decls(int lb, int rb, int k) {
    cxfs_clear(&cxf_decl); cxfs_clear(&cxf_addr); /* the tokens may be new: not by their hash */
    cxf_dlb = cxf_drb = -1;
    while (k < rb) {
        if (cxf_tid(k) && cxf_isdecl(k) && cxfs_add(&cxf_decl, k) < 0) return 1;
        if (k >= lb && cxf_tp(k, '&') && k + 1 < rb && cxfs_add(&cxf_addr, k + 1) < 0) return 1;
        k = k + 1;
    }
    cxf_dlb = lb; cxf_drb = rb;
    return 0;
}
static int cxf_local(int i, int lb, int rb) {
    int k;
    k = lb; if (cxf_tp(lb - 1, ')') && cxf_mt[lb - 1] > 0) k = cxf_mt[lb - 1];
    if ((lb == cxf_dlb && rb == cxf_drb) || !cxf_decls(lb, rb, k)) {
        return cxfs_find(&cxf_decl, i) >= 0;
    }
    while (k < rb) { if (cxf_tid(k) && cxf_same(k, cxf_o[i], cxf_n[i]) && cxf_isdecl(k)) return 1; k = k + 1; }
    return 0;
}
/* every declaration of the name at I in the function [LB, RB) (parameters included) is a pointer: `T *name`, and there
   is one; an integer that holds an address or a difference of two pointers is no pointer */
static int cxf_isptr(int i, int lb, int rb) {
    int k; int n;
    k = lb; n = 0; if (cxf_tp(lb - 1, ')') && cxf_mt[lb - 1] > 0) k = cxf_mt[lb - 1];
    if ((lb == cxf_dlb && rb == cxf_drb) || !cxf_decls(lb, rb, k)) { /* every declaration of the text, by its chain */
        int e = cxf_decl.head[cxf_hash(i)];
        for (; e; e = cxf_decl.next[e - 1]) {
            k = cxf_decl.tok[e - 1];
            if (cxf_same(k, cxf_o[i], cxf_n[i])) { if (!cxf_tp(k - 1, '*')) return 0; n = n + 1; }
        }
        return n > 0;
    }
    while (k < rb) {
        if (cxf_tid(k) && cxf_same(k, cxf_o[i], cxf_n[i]) && cxf_isdecl(k)) { if (!cxf_tp(k - 1, '*')) return 0; n = n + 1; }
        k = k + 1;
    }
    return n > 0;
}
static int cxf_stmt(int i, int rb);
static int cxf_send(int i, int rb) {
    int j;
    j = i;
    while (j < rb) {
        if ((cxf_tp(j, '(') || cxf_tp(j, '[') || cxf_tp(j, '{')) && cxf_mt[j] > j) { j = cxf_mt[j] + 1; continue; }
        if (cxf_tp(j, ';') || cxf_tp(j, '}')) return j;
        j = j + 1;
    }
    return rb;
}
/* print the message as it is and stop nothing */
static int cxf_warn() { cxm_fail(); return 0; }
/* the N bytes at S are a decimal number below ten digits */
static int cxf_number(char *s, int n, long *value) {
    int i;
    *value = 0; i = 0;
    while (i < n && n < 10) { if (s[i] < '0' || s[i] > '9') return 0; *value = 10 * *value + (s[i] - '0'); i = i + 1; }
    return n > 0 && n < 10 && (n == 1 || s[0] != '0');
}
/* the text of the loaded unit has an enumerator with the name of N bytes at NAME: its value, written as a number */
static int cxf_enum(char *name, int n, long *value) {
    char *s; int i; int e; int neg; int hit; int prev;
    s = cxm_src; e = cxm_nsrc; i = cxm_tok(s, 0, e); prev = 0;
    while (cxm_tokl) {
        if (cxm_is(s, "enum")) {
            i = cxm_tok(s, i, e);
            if (cxm_tokl && cxm_idch(s[cxm_tokb] & 255)) i = cxm_tok(s, i, e);
            if (cxm_is(s, "{")) {
                prev = 1;
                while (cxm_tokl && !cxm_is(s, "}")) {
                    i = cxm_tok(s, i, e);
                    hit = prev && cxm_tokl == n && cxm_is(s, name);
                    prev = cxm_is(s, ",");
                    if (!hit) continue;
                    i = cxm_tok(s, i, e);
                    if (!cxm_is(s, "=")) return 0;
                    i = cxm_tok(s, i, e);
                    neg = cxm_is(s, "-");
                    if (neg) i = cxm_tok(s, i, e);
                    if (!cxf_number(s + cxm_tokb, cxm_tokl, value)) return 0;
                    if (neg) *value = 0 - *value;
                    i = cxm_tok(s, i, e);
                    return cxm_is(s, ",") || cxm_is(s, "}");
                }
            }
        }
        i = cxm_tok(s, i, e);
    }
    return 0;
}
/* the value of the constant at token T: a number, or an enumerator of this unit or of a module that it uses */
static int cxf_value(int t, long *value) {
    int ok; int k; int n; int cap; char *src; char *name;
    if (cxf_tp(t, '-')) { ok = cxf_value(t + 1, value); *value = 0 - *value; return ok; }
    if (cxf_k[t] == 3) return cxf_number(cxm_src + cxf_o[t], cxf_n[t], value);
    if (!cxf_tid(t) || cxf_local(t, cxf_lb, cxf_rb)) return 0;
    name = cxm_keepx(cxm_src + cxf_o[t], cxf_n[t]);
    if (cxf_enum(name, cxf_n[t], value)) return 1;
    src = cxm_src; n = cxm_nsrc; cap = cxm_srccap; ok = 0; k = 0;
    while (k < cxm_nuse[cxf_u] && !ok) {
        cxm_src = 0; cxm_srccap = 0;
        ok = cxm_load(cxm_arg[cxm_use[cxf_u][k]], cxm_use[cxf_u][k]) == 0 && cxf_enum(name, cxm_len(name), value);
        free(cxm_src);
        k = k + 1;
    }
    cxm_src = src; cxm_nsrc = n; cxm_srccap = cap;
    return ok;
}
static int cxf_opch(int i) { return cxf_tp(i, '+') || cxf_tp(i, '-') || cxf_tp(i, '*') || cxf_tp(i, '/') || cxf_tp(i, '%') || cxf_tp(i, '&') || cxf_tp(i, '|') || cxf_tp(i, '^'); }
/* the name at K may get another value here: an assignment, ++, --, a declaration, or its address is taken */
static int cxf_writes(int k) {
    if (cxf_tp(k + 1, '=')) return !cxf_tp(k + 2, '=');
    if (cxf_opch(k + 1) && cxf_tp(k + 2, '=')) return 1;
    if ((cxf_tp(k + 1, '<') || cxf_tp(k + 1, '>')) && cxf_tp(k + 2, cxm_src[cxf_o[k + 1]]) && cxf_tp(k + 3, '=')) return 1;
    if ((cxf_tp(k + 1, '+') && cxf_tp(k + 2, '+')) || (cxf_tp(k + 1, '-') && cxf_tp(k + 2, '-'))) return 1;
    if ((cxf_tp(k - 1, '+') && cxf_tp(k - 2, '+')) || (cxf_tp(k - 1, '-') && cxf_tp(k - 2, '-'))) return 1;
    return cxf_tp(k - 1, '&') || cxf_isdecl(k);
}
/* state A no longer knows what the name at token K, or with K 0 any name, is equal to */
static int cxf_unknow(int a, int k) {
    int v;
    v = 0; while (v < 2) { if (!k || cxf_samet(cxf_et[a][v], k)) cxf_et[a][v] = 0; v = v + 1; }
    v = 0; while (v < cxf_nv) { if (!k || cxf_samet(CXF_AT(cxf_gt, a, v), k)) CXF_AT(cxf_gt, a, v) = 0; v = v + 1; }
    return 0;
}
/* a loop starts: what its tokens [A, B) write is not known in it */
static int cxf_unknown(int a, int b) { int k; k = a; while (k < b) { if (cxf_tid(k) && cxf_writes(k)) cxf_unknow(0, k); k = k + 1; } return 0; }
/* the name at K is a local of the body whose address is not taken; asked once for each name */
static int cxf_own(int k) {
    int i; int j;
    i = cxfs_find(&cxf_owns, k);
    if (i >= 0) return cxf_ownr[i];
    int own = cxf_local(k, cxf_lb, cxf_rb);
    if (own && cxf_dlb == cxf_lb && cxf_drb == cxf_rb) own = cxfs_find(&cxf_addr, k) < 0;
    else { j = cxf_lb; while (own && j < cxf_rb) { if (cxf_tp(j, '&') && cxf_samet(j + 1, k)) own = 0; j = j + 1; } }
    if ((i = cxfs_add(&cxf_owns, k)) < 0) { cxf_ov(2); return 0; }
    if (cxf_owns.cap > cxf_owncap) {
        int *r = (int *)realloc(cxf_ownr, (size_t)cxf_owns.cap * sizeof(int));
        if (!r) { cxf_ov(2); return 0; }
        cxf_ownr = r; cxf_owncap = cxf_owns.cap;
    }
    cxf_ownr[i] = own;
    return own;
}
/* the name at K is equal to the constant at V in state A; not for a name that others may write */
static int cxf_equal(int a, int k, int v) {
    if (!(cxf_k[v] == 3 || cxf_tid(v) || (cxf_tp(v, '-') && cxf_k[v + 1] == 3)) || !cxf_own(k)) return 0;
    if (!cxf_samet(cxf_et[a][0], k)) { cxf_et[a][1] = cxf_et[a][0]; cxf_ev[a][1] = cxf_ev[a][0]; }
    cxf_et[a][0] = k; cxf_ev[a][0] = v;
    return 0;
}
/* Item 5.  CXF_AL[S][V]: the tracked name whose block V points into (q = p, q = p + n), or -1; a release of one
   releases all of its group.  CXF_RL[V]: the token of the name that took realloc(V, ...); where that name is a
   null pointer the realloc failed and V was not released. */
static int cxf_root(int v) { int n = 0; while (CXF_AT(cxf_al, 0, v) >= 0 && n < cxf_w) { v = CXF_AT(cxf_al, 0, v); n = n + 1; } return v; }
static int cxf_free(int v, int line, int lazy) {
    int r; int w;
    if (CXF_AT(cxf_st, 0, v)) return cxf_report(v, line, 2);
    r = cxf_root(v); w = 0;
    while (w < cxf_nv) {
        if (w == v || cxf_root(w) == r) { CXF_AT(cxf_st, 0, w) = 1; CXF_AT(cxf_fl, 0, w) = line; CXF_AT(cxf_pf, 0, w) = lazy ? 0 : 3; CXF_AT(cxf_gt, 0, w) = 0; }
        w = w + 1;
    }
    return 0;
}
static int cxf_zero(int ca, int cb);
static int cxf_cast(int c);
/* the value after a '=' that starts at token J, past its outer casts to a pointer or a basic type and its outer
   parentheses: its first token.  *E is the ')' that closes the innermost parenthesis taken away (the value ends
   there), or -1 when none was.  One rule for the realloc of item 5 and for a copy of a pointer. */
static int cxf_rhs(int j, int *e) {
    int c;
    *e = 0 - 1;
    while (cxf_tp(j, '(') && (c = cxf_mt[j]) > j) {
        if (cxf_cast(c) && (cxf_tid(c + 1) || cxf_tp(c + 1, '('))) { j = c + 1; continue; }
        if (*e < 0 ? !(cxf_tp(c + 1, ';') || cxf_tp(c + 1, ',')) : c + 1 != *e) break;
        *e = c; j = j + 1;
    }
    return j;
}
/* the name that takes the value whose first token, past casts and parentheses, is K (`n = (T *)realloc(...)`): its
   token, or -1 */
static int cxf_lhs(int k) {
    int j = k, e;
    while (j > 1 && (cxf_tp(j - 1, '(') || (cxf_tp(j - 1, ')') && cxf_cast(j - 1)))) j = cxf_tp(j - 1, '(') ? j - 1 : cxf_mt[j - 1];
    if (!cxf_tp(j - 1, '=') || !cxf_tid(j - 2) || cxf_tp(j - 2, '=') || cxf_rhs(j, &e) != k || !cxf_isptr(j - 2, cxf_lb, cxf_rb)) return 0 - 1;
    if (e >= 0 && cxf_tp(k + 1, '(') && cxf_mt[k + 1] + 1 != e) return 0 - 1;
    return j - 2;
}
/* the realloc at K stands alone (`n = realloc(...)` as a statement or the first value of a declaration), and the first
   later word N of its result is the whole test of an if: `if (n)`, `if (!n)`, `if (n == 0)` or `if (n != 0)`.  Else (the
   result or whether it is null went into a flag, a member, an argument, another name or a switch) the argument is
   left as it was: better a release missed than a correct program refused. */
static int cxf_rtest(int t, int k) {
    int j, o, c;
    if (!(cxf_tp(t - 1, ';') || cxf_tp(t - 1, '{') || cxf_tp(t - 1, '}') || cxf_isdecl(t))) return 0;
    j = cxf_mt[k + 1] + 1;
    while (j < cxf_rb && !(cxf_tid(j) && cxf_samet(j, t))) j = j + 1;
    if (j >= cxf_rb) return 0;
    o = cxf_tp(j - 1, '!') ? j - 2 : j - 1;
    if (!cxf_tp(o, '(') || !cxf_tis(o - 1, "if") || (c = cxf_mt[o]) < 0) return 0;
    if (c == j + 1) return 1;
    return o == j - 1 && (cxf_tp(j + 1, '=') || cxf_tp(j + 1, '!')) && cxf_tp(j + 2, '=') && cxf_zero(j + 3, c);
}
/* the name at K takes the block of the tracked name after its '=' (NAME [+-] N, past casts and parentheses), B the end of
   the expression: its index, or -1 */
static int cxf_alias(int k, int b) {
    int e, j, lim;
    if (!cxf_tp(k + 1, '=') || cxf_tp(k + 2, '=') || !cxf_isptr(k, cxf_lb, cxf_rb)) return 0 - 1;
    j = cxf_rhs(k + 2, &lim);
    if (!cxf_tid(j)) return 0 - 1;
    e = j + 1;
    if ((cxf_tp(e, '+') || cxf_tp(e, '-')) && !cxf_tp(e + 1, cxm_src[cxf_o[e]]) && (cxf_k[e + 1] == 3 || cxf_tid(e + 1))) {
        if (cxf_tp(e, '-') && cxf_tid(e + 1) && cxf_isptr(e + 1, cxf_lb, cxf_rb)) return 0 - 1; /* p - e: a number */
        e = e + 2;
    }
    if (lim >= 0 ? e != lim : !(e >= b || cxf_tp(e, ';') || cxf_tp(e, ','))) return 0 - 1;
    return cxf_var(j, 0);
}
/* the test [A, B) came out as TRUTH in state ST */
static int cxf_know(int st, int a, int b, int truth) {
    int j; int neg; int rel; int c; int v; long have; long want;
    while (cxf_tp(a, '(') && cxf_mt[a] == b - 1) { a = a + 1; b = b - 1; }
    j = a;
    while (j < b) {
        if ((cxf_tp(j, '(') || cxf_tp(j, '[')) && cxf_mt[j] > j) { j = cxf_mt[j] + 1; continue; }
        if (cxf_tp(j, '?') || cxf_tp(j, ',')) return 0;
        j = j + 1;
    }
    v = 0;
    while (v < 2) { /* first ||, then && */
        c = v ? '&' : '|'; j = a;
        while (j < b) {
            if ((cxf_tp(j, '(') || cxf_tp(j, '[')) && cxf_mt[j] > j) { j = cxf_mt[j] + 1; continue; }
            if (cxf_tp(j, c) && cxf_tp(j + 1, c)) {
                if (truth == v) { cxf_know(st, a, j, truth); cxf_know(st, j + 2, b, truth); }
                return 0;
            }
            j = j + 1;
        }
        v = v + 1;
    }
    neg = 0; while (cxf_tp(a, '!')) { neg = !neg; a = a + 1; }
    if (!cxf_tid(a) || (neg && b != a + 1)) return 0;
    rel = 0; c = 0; j = a + 1;
    if (j < b) {
        rel = cxm_src[cxf_o[j]]; c = cxf_tp(j + 1, '=');
        if (!(rel == '<' || rel == '>' || ((rel == '=' || rel == '!') && c)) || cxf_k[j] != 2) return 0;
        j = j + 1 + c;
        if (!(b == j + 1 || (b == j + 2 && cxf_tp(j, '-')))) return 0;
    }
    if (!rel ? (neg ? truth : !truth) : ((rel == '=' && truth) || (rel == '!' && !truth)) && cxf_zero(j, b)) {
        v = 0; /* a null result of realloc: its argument was not released */
        while (v < cxf_nv) {
            if (cxf_rl[v] && cxf_samet(cxf_rl[v], a)) { int w = 0, r = cxf_root(v); while (w < cxf_nv) { if (w == v || cxf_root(w) == r) { CXF_AT(cxf_st, st, w) = 0; CXF_AT(cxf_pf, st, w) = 0; CXF_AT(cxf_gt, st, w) = 0; } w = w + 1; } }
            v = v + 1;
        }
    }
    v = 0;
    while (v < cxf_nv) {
        if (CXF_AT(cxf_st, st, v) && CXF_AT(cxf_gt, st, v) && cxf_samet(CXF_AT(cxf_gt, st, v), a) && cxf_value(CXF_AT(cxf_gv, st, v), &have)) {
            want = 0;
            if (!rel || cxf_value(j, &want)) {
                int is = !rel ? have != 0 : rel == '=' ? have == want : rel == '!' ? have != want :
                         rel == '<' ? have < want || (c && have == want) : have > want || (c && have == want);
                if (is == (neg ? truth : !truth)) { CXF_AT(cxf_st, st, v) = 0; CXF_AT(cxf_pf, st, v) = 0; CXF_AT(cxf_gt, st, v) = 0; }
            }
        }
        v = v + 1;
    }
    if ((rel == '=' && truth) || (rel == '!' && !truth)) cxf_equal(st, a, j);
    return 0;
}
static int cxf_basic(int i);
/* the ')' at C closes a cast to a pointer or a basic type, as in (void *)&p, so a '&' behind it takes an address */
static int cxf_cast(int c) {
    if (!cxf_tp(c, ')') || cxf_mt[c] < 0 || cxf_mt[c] + 1 >= c) return 0;
    int o = cxf_mt[c];
    if (cxf_tid(o - 1) || cxf_tp(o - 1, ')') || cxf_tp(o - 1, ']')) return 0;
    for (int j = o + 1; j < c; j++) if (!cxf_tid(j) && !cxf_tp(j, '*')) return 0;
    return cxf_basic(o + 1) || cxf_tis(o + 1, "struct") || cxf_tis(o + 1, "union") || cxf_tis(o + 1, "enum") || cxf_tp(c - 1, '*');
}
/* tokens [A, B) in source order: releases, uses, reassignments */
static int cxf_expr(int a, int b) {
    int k; int s; int v; int as; int de; int da; int ad; int sz; int lazy; int calls; int e; int n; int x; int y;
    int pe[8]; int pt[8]; int pr[8]; int pl[8]; int np; /* releases at the end of a call: end, name, realloc result, lazy */
    k = a; lazy = 0; calls = 0; np = 0;
    while (k < b || np) {
        while (np && (k > pe[np - 1] || k >= b)) {
            np = np - 1; v = cxf_var(pt[np], 0);
            if (v >= 0) { cxf_free(v, cxf_ln[pt[np]], pl[np]); if (pr[np]) cxf_rl[v] = pr[np]; }
        }
        if (k >= b) break;
        if (cxf_tp(k, '?') || ((cxf_tp(k, '&') || cxf_tp(k, '|')) && cxf_tp(k + 1, cxm_src[cxf_o[k]]))) { lazy = 1; cxf_choice(0, 0); }
        if (cxf_tid(k) && cxf_nv && !cxf_tp(k - 1, '.') && !(cxf_tp(k - 1, '>') && cxf_tp(k - 2, '-')) && cxf_writes(k)) {
            cxf_unknow(0, k);
            e = cxf_tp(k + 2, '-') ? k + 4 : k + 3;
            if (!lazy && cxf_tp(k + 1, '=') && !cxf_tp(k - 1, '*') && (e >= b || cxf_tp(e, ','))) cxf_equal(0, k, k + 2);
        }
        if (cxf_tid(k) && cxf_tp(k + 1, '(') && !cxf_releaser(k)) calls = 1;
        if (cxf_tis(k, "sizeof")) { k = cxf_szend(k, b); continue; }
        if (np < 8 && cxf_nv && cxf_relmask(k)) { /* a function of this unit that releases its parameter */
            n = 0;
            while (n < 31 && np < 8) { s = cxf_relparam(k, n); if (s >= 0 && cxf_var(s, 0) >= 0) { pe[np] = cxf_mt[k + 1]; pt[np] = s; pr[np] = 0; pl[np] = lazy; np = np + 1; } n = n + 1; }
        }
        if (np < 8 && cxf_nv && cxf_tis(k, "realloc") && cxf_tp(k + 1, '(') && cxf_mt[k + 1] > k && (n = cxf_lhs(k)) >= 0 && !cxf_tp(n - 1, '.') && !cxf_tp(n - 1, '>')
            && cxf_nth(k + 1, 0, &x, &y) && (s = cxf_plainarg(x, y)) >= 0 && !cxf_samet(s, n) && cxf_var(s, 0) >= 0 && cxf_rtest(n, k)) {
            pe[np] = cxf_mt[k + 1]; pt[np] = s; pr[np] = n; pl[np] = lazy; np = np + 1;
        }
        s = cxf_relarg(k);
        if (s >= 0) {
            v = cxf_var(s, 0);
            if (v >= 0) cxf_free(v, cxf_ln[s], lazy);
            while (cxf_tp(k + 1, ')')) k++;
            k = cxf_mt[k + 1] + 1; continue;
        }
        if (cxf_tid(k) && !cxf_tp(k + 1, '(')) {
            v = cxf_var(k, 0);
            if (v < 0 || cxf_tp(k - 1, '.') || (cxf_tp(k - 1, '>') && cxf_tp(k - 2, '-'))) { k = k + 1; continue; }
            int l = k, r = k;  /* (p) = 0 assigns p as well */
            while (cxf_tp(l - 1, '(') && cxf_tp(r + 1, ')') && cxf_mt[l - 1] == r + 1) { l = l - 1; r = r + 1; }
            as = cxf_tp(r + 1, '=') && !cxf_tp(r + 2, '=');
            de = (cxf_tp(k + 1, ';') || cxf_tp(k + 1, ',') || cxf_tp(k + 1, '=') || cxf_tp(k + 1, '[')) &&
                 ((cxf_tid(k - 1) && !cxf_kw(k - 1)) || (cxf_tp(k - 1, '*') && (cxf_tid(k - 2) || cxf_tp(k - 2, '*') || cxf_tp(k - 2, ',')) && !cxf_kw(k - 2)));
            da = as && cxf_tp(l - 1, '*') && !de;
            ad = cxf_tp(k - 1, '&') && (!(cxf_tid(k - 2) || cxf_tp(k - 2, ')') || cxf_tp(k - 2, ']') || (k >= 2 && cxf_k[k - 2] == 3)) || cxf_cast(k - 2));
            sz = cxf_tis(k - 1, "sizeof") || (cxf_tp(k - 1, '(') && cxf_tis(k - 2, "sizeof"));
            if (sz) { k = k + 1; continue; }
            if (de) cxf_shadow(v);
            if (de || ad || (as && !da && !cxf_tp(k - 1, ']'))) {
                int w = 0, src = de || as ? cxf_alias(r, b) : 0 - 1;
                while (w < cxf_nv) { if (CXF_AT(cxf_al, 0, w) == v) CXF_AT(cxf_al, 0, w) = CXF_AT(cxf_al, 0, v); w = w + 1; }
                CXF_AT(cxf_al, 0, v) = src >= 0 && src != v && cxf_root(src) != v ? src : 0 - 1; cxf_rl[v] = 0;
                CXF_AT(cxf_st, 0, v) = 0; CXF_AT(cxf_pf, 0, v) = 0; CXF_AT(cxf_gt, 0, v) = 0; k = k + 1; continue;
            }
            if (CXF_AT(cxf_st, 0, v)) cxf_report(v, cxf_ln[k], 1);
            k = k + 1; continue;
        }
        k = k + 1;
    }
    if (calls) cxf_choice(0, 1); /* one that does not return may guard what follows */
    return 0;
}
static int cxf_block(int lb) {
    int rb; int j; int nj; int v;
    rb = cxf_mt[lb]; j = lb + 1;
    cxf_depth = cxf_depth + 1;
    while (j < rb) { nj = cxf_stmt(j, rb); if (nj > j) j = nj; else j = j + 1; }
    cxf_depth = cxf_depth - 1;
    while (cxf_nsh > 0 && cxf_vd[cxf_shv[cxf_nsh - 1]] > cxf_depth) {
        cxf_nsh = cxf_nsh - 1; v = cxf_shv[cxf_nsh];
        CXF_AT(cxf_st, 0, v) = cxf_shs[cxf_nsh]; CXF_AT(cxf_pf, 0, v) = 0; CXF_AT(cxf_gt, 0, v) = 0; CXF_AT(cxf_fl, 0, v) = cxf_shf[cxf_nsh]; cxf_vd[v] = cxf_shd[cxf_nsh];
    }
    v = 0; while (v < cxf_nv) { if (cxf_vd[v] > cxf_depth) { CXF_AT(cxf_st, 0, v) = 0; cxf_vd[v] = 0; } v = v + 1; }
    return rb + 1;
}
static int cxf_label(int i) {
    int l;
    l = 0; while (l < cxf_nlb) { if (cxf_same(i, cxf_lbo[l], cxf_lbn[l])) return l + 1; l = l + 1; }
    if (cxf_nlb >= CXF_L) { cxf_ov(3); return 0 - 1; }
    cxf_lbo[cxf_nlb] = cxf_o[i]; cxf_lbn[cxf_nlb] = cxf_n[i]; cxf_kill(cxf_nlb + 1);
    cxf_nlb = cxf_nlb + 1;
    return cxf_nlb;
}
static int cxf_push(int kind) {
    if (cxf_nfr >= CXF_D) { cxf_ov(4); return 0 - 1; }
    cxf_frk[cxf_nfr] = kind; cxf_frdef[cxf_nfr] = 0;
    cxf_frb[cxf_nfr] = cxf_new(); cxf_kill(cxf_frb[cxf_nfr]);
    cxf_frc[cxf_nfr] = cxf_new(); cxf_kill(cxf_frc[cxf_nfr]);
    cxf_fre[cxf_nfr] = cxf_new(); cxf_cpy(cxf_fre[cxf_nfr], 0);
    cxf_nfr = cxf_nfr + 1;
    return cxf_nfr - 1;
}
/* while and for: COND [CA, CB) before every iteration, STEP [SA, SB) after it; the body is read once from the entry
   and once more from entry join back edge when the back edge adds a release; exit = entry join back edge (none for
   a loop without a condition) join every break */
static int cxf_whole(int i, int rb);
static int cxf_loop(int ca, int cb, int sa, int sb, int body, int rb, int forever) {
    int m; int e; int bk; int x; int f; int end; int it; int q;
    m = cxf_ns; end = body;
    cxf_unknown(ca, cxf_whole(body, rb)); cxf_unknown(sa, sb);
    cxf_expr(ca, cb);
    if (!forever) cxf_choice(0, 0);
    e = cxf_new(); cxf_cpy(e, 0); bk = cxf_new(); cxf_cpy(bk, 0);
    f = cxf_push(1);
    if (f < 0) { cxf_ns = m; return cxf_send(body, rb) + 1; }
    it = 0;
    while (it < 2) {
        q = !cxm_safe && !it; cxf_quiet = cxf_quiet + q;
        end = cxf_stmt(body, rb);
        cxf_join(0, cxf_frc[f]);
        cxf_expr(sa, sb); cxf_expr(ca, cb);
        cxf_quiet = cxf_quiet - q;
        if (!forever) cxf_choice(0, 0);
        cxf_cpy(bk, 0);
        if (it == 1 || (cxm_safe && !cxf_adds(e, bk))) break;
        cxf_cpy(0, e); cxf_join(0, bk);
        it = it + 1;
    }
    if (forever) cxf_kill(0); else { x = cxf_new(); cxf_cpy(x, e); cxf_join(x, bk); cxf_cpy(0, x); }
    cxf_join(0, cxf_frb[f]);
    cxf_choice(0, 1);
    cxf_nfr = cxf_nfr - 1; cxf_ns = m;
    return end;
}
/* the end of the statement at I, without reading it */
static int cxf_whole(int i, int rb) {
    int e;
    if (i >= rb) return rb;
    if (cxf_tp(i, '{') && cxf_mt[i] > i) return cxf_mt[i] + 1;
    if ((cxf_tis(i, "if") || cxf_tis(i, "while") || cxf_tis(i, "for") || cxf_tis(i, "switch")) && cxf_tp(i + 1, '(') && cxf_mt[i + 1] > i) {
        e = cxf_whole(cxf_mt[i + 1] + 1, rb);
        if (cxf_tis(i, "if") && cxf_tis(e, "else")) e = cxf_whole(e + 1, rb);
        return e;
    }
    if (cxf_tis(i, "do")) i = cxf_whole(i + 1, rb);
    e = cxf_send(i, rb);
    return cxf_tp(e, ';') ? e + 1 : e;
}
/* the N bytes at S are an integer constant of C (decimal, octal or hexadecimal, a suffix of u, U, l, L), below 2^60 */
static int cxf_lit(char *s, int n, long *value) {
    int i = 0, base = 10, d, any = 0;
    *value = 0;
    if (n > 1 && s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) { base = 16; i = 2; } else if (s[0] == '0') base = 8;
    while (i < n) {
        char ch = s[i];
        d = ch >= '0' && ch <= '9' ? ch - '0' : ch >= 'a' && ch <= 'f' ? ch - 'a' + 10 : ch >= 'A' && ch <= 'F' ? ch - 'A' + 10 : 99;
        if (d >= base) break;
        if (*value >= (1L << 56)) return 0;
        *value = *value * base + d; any = 1; i = i + 1;
    }
    if (!any) return 0;
    while (i < n && (s[i] == 'u' || s[i] == 'U' || s[i] == 'l' || s[i] == 'L')) i = i + 1;
    return i == n;
}
/* Constant value of the tokens [A, B) as the compiler folds it: numbers, enumerators, false, true, NULL, the
   unary operators ! ~ - +, casts, the binary operators of C, ?: and the comma operator.  0 when the tokens are
   not such a constant (a name of a variable, a call, an assignment, sizeof, a division by 0). */
static long cxf_cx(int *k, int b);
static int cxf_cbad;
static long cxf_cun(int *k, int b) {
    int j = *k; long v = 0; int c;
    if (j >= b) { cxf_cbad = 1; return 0; }
    if (cxf_tp(j, '!') || cxf_tp(j, '~') || ((cxf_tp(j, '-') || cxf_tp(j, '+')) && !cxf_tp(j + 1, cxm_src[cxf_o[j]]))) {
        *k = j + 1; v = cxf_cun(k, b);
        return cxf_tp(j, '!') ? !v : cxf_tp(j, '~') ? ~v : cxf_tp(j, '-') ? 0 - v : v;
    }
    if (cxf_tp(j, '(') && cxf_mt[j] > j && cxf_mt[j] < b) {
        c = cxf_mt[j];
        if (cxf_cast(c)) {
            int wide = cxf_tp(c - 1, '*') || cxf_tis(j + 1, "long") || cxf_tis(j + 1, "void");
            *k = c + 1; v = cxf_cun(k, b);
            if (!wide && (v < 0 || v > 127)) cxf_cbad = 1; /* a narrowing cast is not folded here */
            return v;
        }
        *k = j + 1; v = cxf_cx(k, c);
        if (*k != c) cxf_cbad = 1;
        *k = c + 1; return v;
    }
    *k = j + 1;
    if (cxf_tis(j, "false") || cxf_tis(j, "NULL")) return 0;
    if (cxf_tis(j, "true")) return 1;
    if ((cxf_k[j] == 3 && cxf_lit(cxm_src + cxf_o[j], cxf_n[j], &v)) || (cxf_tid(j) && !cxf_tp(j + 1, '(') && cxf_value(j, &v))) return v;
    cxf_cbad = 1; return 0;
}
/* the binary operator at K: its precedence (0: none) and its length in *N */
static int cxf_cop(int k, int b, int *n) {
    int c; int d;
    if (k >= b || cxf_k[k] != 2) return 0;
    c = cxm_src[cxf_o[k]]; d = k + 1 < b && cxf_k[k + 1] == 2 && cxf_o[k + 1] == cxf_o[k] + 1 ? cxm_src[cxf_o[k + 1]] : 0;
    *n = 2;
    if (d == '=' && (c == '=' || c == '!' || c == '<' || c == '>')) return c == '=' || c == '!' ? 6 : 7;
    if ((c == '<' || c == '>') && d == c) return 8;
    if (c == '&' && d == '&') return 2;
    if (c == '|' && d == '|') return 1;
    if (d == '=') return 0;
    *n = 1;
    if (c == '*' || c == '/' || c == '%') return 10;
    if (c == '+' || c == '-') return 9;
    if (c == '<' || c == '>') return 7;
    if (c == '&') return 5;
    if (c == '^') return 4;
    if (c == '|') return 3;
    return 0;
}
static long cxf_cbin(int *k, int b, int min) {
    long l = cxf_cun(k, b); long r; int p; int n; int c; int d;
    while (!cxf_cbad && (p = cxf_cop(*k, b, &n)) >= min && p) {
        c = cxm_src[cxf_o[*k]]; d = n == 2 ? cxm_src[cxf_o[*k + 1]] : 0;
        *k = *k + n; r = cxf_cbin(k, b, p + 1);
        if ((c == '/' || c == '%') && !r) { cxf_cbad = 1; return 0; }
        if (n == 2) l = c == '=' ? l == r : c == '!' ? l != r : c == '&' ? l && r : c == '|' ? l || r : c == '<' ? (d == '<' ? l << r : l <= r) : (d == '>' ? l >> r : l >= r);
        else l = c == '*' ? l * r : c == '/' ? l / r : c == '%' ? l % r : c == '+' ? l + r : c == '-' ? l - r :
                 c == '<' ? l < r : c == '>' ? l > r : c == '&' ? (l & r) : c == '^' ? (l ^ r) : (l | r);
    }
    return l;
}
static long cxf_cx(int *k, int b) {
    long v = cxf_cbin(k, b, 1), t, f;
    if (!cxf_cbad && *k < b && cxf_tp(*k, '?')) {
        *k = *k + 1; t = cxf_cx(k, b);
        if (cxf_cbad || !cxf_tp(*k, ':')) { cxf_cbad = 1; return 0; }
        *k = *k + 1; f = cxf_cx(k, b); v = v ? t : f;
    }
    if (!cxf_cbad && *k < b && cxf_tp(*k, ',')) { *k = *k + 1; v = cxf_cx(k, b); }
    return v;
}
/* the tokens [A, B) are a constant: its value into *V */
static int cxf_const(int a, int b, long *v) {
    int k = a;
    cxf_cbad = 0;
    if (a >= b) return 0;
    *v = cxf_cx(&k, b);
    return !cxf_cbad && k == b;
}
static int cxf_ever(int ca, int cb) { long v; return ca == cb || (cxf_const(ca, cb, &v) && v); }
/* the test [CA, CB) is a constant 0.  A loop with it runs its body once, an if with it never takes its arm */
static int cxf_zero(int ca, int cb) { long v; return cxf_const(ca, cb, &v) && !v; }
/* for ([TYPE] NAME = V; NAME; NAME = 0) with V a number other than 0 and a body BODY..RB that does not write NAME: once */
static int cxf_for_once(int a, int s1, int s2, int c, int body, int rb) {
    int n = s1 - 3, k;
    if (n < a || !cxf_tid(n) || !cxf_tp(n + 1, '=') || cxf_k[n + 2] != 3 || cxf_zero(n + 2, n + 3)) return 0;
    for (k = a; k < n; k++) if (!cxf_tid(k)) return 0;
    if (!(s2 == s1 + 2 && cxf_samet(s1 + 1, n) && c == s2 + 4 && cxf_samet(s2 + 1, n) && cxf_tp(s2 + 2, '=') && cxf_zero(s2 + 3, c))) return 0;
    for (k = body, rb = cxf_whole(body, rb); k < rb; k++) if (cxf_samet(k, n) && cxf_writes(k)) return 0;
    return 1;
}
/* a loop statement whose body at BODY runs once */
static int cxf_once(int body, int rb) {
    int m = cxf_ns, f = cxf_push(1), end;
    if (f < 0) { cxf_ns = m; return cxf_send(body, rb) + 1; }
    end = cxf_stmt(body, rb);
    cxf_join(0, cxf_frc[f]); cxf_join(0, cxf_frb[f]);
    cxf_choice(0, 1);
    cxf_nfr = cxf_nfr - 1; cxf_ns = m;
    return end;
}
static int cxf_stmt(int i, int rb) {
    int c; int j; int e; int a; int m; int s1; int s2; int f; int it; int fall; int bk; int q;
    if (i >= rb) return rb;
    if (cxf_tp(i, '{') && cxf_mt[i] > i) return cxf_block(i);
    if (cxf_tp(i, ';')) return i + 1;
    m = cxf_ns;
    if (cxf_tis(i, "if") && cxf_tp(i + 1, '(') && cxf_mt[i + 1] > i) {
        c = cxf_mt[i + 1];
        cxf_expr(i + 2, c);
        cxf_choice(0, 0);
        e = cxf_new(); cxf_cpy(e, 0);
        cxf_know(0, i + 2, c, 1); cxf_know(e, i + 2, c, 0);
        { long cv; if (cxf_const(i + 2, c, &cv)) cxf_kill(cv ? e : 0); } /* the arm a constant test never takes is dead */
        j = cxf_stmt(c + 1, rb);
        a = cxf_new(); cxf_cpy(a, 0);
        if (cxf_tis(j, "else")) { cxf_cpy(0, e); j = cxf_stmt(j + 1, rb); cxf_join(0, a); }
        else { if (cxf_tis(i - 1, "else")) cxf_choice(e, 1); cxf_join(0, e); }
        cxf_ns = m;
        return j;
    }
    if (cxf_tis(i, "while") && cxf_tp(i + 1, '(') && cxf_mt[i + 1] > i) {
        c = cxf_mt[i + 1];
        if (cxf_zero(i + 2, c)) { /* the body of while (constant 0) never runs */
            e = cxf_new(); cxf_cpy(e, 0); cxf_kill(0);
            f = cxf_push(1);
            if (f < 0) { cxf_cpy(0, e); cxf_ns = m; return cxf_whole(c + 1, rb); }
            j = cxf_stmt(c + 1, rb);
            cxf_nfr = cxf_nfr - 1; cxf_cpy(0, e); cxf_ns = m;
            return j;
        }
        return cxf_loop(i + 2, c, c, c, c + 1, rb, cxf_ever(i + 2, c));
    }
    if (cxf_tis(i, "for") && cxf_tp(i + 1, '(') && cxf_mt[i + 1] > i) {
        c = cxf_mt[i + 1]; s1 = 0 - 1; s2 = 0 - 1; j = i + 2;
        while (j < c) {
            if ((cxf_tp(j, '(') || cxf_tp(j, '[') || cxf_tp(j, '{')) && cxf_mt[j] > j) { j = cxf_mt[j] + 1; continue; }
            if (cxf_tp(j, ';')) { if (s1 < 0) s1 = j; else if (s2 < 0) s2 = j; }
            j = j + 1;
        }
        if (s1 < 0 || s2 < 0) { cxf_expr(i + 2, c); return cxf_loop(c, c, c, c, c + 1, rb, 0); }
        cxf_expr(i + 2, s1);
        if (cxf_for_once(i + 2, s1, s2, c, c + 1, rb)) return cxf_once(c + 1, rb);
        return cxf_loop(s1 + 1, s2, s2 + 1, c, c + 1, rb, cxf_ever(s1 + 1, s2));
    }
    if (cxf_tis(i, "do")) {
        cxf_unknown(i, cxf_whole(i, rb));
        e = cxf_new(); cxf_cpy(e, 0); bk = cxf_new(); cxf_cpy(bk, 0);
        f = cxf_push(1); j = i + 1; c = 0 - 1;
        if (f < 0) { cxf_ns = m; return i + 1; }
        j = cxf_whole(i + 1, rb);
        int once = cxf_tis(j, "while") && cxf_tp(j + 1, '(') && cxf_mt[j + 1] > j && cxf_zero(j + 2, cxf_mt[j + 1]);
        it = 0;
        while (it < 2) {
            q = !cxm_safe && !it && !once; cxf_quiet = cxf_quiet + q;
            j = cxf_stmt(i + 1, rb);
            cxf_join(0, cxf_frc[f]);
            if (cxf_tis(j, "while") && cxf_tp(j + 1, '(') && cxf_mt[j + 1] > j) { c = cxf_mt[j + 1]; cxf_expr(j + 2, c); cxf_choice(0, 0); }
            cxf_quiet = cxf_quiet - q;
            cxf_cpy(bk, 0);
            if (once || it == 1 || (cxm_safe && !cxf_adds(e, bk))) break;
            cxf_cpy(0, e); cxf_join(0, bk);
            it = it + 1;
        }
        cxf_cpy(0, bk);
        if (c > 0 && cxf_ever(j + 2, c)) cxf_kill(0);
        cxf_join(0, cxf_frb[f]);
        cxf_choice(0, 1);
        cxf_nfr = cxf_nfr - 1; cxf_ns = m;
        if (c > 0) { if (cxf_tp(c + 1, ';')) return c + 2; return c + 1; }
        return j;
    }
    if (cxf_tis(i, "switch") && cxf_tp(i + 1, '(') && cxf_mt[i + 1] > i) {
        c = cxf_mt[i + 1];
        cxf_expr(i + 2, c);
        if (!cxf_tp(c + 1, '{')) return cxf_stmt(c + 1, rb);
        cxf_choice(0, 0);
        f = cxf_push(2);
        if (f < 0) { cxf_ns = m; return cxf_mt[c + 1] + 1; }
        cxf_kill(0);
        j = cxf_block(c + 1);
        fall = cxf_new(); cxf_cpy(fall, 0);
        cxf_cpy(0, cxf_frb[f]);
        cxf_join(0, fall);
        if (!cxf_frdef[f]) { cxf_choice(cxf_fre[f], 1); cxf_join(0, cxf_fre[f]); }
        cxf_nfr = cxf_nfr - 1; cxf_ns = m;
        return j;
    }
    if (cxf_tis(i, "case") || (cxf_tis(i, "default") && cxf_tp(i + 1, ':'))) {
        j = i + 1;
        f = cxf_nfr - 1; while (f >= 0 && cxf_frk[f] != 2) f = f - 1;
        if (cxf_tis(i, "case"))
            while (j < rb && !(cxf_tp(j, ':') && !cxf_tp(j + 1, ':'))) { if ((cxf_tp(j, '(') || cxf_tp(j, '[')) && cxf_mt[j] > j) j = cxf_mt[j]; j = j + 1; }
        if (f >= 0) { cxf_join(0, cxf_fre[f]); if (cxf_tis(i, "default")) cxf_frdef[f] = 1; }
        return j + 1;
    }
    if (cxf_tis(i, "return")) {
        e = cxf_send(i, rb);
        cxf_expr(i + 1, e);
        cxf_kill(0);
        if (cxf_tp(e, ';')) return e + 1;
        return e;
    }
    if ((cxf_tis(i, "break") || cxf_tis(i, "continue")) && cxf_tp(i + 1, ';')) {
        f = cxf_nfr - 1;
        if (cxf_tis(i, "continue")) while (f >= 0 && cxf_frk[f] != 1) f = f - 1;
        if (f >= 0) { if (cxf_tis(i, "break")) cxf_join(cxf_frb[f], 0); else cxf_join(cxf_frc[f], 0); }
        cxf_kill(0);
        return i + 2;
    }
    if (cxf_tis(i, "goto") && cxf_tid(i + 1)) {
        a = cxf_label(i + 1);
        if (a > 0) cxf_join(a, 0);
        cxf_kill(0);
        if (cxf_tp(i + 2, ';')) return i + 3;
        return i + 2;
    }
    if (cxf_tis(i, "else")) return i + 1;
    if (cxf_tid(i) && cxf_tp(i + 1, ':') && !cxf_tp(i + 2, ':')) {
        a = cxf_label(i);
        if (a > 0) cxf_join(0, a);
        cxf_unknow(0, 0); cxf_choice(0, 0);
        return i + 2;
    }
    e = cxf_send(i, rb);
    cxf_expr(i, e);
    if (cxf_tid(i) && cxf_tp(i + 1, '(') && cxf_noret(i)) cxf_kill(0);
    if (cxf_tp(e, ';')) return e + 1;
    if (e > i) return e;
    return i + 1;
}
static int cxf_body(int lb, int rb) {
    int d; int s; int pass; int gt; int nl; int l; int ch; int last;
    while (cxf_nv > 0) { cxf_nv = cxf_nv - 1; cxf_vhead[cxf_vhash[cxf_nv]] = 0; }
    cxf_nlb = 0; gt = 0; cxf_lb = lb; cxf_rb = rb; last = 0; cxfs_clear(&cxf_owns);
    d = lb + 1;
    while (d < rb) {
        s = cxf_relarg(d);
        if (s >= 0 && cxf_local(s, lb, rb)) cxf_var(s, 1);
        if (cxf_relmask(d)) { l = 0; while (l < 31) { s = cxf_relparam(d, l); if (s >= 0 && cxf_local(s, lb, rb)) cxf_var(s, 1); l = l + 1; } }
        if (cxf_tis(d, "realloc") && cxf_tp(d + 1, '(') && cxf_mt[d + 1] > d && cxf_nth(d + 1, 0, &l, &ch) && (s = cxf_plainarg(l, ch)) >= 0 && cxf_local(s, lb, rb)) cxf_var(s, 1);
        if (cxf_tis(d, "goto")) gt = 1;
        d = d + 1;
    }
    l = 0; /* a copy of a released name shares its block (item 5) */
    while (cxf_nv && l < 2) {
        d = lb + 1;
        while (d < rb) {
            if (cxf_tid(d) && cxf_tp(d + 1, '=') && !cxf_tp(d + 2, '=') && cxf_tid(s = cxf_rhs(d + 2, &ch)) && !cxf_tp(s + 1, '(') && !cxf_tp(s + 1, '[') && !cxf_tp(s + 1, '.') && !(cxf_tp(s + 1, '-') && cxf_tp(s + 2, '>'))
                && (cxf_var(d, 0) >= 0) != (cxf_var(s, 0) >= 0) && cxf_local(d, lb, rb) && cxf_local(s, lb, rb) && cxf_isptr(d, lb, rb)) { cxf_var(d, 1); cxf_var(s, 1); }
            d = d + 1;
        }
        l = l + 1;
    }
    if (!cxf_nv) return 0;
    pass = 0;
    while (1) {
        nl = cxf_nlb; l = 1;
        while (l <= nl) { d = 0; while (d < cxf_w) { CXF_GAT(cxf_gs, l, d) = CXF_AT(cxf_st, l, d); d = d + 1; } cxf_gd[l] = cxf_dd[l]; l = l + 1; }
        d = 0; while (d < cxf_w) { CXF_AT(cxf_st, 0, d) = 0; CXF_AT(cxf_fl, 0, d) = 0; CXF_AT(cxf_pf, 0, d) = 0; CXF_AT(cxf_gt, 0, d) = 0; cxf_vd[d] = 0; CXF_AT(cxf_al, 0, d) = 0 - 1; cxf_rl[d] = 0; d = d + 1; }
        cxf_et[0][0] = 0; cxf_et[0][1] = 0; cxf_quiet = gt && !cxm_safe && !last;
        cxf_dd[0] = 0; cxf_nfr = 0; cxf_depth = 0; cxf_ns = CXF_L + 1; cxf_nsh = 0;
        cxf_block(lb);
        pass = pass + 1;
        if (!gt || cxf_hit || cxf_over || last) break;
        ch = cxf_nlb != nl; l = 1;
        while (l <= nl && !ch) { d = 0; while (d < cxf_w) { if (CXF_GAT(cxf_gs, l, d) != CXF_AT(cxf_st, l, d)) ch = 1; d = d + 1; } if (cxf_gd[l] != cxf_dd[l]) ch = 1; l = l + 1; }
        if (!ch && cxm_safe) break;
        if (!ch) { last = 1; continue; }
        if (pass >= CXF_GP) { cxf_ov(5); break; }
    }
    return 0;
}
static int cxf_isuns(int nm) { int k; k = 0; while (k < cxm_nuns) { if (cxm_eqn(cxm_src + cxf_o[nm], cxf_n[nm], cxm_uns[k])) return 1; k = k + 1; } return 0; }
/* OWN-E1 of a safe unit (plans/v0.0.78.md item 5, prd_cx.md 11.7 the first message): a non-static function that
   is neither named by `#pragma unisa owns` nor exempt by `unisa unsafe`, and whose `return` hands out an owned
   block, is refused.  Name rule, flow insensitive: the owned names of a body are the identifiers assigned (or
   initialised) as a whole from a call of an allocator (the alloc and realloc names of tools/cx-own.cx), one
   parenthesised cast allowed; an escape is `return` [cast] followed by such a name alone, `(name)`, or an
   allocator call.  Known limits (no refusal): a copy into another local (q = p; return q), a block returned
   inside a larger expression or through a field, a helper that allocates for the caller.  The owned names of a
   function have no fixed number (cxf_oo, cxf_on grow with them). */
static int *cxf_oo, *cxf_on, cxf_ocap;
static int cxf_isalloc(int i) { return cxf_tid(i) && cxf_tp(i + 1, '(') && cxf_allocname(cxm_src + cxf_o[i], cxf_n[i]); }
/* token j, past an optional cast `( ... )` followed by an identifier or `(`; `(name)` alone is not a cast */
static int cxf_skcast(int j) {
    if (cxf_tp(j, '(') && cxf_mt[j] > j && (cxf_tid(cxf_mt[j] + 1) || cxf_tp(cxf_mt[j] + 1, '(')) && !(cxf_tid(j + 1) && cxf_mt[j] == j + 2 && !cxf_tid(j + 3)))
        return cxf_mt[j] + 1;
    return j;
}
static int cxf_e1same(int a, int b, int n) { int i; i = 0; while (i < n) { if (cxm_src[a + i] != cxm_src[b + i]) return 0; i = i + 1; } return 1; }
static int cxf_e1attr(int i) { return cxf_tis(i, "__attribute__") || cxf_tis(i, "__asm__") || cxf_tis(i, "__asm") || cxf_tis(i, "asm"); }
/* the ) of the parameter list before a body whose last token is e: trailing __attribute__((...)) and __asm__(...) are
   skipped; -1 when something was skipped and no parameter list with a name is left (refused by name, not misnamed) */
static int cxf_e1tail(int e) {
    int s; s = 0;
    while (cxf_tp(e, ')') && cxf_mt[e] > 0 && cxf_e1attr(cxf_mt[e] - 1)) { e = cxf_mt[e] - 2; s = 1; }
    if (s && !(cxf_tp(e, ')') && cxf_mt[e] > 0 && cxf_tid(cxf_mt[e] - 1))) return -1;
    return e;
}
/* *NAME = ALLOC writes through NAME (an output parameter), it does not make NAME an owned name */
static int cxf_e1deref(int j) {
    return cxf_tp(j - 1, '*') && (j < 2 || cxf_tp(j - 2, ';') || cxf_tp(j - 2, '{') || cxf_tp(j - 2, '}') || cxf_tp(j - 2, ')') || cxf_tis(j - 2, "else"));
}
/* the function of N bytes at NM is static by an earlier declaration */
static int cxf_declstatic(int nm) {
    int j; int d;
    j = 0; d = 0;
    while (j < nm) {
        if (cxf_tis(j, "static")) d = 1;
        if (cxf_tp(j, ';') || cxf_tp(j, '{')) d = 0;
        if (d && cxf_tid(j) && cxf_tp(j + 1, '(') && cxf_samet(j, nm)) return 1;
        j = cxf_tp(j, '{') && cxf_mt[j] > j ? cxf_mt[j] + 1 : j + 1;
    }
    return 0;
}
/* the function body with its { at token K has an #if in it, or is no item of the unit; after the preprocessor none has */
static int cxf_cond(int k) {
    static int at; /* the bodies come in order */
    if (cxf_lines) return 0;
    if (at >= cxm_nitem || cxm_ib[at] > cxf_o[k]) at = 0;
    while (at < cxm_nitem && cxm_ibody[at] < cxf_o[k]) at = at + 1;
    return at >= cxm_nitem || cxm_ibody[at] != cxf_o[k] || cxm_icond[at];
}
static int cxf_e1(int u) {
    int k; int d; int nm; int rb; int b; int j; int st; int no; int ov; int x; int y; int hl; int r; int e;
    d = 0; k = 0;
    while (k < cxf_nt) {
        if (cxf_tp(k, '{')) {
            e = cxf_e1tail(k - 1);
            if (d == 0 && e < 0 && cxf_mt[k] > k && cxm_safe) {
                cxm_start(u, cxf_ln[k]); cxm_m("unisa safe: cannot name the function before this body for the owns check"); return cxm_fail();
            }
            if (d == 0 && cxf_tp(e, ')') && cxf_mt[e] > 0 && cxf_tid(cxf_mt[e] - 1) && cxf_mt[k] > k) {
                nm = cxf_mt[e] - 1; rb = cxf_mt[k];
                st = 0; b = nm - 1;
                while (b >= 0 && !cxf_tp(b, ';') && !cxf_tp(b, '}') && !cxf_tp(b, '{')) { if (cxf_tis(b, "static")) st = 1; b = b - 1; }
                r = 0; while (r < cxm_nown) { if (cxm_eqn(cxm_src + cxf_o[nm], cxf_n[nm], cxm_own[r])) st = 1; r = r + 1; }
                if (cxf_isuns(nm) || (!st && !cxm_safe && cxf_cond(k))) st = 1;
                no = 0; ov = 0; hl = 0;
                j = k + 1;
                while (!st && j < rb) {
                    if (cxf_tid(j) && cxf_tp(j + 1, '=') && !cxf_tp(j + 2, '=') && !cxf_tp(j - 1, '.') && !cxf_tp(j - 1, '>') && !cxf_e1deref(j)
                        && cxf_isalloc(cxf_skcast(j + 2))) {
                        y = 0; x = 0; while (x < no) { if (cxf_on[x] == cxf_n[j] && cxf_e1same(cxf_oo[x], cxf_o[j], cxf_on[x])) y = 1; x = x + 1; }
                        if (!y) {
                            if (no == cxf_ocap) {
                                int cap = cxf_ocap ? cxf_ocap * 2 : 16;
                                int *po = (int *)realloc(cxf_oo, (size_t)cap * sizeof(int));
                                if (po) cxf_oo = po;
                                int *pn = po ? (int *)realloc(cxf_on, (size_t)cap * sizeof(int)) : 0;
                                if (pn) { cxf_on = pn; cxf_ocap = cap; }
                            }
                            if (no == cxf_ocap) ov = 1; else { cxf_oo[no] = cxf_o[j]; cxf_on[no] = cxf_n[j]; no = no + 1; }
                        }
                    }
                    j = j + 1;
                }
                if (ov && cxm_safe) { cxm_start(u, cxf_ln[nm]); cxm_m("unisa safe: out of memory for the owned names for the owns check in "); cxm_mn(cxm_src + cxf_o[nm], cxf_n[nm]); return cxm_fail(); }
                j = k + 1;
                while (!st && j < rb && !hl) {
                    if (cxf_tis(j, "return")) {
                        x = cxf_skcast(j + 1);
                        if (cxf_tp(x, '(') && cxf_tid(x + 1) && cxf_mt[x] == x + 2 && cxf_tp(x + 3, ';')) x = x + 1;
                        if (cxf_isalloc(x)) hl = cxf_ln[j];
                        else if (cxf_tid(x) && (cxf_tp(x + 1, ';') || (cxf_tp(x + 1, ')') && cxf_tp(x + 2, ';')))) {
                            y = 0; while (y < no) { if (cxf_on[y] == cxf_n[x] && cxf_e1same(cxf_oo[y], cxf_o[x], cxf_on[y])) hl = cxf_ln[j]; y = y + 1; }
                        }
                    }
                    j = j + 1;
                }
                if (hl && (cxm_safe || !cxf_declstatic(nm))) {
                    cxm_start(u, hl); cxm_m(cxm_safe ? "function " : "note: function "); cxm_mn(cxm_src + cxf_o[nm], cxf_n[nm]);
                    cxm_m(" returns an owned block; declare it with #pragma cx owns "); cxm_mn(cxm_src + cxf_o[nm], cxf_n[nm]);
                    if (cxm_safe) return cxm_fail();
                    cxf_warn();
                }
                k = rb + 1; continue;
            }
            d = d + 1;
        } else if (cxf_tp(k, '}') && d > 0) d = d - 1;
        k = k + 1;
    }
    return 0;
}
static void (*cxf_walked)(int, int); /* a build: gets the first and the last line of each function that was read whole */
static int cxf_said;
static int cxf_refuse; /* a safe file read after the preprocessor: what is proved is refused */
/* the body LB..RB hands a local to a release */
static int cxf_releases(int lb, int rb) { int k = lb; while (k < rb) { int s = cxf_relarg(k); if (s >= 0 && cxf_local(s, lb, rb)) return 1; k = k + 1; } return 0; }
static int cxf_say(int u) {
    cxf_said = cxf_said + 1;
    cxm_start(u, cxf_hl); cxm_m(cxm_safe || cxf_refuse ? "unisa safe: " : "warning: ");
    cxm_m(cxf_hit == 2 ? "double free of " : "use after free of ");
    cxm_mn(cxm_src + cxf_vo[cxf_hv], cxf_vl[cxf_hv]); cxm_m(" in "); cxm_mn(cxm_src + cxf_fo, cxf_fn);
    return 0;
}
static int cxf_weakword(char *p, int n) { return cxm_eqn(p, n, "weak") || cxm_eqn(p, n, "__weak__"); }
/* the word P[0..N) is weak, or a macro of this file that gives it: 1; another macro of this file: 2; else 0 */
static int cxf_weakens(char *p, int n, int depth) {
    int k = 0, mine = 0;
    if (cxf_weakword(p, n)) return 1;
    while (depth < 8 && k < cxm_nmac) {
        if (cxm_macb[k] >= 0 && cxm_eqn(p, n, cxm_mac[k])) {
            int j = cxm_macb[k], e = k + 1 < cxm_nmac ? cxm_macb[k + 1] : cxm_nmact;
            mine = 2;
            while (j < e) {
                int b = j;
                while (j < e && cxm_idch(cxm_mact[j] & 255)) j = j + 1;
                if (j > b && cxf_weakens(cxm_mact + b, j - b, depth + 1) == 1) return 1;
                if (j == b) j = j + 1;
            }
        }
        k = k + 1;
    }
    return mine;
}
/* a word that stands beside the type in a declaration */
static int cxf_spec(int i) {
    return cxf_tis(i, "extern") || cxf_tis(i, "inline") || cxf_tis(i, "__inline") || cxf_tis(i, "__inline__") || cxf_tis(i, "_Noreturn") ||
           cxf_tis(i, "const") || cxf_tis(i, "volatile") || cxf_tis(i, "register") || cxf_tis(i, "__extension__");
}
static int cxf_basic(int i) {
    return cxf_tis(i, "void") || cxf_tis(i, "int") || cxf_tis(i, "char") || cxf_tis(i, "long") || cxf_tis(i, "short") || cxf_tis(i, "unsigned") ||
           cxf_tis(i, "signed") || cxf_tis(i, "float") || cxf_tis(i, "double") || cxf_tis(i, "_Bool");
}
/* The declaration [A..E) of the function at the token AT makes it weak, or may: this scan sees no macros of other files, and a word that is
   neither the type nor known here can be one. */
static int cxf_weakdecl(int a, int e, int at) {
    int j = a, basic = 0, words = 0;
    while (j < e) { if (cxf_tid(j) && cxf_weakens(cxm_src + cxf_o[j], cxf_n[j], 0) == 1) return 1; j = j + 1; }
    j = a;
    while (j < e) {
        if (cxf_tis(j, "static") && j < at) return 0;
        if (j == at) { if (words + basic > 1) return 1; words = 1; basic = 1; } /* behind the parameters no type is left */
        else if (j > at && cxf_tp(j, ',')) break;
        else if (cxf_tis(j, "struct") || cxf_tis(j, "union") || cxf_tis(j, "enum")) { basic = 1; j = j + 1; }
        else if (cxf_basic(j)) basic = 1;
        else if (cxf_tid(j) && !cxf_spec(j) && !cxf_e1attr(j) && !cxf_weakens(cxm_src + cxf_o[j], cxf_n[j], 0)) words = words + 1;
        if (cxf_tp(j + 1, '(')) j = cxf_mt[j + 1];
        j = j + 1;
    }
    return words > 1;
}
/* the program may have another body for the function NAME: one of its declarations outside of the functions makes it weak */
static int cxf_weak(int name) {
    int a = 0, k = 0, at = -1;
    while (k < cxf_nt) {
        if (cxf_k[k] == 1) { if (cxf_samet(k, name) && cxf_tp(k + 1, '(')) at = k; k = k + 1; continue; }
        if (cxf_tp(k, '(') || cxf_tp(k, '[')) { k = cxf_mt[k] + 1; continue; }
        if (cxf_tp(k, ';')) { if (at >= 0 && cxf_weakdecl(a, k, at)) return 1; a = k + 1; at = -1; }
        else if (cxf_tp(k, '{')) {
            if (at >= 0 && cxf_weakdecl(a, k, at)) return 1;
            int body = cxf_tp(k - 1, ')');
            k = cxf_mt[k];
            if (body) { a = k + 1; at = -1; }
        }
        k = k + 1;
    }
    return 0;
}
/* the parameters of the function NM with the body LB..RB that it releases on every path (see cxf_sfo) */
static int cxf_pmask(int nm, int lb, int rb) {
    int mask = 0, n = 0, a, e, p, j, d, pd, done, q, s;
    while (n < 31 && cxf_nth(nm + 1, n, &a, &e)) {
        p = e; done = 0;
        j = a; while (j < e && !cxf_tp(j, '*')) j = j + 1;
        if (cxf_tid(p) && p > a && j < e) {
            d = 0; pd = 0; j = lb + 1;
            while (j < rb && !done) {
                if (cxf_tis(j, "return") || cxf_tis(j, "goto") || (cxf_samet(j, p) && cxf_writes(j))) break;
                if (!d && !pd && (j == lb + 1 || cxf_tp(j - 1, ';') || cxf_tp(j - 1, '}'))) {
                    s = cxf_relarg(j);
                    if (s >= 0 && cxf_samet(s, p)) done = 1;
                    q = 0; while (q < 31 && !done) { s = cxf_relparam(j, q); if (s >= 0 && cxf_samet(s, p)) done = 1; q = q + 1; }
                }
                if (cxf_tp(j, '{')) d = d + 1; else if (cxf_tp(j, '}')) d = d - 1;
                else if (cxf_tp(j, '(')) pd = pd + 1; else if (cxf_tp(j, ')')) pd = pd - 1;
                j = j + 1;
            }
        }
        if (done) mask = mask | (1 << n);
        n = n + 1;
    }
    return mask;
}
/* the safe unit u: every unsafe NAME is a function of the unit, then each other function body is walked */
static int cxf_unit(int u) {
    int k; int d; int round; int nm; int rb; int s; int j; int ok;
    cxf_u = u;
    k = cxf_lex();
    if (k && !cxm_safe) return 0;
    if (k) { cxm_start(u, 1); cxm_m(k == 2 ? "out of memory for the flow check" : "unisa safe: brackets unbalanced or nested deeper than 4096 for the flow check in unit"); return cxm_fail(); }
    cxf_nnr = 0; cxf_nsf = 0; round = 0;
    while (round < 3) {
        d = 0; k = 0;
        while (k < cxf_nt) {
            if (cxf_tp(k, '{')) {
                if (d == 0 && cxf_tp(k - 1, ')') && cxf_mt[k - 1] > 0 && cxf_tid(cxf_mt[k - 1] - 1) && cxf_mt[k] > k) {
                    nm = cxf_mt[k - 1] - 1; rb = cxf_mt[k]; s = cxf_last(k, rb);
                    if (s >= 0 && cxf_tid(s) && cxf_tp(s + 1, '(') && cxf_noret(s) && !cxf_locnr(nm) && !cxf_weak(nm)) { if (cxf_nnr >= CXF_NR) { if (!cxm_safe) return 0; cxf_ov(7); return 1; }
                        cxf_nro[cxf_nnr] = cxf_o[nm]; cxf_nrn[cxf_nnr] = cxf_n[nm]; cxf_nnr = cxf_nnr + 1;
                    }
                    j = cxf_pmask(nm, k, rb); if (j && cxf_weak(nm)) j = 0;
                    if (j) { s = 0; while (s < cxf_nsf && !cxf_same(nm, cxf_sfo[s], cxf_sfn[s])) s = s + 1;
                        if (s < CXF_NR) { cxf_sfo[s] = cxf_o[nm]; cxf_sfn[s] = cxf_n[nm]; cxf_sfm[s] = j; if (s == cxf_nsf) cxf_nsf = cxf_nsf + 1; }
                    }
                    k = rb + 1; continue;
                }
                d = d + 1;
            } else if (cxf_tp(k, '}') && d > 0) d = d - 1;
            k = k + 1;
        }
        round = round + 1;
    }
    j = 0;
    while (cxm_safe && j < cxm_nuns) {
        ok = 0; d = 0; k = 0;
        while (k < cxf_nt && !ok) {
            if (cxf_tp(k, '{') && d == 0 && cxf_tp(k - 1, ')') && cxf_mt[k - 1] > 0 && cxf_tid(cxf_mt[k - 1] - 1) && cxf_mt[k] > k) {
                if (cxm_eqn(cxm_src + cxf_o[cxf_mt[k - 1] - 1], cxf_n[cxf_mt[k - 1] - 1], cxm_uns[j])) ok = 1;
                k = cxf_mt[k] + 1; continue;
            }
            if (cxf_tp(k, '{')) d = d + 1; else if (cxf_tp(k, '}') && d > 0) d = d - 1;
            k = k + 1;
        }
        if (!ok) { cxm_start(u, cxm_unsl[j]); cxm_m("unisa unsafe "); cxm_m(cxm_uns[j]); cxm_m(": no function "); cxm_m(cxm_uns[j]); cxm_m(" in this unit"); return cxm_fail(); }
        j = j + 1;
    }
    cxf_hit = 0; cxf_over = 0; d = 0; k = 0;
    while (k < cxf_nt && !cxf_hit) {
        if (cxf_tp(k, '{')) {
            if (d == 0 && cxf_tp(k - 1, ')') && cxf_mt[k - 1] > 0 && cxf_tid(cxf_mt[k - 1] - 1) && cxf_mt[k] > k) {
                nm = cxf_mt[k - 1] - 1; rb = cxf_mt[k];
                cxf_fo = cxf_o[nm]; cxf_fn = cxf_n[nm];
                if (!cxf_isuns(nm) && (cxm_safe || !cxf_cond(k))) cxf_body(k, rb);
                if (!cxm_safe) {
                    if (cxf_walked && !cxf_over && (!cxf_cond(k) || !cxf_releases(k, rb))) cxf_walked(cxf_ln[nm], cxf_ln[rb]);
                    if (cxf_hit && !cxf_over) { cxf_say(u); cxf_warn(); }
                    cxf_hit = 0; cxf_over = 0; k = rb + 1; continue;
                }
                if (cxf_over == 1 && !cxf_hit) { cxm_start(u, cxf_ln[nm]); cxm_m("unisa safe: "); cxm_mn(cxm_src + cxf_fo, cxf_fn); cxm_m(" is too deep for the flow check"); return cxm_fail(); }
                if (cxf_over && !cxf_hit) {
                    cxm_start(u, cxf_ln[nm]); cxm_m("unisa safe: ");
                    if (cxf_over == 2) cxm_m("out of memory for the released names");
                    else if (cxf_over == 3) cxm_m("more than 32 goto labels");
                    else if (cxf_over == 4) cxm_m("loops or switches nested deeper than 64");
                    else if (cxf_over == 5) cxm_m("goto labels not stable after 64 walks");
                    else cxm_m("out of memory for the shadowing declarations");
                    cxm_m(" for the flow check in "); cxm_mn(cxm_src + cxf_fo, cxf_fn);
                    return cxm_fail();
                }
                k = rb + 1; continue;
            }
            d = d + 1;
        } else if (cxf_tp(k, '}') && d > 0) d = d - 1;
        k = k + 1;
    }
    /* a function that hands out a block and does not say so has no fault: without the pragma only --unproven names it */
    if (!cxf_hit) return cxm_safe || (cxm_list && u < cxm_rootn) ? cxf_e1(u) : 0;
    cxf_say(u);
    return cxm_fail();
}
/* The #if levels around the line that a mode 0 scan reads (plans/pragma-use-in-if.md).  `#pragma cx use` under them counts where
   they hold for the target of the build, so they may only ask what the scan and the preprocessor answer alike. */
enum { CXM_CONDS = 64 };
static struct { int on, taken, line; char why[CXM_WHYW]; } cxm_conds[CXM_CONDS]; /* why: the token that has no place in it */
static char *cxm_cwhy;
static int cxm_cmoved; /* the unit defines or undefines a macro of the target */
int (*cxm_target_macro)(const char *name, int n); /* the driver: 1 or 0, -1 for a name that is no macro of the target */

#ifdef CXM_DRIVER_MODULE
void cxm_bind_host(int (*identity)(const char *, long long *), int (*error_number)(void),
                   int (*link_probe)(const char *), int (*macro)(const char *, int)) {
    cxm_path_identity = identity;
    cxm_stat_errno = error_number;
    cxm_link_probe = link_probe;
    cxm_target_macro = macro;
}

void cxm_bind_cache(int (*get)(const char *, const char *, const char *, int, const char *, int, char *, char **),
                    void (*put)(const char *, const char *, int)) {
    cxm_rec_get = get;
    cxm_rec_put = put;
}

void cxm_bind_check(int (*packaged)(const char *), int list) {
    cxm_packaged = packaged;
    cxm_list = list;
}

int cxm_check_count(void) { return cxm_unproven; }
int cxm_split_types(void) { return cxm_nsplit; }
int cxm_type_aliases(void) { return cxm_ntalias; }
int cxm_qualifiers(void) { return cxm_nqual; }
#endif

static int cxm_cskip(char *s, int i, int e) { while (i < e && (s[i] & 255) <= 32) i = i + 1; return i; }
/* no value: the token at *i stands where it may not; the rest of the line is not read */
static int cxm_cbad(char *s, int *i, int e) {
    int b = cxm_cskip(s, *i, e), k = b;
    while (k < e && cxm_idch(s[k] & 255)) k = k + 1;
    if (!cxm_cwhy[0]) { if (b == e) cxm_cpy(cxm_cwhy, "no value", CXM_WHYW); else cxm_cpyn(cxm_cwhy, s + b, k > b ? k - b : 1, CXM_WHYW); }
    *i = e;
    return 0;
}
static int cxm_cname(char *s, int *i, int e) {
    int b, k = cxm_id(s, *i, e, &b), v = -1;
    if (k > b && cxm_target_macro && !cxm_cmoved) v = cxm_target_macro(s + b, k - b);
    if (v < 0) return cxm_cbad(s, i, e);
    *i = k;
    return v;
}
static int cxm_cexpr(char *s, int *i, int e, int deep);
static int cxm_cunary(char *s, int *i, int e, int deep) {
    int no = 0, v, b, k, group;
    while ((*i = cxm_cskip(s, *i, e)) < e && s[*i] == '!') { no = !no; *i = *i + 1; }
    k = cxm_word(s, *i, e, &b);
    group = *i < e && s[*i] == '(' && deep < 64;
    if (group) { *i = *i + 1; v = cxm_cexpr(s, i, e, deep + 1); }
    else {
        b = k = *i; while (k < e && cxm_idch(s[k] & 255)) k = k + 1;
        if (cxm_eqn(s + b, k - b, "0") || cxm_eqn(s + b, k - b, "1")) { *i = k; v = s[b] == '1'; }
        else if (cxm_eqn(s + b, k - b, "defined")) {
            *i = cxm_cskip(s, k, e);
            group = *i < e && s[*i] == '(';
            *i = *i + group;
            v = cxm_cname(s, i, e);
        } else return cxm_cbad(s, i, e);
    }
    if (group && !cxm_cwhy[0]) {
        *i = cxm_cskip(s, *i, e);
        if (*i == e || s[*i] != ')') return cxm_cbad(s, i, e);
        *i = *i + 1;
    }
    return v ^ no;
}
/* A || B && C ... of unary parts: every part is read, also where the value is known without it */
static int cxm_cexpr(char *s, int *i, int e, int deep) {
    int any = 0, all = 1;
    while (1) {
        all = cxm_cunary(s, i, e, deep) & all;
        *i = cxm_cskip(s, *i, e);
        if (*i + 1 < e && s[*i] == '&' && s[*i + 1] == '&') { *i = *i + 2; continue; }
        any = any | all; all = 1;
        if (!(*i + 1 < e && s[*i] == '|' && s[*i + 1] == '|')) return any;
        *i = *i + 2;
    }
}
/* the directive s[a, b) of line LINE under COND levels; its operands end at E */
static void cxm_cond(char *s, int a, int b, int e, int line, int cond) {
    int name = cxm_eqn(s + a, b - a, "ifdef") ? 1 : cxm_eqn(s + a, b - a, "ifndef") ? 2 : 0, i = b, v, k;
    if (cxm_eqn(s + a, b - a, "define") || cxm_eqn(s + a, b - a, "undef")) {
        k = cxm_id(s, b, e, &i);
        if (k > i && cxm_target_macro && cxm_target_macro(s + i, k - i) >= 0) cxm_cmoved = 1;
        return;
    }
    if (name || cxm_eqn(s + a, b - a, "if")) {
        if (cond >= CXM_CONDS) return;
        cxm_conds[cond].taken = 0; cxm_conds[cond].why[0] = 0;
        cond = cond + 1;
    } else if (cond < 1 || cond > CXM_CONDS) return;
    k = cond - 1;
    if (cxm_eqn(s + a, b - a, "else")) { cxm_conds[k].on = !cxm_conds[k].taken; cxm_conds[k].taken = 1; return; }
    if ((!name && !cxm_eqn(s + a, b - a, "if") && !cxm_eqn(s + a, b - a, "elif")) || cxm_conds[k].why[0]) return;
    cxm_cwhy = cxm_conds[k].why; cxm_conds[k].line = line;
    v = name ? cxm_cname(s, &i, e) ^ (name == 2) : cxm_cexpr(s, &i, e, 0);
    if (!cxm_cwhy[0] && cxm_cskip(s, i, e) < e) cxm_cbad(s, &i, e);
    cxm_conds[k].on = v && !cxm_conds[k].taken;
    cxm_conds[k].taken = cxm_conds[k].taken | v;
}
/* 1 when the directive s[a, b) opens a group whose own condition is the constant 0, so that no target compiles it.  0 for any
   other group: a condition with a name in it says nothing here.  -1: no group. */
static int cxm_deadgroup(char *s, int a, int b, int e) {
    static char why[CXM_WHYW];
    int (*ask)(const char *, int) = cxm_target_macro;
    int i = b, v;
    if (cxm_eqn(s + a, b - a, "else") || cxm_eqn(s + a, b - a, "ifdef") || cxm_eqn(s + a, b - a, "ifndef")) return 0;
    if (!cxm_eqn(s + a, b - a, "if") && !cxm_eqn(s + a, b - a, "elif")) return -1;
    why[0] = 0; cxm_cwhy = why; cxm_target_macro = 0;
    v = cxm_cexpr(s, &i, e, 0);
    cxm_target_macro = ask;
    return !why[0] && cxm_cskip(s, i, e) == e && !v;
}
/* `#pragma cx use` under COND levels: 1 it counts, 0 the target leaves it out, -1 refused (the same for every target) */
static int cxm_cond_use(int u, int line, int cond) {
    int k = 0, on = 1;
    if (cond > CXM_CONDS) { cxm_start(u, line); cxm_m("#pragma cx use under more than 64 levels of #if"); cxm_fail(); return -1; }
    while (k < cond) {
        if (cxm_conds[k].why[0]) {
            cxm_start(u, line); cxm_m("CXM-use-cond-non-target: #pragma cx use stands under the condition of line "); cxm_md(cxm_conds[k].line);
            cxm_m(", which has "); cxm_m(cxm_conds[k].why);
            cxm_m("; there it takes only 0, 1, !, &&, ||, ( ) and defined(M), where M is __linux__, __APPLE__, _WIN32, __x86_64__, __aarch64__ or __cx__ and neither the program nor -D or -U changes it");
            cxm_fail();
            return -1;
        }
        on = on & cxm_conds[k].on;
        k = k + 1;
    }
    return on;
}
/* the directive at s[i] ('#' at the start of a line), ending at the first newline not after a splice.  mode 0 handles
   `#pragma unisa`; every mode reads `#pragma unisa export` (the list belongs to the scan), tracks #if nesting
   (*cond) and records #define names.  The line is blanked after.  *dead: the level of the group under a constant 0, or 0. */
int cxm_directive(int u, int mode, int i, int line, int *cond, int seen, int *endp, int *dead) {
    char *s; int e; int a; int b; int wb; int we; int k;
    s = cxm_src; e = i;
    while (e < cxm_nsrc && !(s[e] == '\n' && (e == 0 || s[e - 1] != 1))) e = e + 1;
    *endp = e;
    b = cxm_id(s, i + 1, e, &a);
    if (mode == 0) cxm_cond(s, a, b, e, line, *cond);
    int group = cxm_deadgroup(s, a, b, e);
    if (cxm_eqn(s + a, b - a, "if") || cxm_eqn(s + a, b - a, "ifdef") || cxm_eqn(s + a, b - a, "ifndef")) *cond = *cond + 1;
    if (cxm_eqn(s + a, b - a, "endif") && *cond > 0) *cond = *cond - 1;
    if (*cond < *dead) *dead = 0;
    else if (group >= 0 && (!*dead || *cond == *dead)) *dead = group * *cond;
    if (cxm_eqn(s + a, b - a, "define")) {
        we = cxm_id(s, b, e, &wb);
        if (we > wb) { if (cxm_nmac >= cxm_maccap && cxm_grow_macros(u, line)) return 1; if (!(cxm_mac[cxm_nmac] = cxm_keepn(s + wb, we - wb))) { cxm_start(u, line); cxm_m("out of memory keeping a macro name"); return cxm_fail(); } cxm_macb[cxm_nmac] = -1; cxm_macbad[cxm_nmac] = *cond > 0; cxm_nmac = cxm_nmac + 1;
            if (cxm_mackeep(u, line, s, wb, e)) return 1; }
        if ((mode == 0 || (mode == 2 && u >= 0)) && cxf_define(u, line, s, b, e)) return 1;
    }
    if ((mode == 0 || (mode == 2 && u >= 0)) && !*dead && (cxm_eqn(s + a, b - a, "define") || cxm_eqn(s + a, b - a, "undef")) && cxf_macro(u, line, s, b, e, *cond > 0, s[a] == 'u')) return 1;
    if (mode == 2) return 0; /* Physical definition lookup, without module side effects. */
    if (cxm_modseen && cxm_eqn(s + a, b - a, "undef")) {
        we = cxm_id(s, b, e, &wb);
        k = 0; while (k < cxm_nmac) { if (cxm_eqn(s + wb, we - wb, cxm_mac[k])) cxm_macbad[k] = cxm_macbad[k] | (*cond > 0 ? 1 : 2); k = k + 1; }
    }
    if (cxm_eqn(s + a, b - a, "pragma")) {
        we = cxm_id(s, b, e, &wb);
        int legacy = cxm_eqn(s + wb, we - wb, "unisa");
        int vendor = (legacy || cxm_eqn(s + wb, we - wb, "cx")) && (we >= e || (s[we] & 255) <= 32);
        /* Plan mode scans each unit before its export pass. Interface mode only scans exports. */
        if (legacy && vendor && (mode == 0 || !cxm_on)) {
            cxm_warn_old(u, line);
        }
        if (vendor && mode != 0) {
            b = cxm_word(s, we, e, &a);
            if (cxm_eqn(s + a, b - a, "module")) cxm_modseen = 1;
            if (cxm_eqn(s + a, b - a, "export")) {
                if (seen) { cxm_start(u, line); cxm_m("unisa pragma after first declaration"); return cxm_fail(); }
                if (*cond > 0) { cxm_start(u, line); cxm_m("unisa pragma inside conditional"); return cxm_fail(); }
                if (cxm_exportline(u, line, b, e)) return 1;
            }
        }
        if (vendor && mode == 0) {
            if (seen) { cxm_start(u, line); cxm_m("unisa pragma after first declaration"); return cxm_fail(); }
            b = cxm_word(s, we, e, &a);
            int taken = 1;
            if (*cond > 0 && cxm_eqn(s + a, b - a, "use")) { taken = cxm_cond_use(u, line, *cond); if (taken < 0) return 1; }
            else if (*cond > 0) { cxm_start(u, line); cxm_m("unisa pragma inside conditional"); return cxm_fail(); }
            if (cxm_eqn(s + a, b - a, "use") || cxm_eqn(s + a, b - a, "module")) {
                we = cxm_word(s, b, e, &wb);
                if (we == wb) { cxm_start(u, line); cxm_m("unisa "); cxm_mn(s + a, b - a); cxm_m(" takes a module name"); return cxm_fail(); }
                if (s[a] == 'u') {
                    /* NAME [::sym] [as alias] */
                    char *w = s + wb; int wn = we - wb; int nl = wn; int sb = 0; int sl = 0; int ab = 0; int al = 0; int q;
                    k = 0; while (k < wn && w[k] != ':') k = k + 1;
                    if (k < wn && w[k + 1] == ':') {
                        nl = k;
                        sb = k + 2; k = k + 2; sl = 0;
                        while (k < wn && cxm_idch(w[k] & 255)) { sl = sl + 1; k = k + 1; }
                        if (sl == 0 || k < wn) { cxm_start(u, line); cxm_m("bad symbol name \""); cxm_mn(w + sb, wn - sb); cxm_m("\""); return cxm_fail(); }
                        q = cxm_word(s, we, e, &i);
                        if (q > i && cxm_eqn(s + i, q - i, "as")) {
                            q = cxm_word(s, q, e, &ab);
                            if (q > ab) {
                                al = q - ab;
                                if (cxm_word(s, q, e, &i) > i) {
                                    cxm_start(u, line); cxm_m("CXM-pragma-use-trailing: #pragma cx use has unexpected trailing tokens"); return cxm_fail();
                                }
                            } else {
                                cxm_start(u, line); cxm_m("CXM-pragma-use-trailing: #pragma cx use 'as' missing alias"); return cxm_fail();
                            }
                        } else if (q > i) {
                            cxm_start(u, line); cxm_m("CXM-pragma-use-trailing: #pragma cx use has unexpected trailing tokens"); return cxm_fail();
                        }
                    } else if ((q = cxm_word(s, we, e, &i)) > i && cxm_eqn(s + i, q - i, "as") && cxm_word(s, q, e, &ab) > ab) {
                        q = cxm_word(s, q, e, &ab); al = q - ab;       /* NAME as alias */
                        if (cxm_word(s, q, e, &i) > i) {
                            cxm_start(u, line); cxm_m("CXM-pragma-use-trailing: #pragma cx use has unexpected trailing tokens"); return cxm_fail();
                        }
                    } else if (q > i) {
                        cxm_start(u, line); cxm_m("CXM-pragma-use-trailing: #pragma cx use has unexpected trailing tokens"); return cxm_fail();
                    }
                    if (taken && cxm_adduse(u, w, nl, line, w + sb, sl, (al ? s + ab : 0), al)) return 1;
                    if (taken) { cxm_rec_tag('U'); cxm_rec_int(line); cxm_rec_str(w, nl); cxm_rec_str(w + sb, sl); cxm_rec_str(s + ab, al); }
                }
                else {
                    if (!cxm_eqn(s + wb, we - wb, cxm_stem[u])) {
                        cxm_start(u, line); cxm_m("module "); cxm_mn(s + wb, we - wb); cxm_m(" is not the file stem "); cxm_m(cxm_stem[u]); return cxm_fail();
                    }
                    cxm_modseen = 1;
                }
            } else if (cxm_eqn(s + a, b - a, "export")) {
                if (cxm_exportline(u, line, b, e)) return 1;
            } else if (cxm_eqn(s + a, b - a, "owns")) {
                we = cxm_word(s, b, e, &wb);
                if (we == wb) { cxm_start(u, line); cxm_m("unisa owns takes a function name"); return cxm_fail(); }
                while (we > wb) {
                    k = wb; while (k < we && cxm_idch(s[k] & 255)) k = k + 1;
                    if (k < we) { cxm_start(u, line); cxm_m("unisa owns takes a function name"); return cxm_fail(); }
                    if (cxm_nown >= cxm_owncap && cxm_grow_own(u, line)) return 1;
                    if (!(cxm_own[cxm_nown] = cxm_keepn(s + wb, we - wb))) { cxm_start(u, line); cxm_m("out of memory keeping a name"); return cxm_fail(); } cxm_ownl[cxm_nown] = line; cxm_nown = cxm_nown + 1;
                    we = cxm_word(s, we, e, &wb);
                }
            } else if (cxm_eqn(s + a, b - a, "safe")) {
                we = cxm_word(s, b, e, &wb);
                if (we > wb) { cxm_start(u, line); cxm_m("unisa safe takes no operand"); return cxm_fail(); }
                cxm_safe = line;
            } else if (cxm_eqn(s + a, b - a, "unsafe")) {
                we = cxm_word(s, b, e, &wb);
                if (we == wb) { cxm_start(u, line); cxm_m("unisa unsafe takes a function name"); return cxm_fail(); }
                while (we > wb) {
                    k = wb; while (k < we && cxm_idch(s[k] & 255)) k = k + 1;
                    if (k < we) { cxm_start(u, line); cxm_m("unisa unsafe takes a function name"); return cxm_fail(); }
                    if (cxm_nuns >= cxm_unscap && cxm_grow_uns(u, line)) return 1;
                    if (!(cxm_uns[cxm_nuns] = cxm_keepn(s + wb, we - wb))) { cxm_start(u, line); cxm_m("out of memory keeping a name"); return cxm_fail(); } cxm_unsl[cxm_nuns] = line; cxm_nuns = cxm_nuns + 1;
                    we = cxm_word(s, we, e, &wb);
                }
            } else if (cxm_eqn(s + a, b - a, "dock")) {
                /* `#pragma unisa dock` (bare) or `#pragma unisa dock include|libc`: a
                   declaration only -- it records which boundary the unit is allowed to
                   touch and produces no code. Per plans/cx-dock-pragma.md a unit that is
                   NOT a module (no `#pragma unisa module`, nobody `use`s it) needs no
                   dock, so this never becomes mandatory by itself. */
                we = cxm_word(s, b, e, &wb);
                if (we > wb) {
                    if (!(cxm_eqn(s + wb, we - wb, "include") || cxm_eqn(s + wb, we - wb, "libc"))) {
                        cxm_start(u, line); cxm_m("unisa dock takes nothing or include|libc"); return cxm_fail();
                    }
                    cxm_start(u, line); cxm_m("CXM-pragma-dock-removed: #pragma cx dock qualifier has been removed; use bare #pragma cx dock"); return cxm_fail();
                }
            } else if (cxm_eqn(s + a, b - a, "import")) {
                /* `#pragma cx import "libSystem" <c_name> ...`: record <c_name> so the
                   module rule "declares but does not define" exempts it.  The
                   preprocessor reads the line from its own copy of the file. */
                int q = b;
                while (q < e && (s[q] == ' ' || s[q] == '\t')) q = q + 1;
                if (q < e && s[q] == '"') {
                    q = q + 1;
                    while (q < e && s[q] != '"' && s[q] != '\n') q = q + 1;
                    if (q < e && s[q] == '"') q = q + 1;
                }
                we = cxm_word(s, q, e, &wb);
                if (we > wb) {
                    if (cxm_nimp >= cxm_impcap && cxm_grow_imp(u, line)) return 1;
                    if (!(cxm_imp[cxm_nimp] = cxm_keepn(s + wb, we - wb))) { cxm_start(u, line); cxm_m("out of memory keeping a name"); return cxm_fail(); }
                    cxm_nimp = cxm_nimp + 1;
                }
            } else { cxm_start(u, line); cxm_m("unknown unisa pragma "); cxm_mn(s + a, b - a); return cxm_fail(); }
        }
    }
    k = i; while (k < e) { if (s[k] != '\n') s[k] = ' '; k = k + 1; }
    return 0;
}
/* every owns NAME of the scanned unit is a non-static function defined in it (prd_cx.md 11.7, the second message) */
int cxm_ownschk(int u) {
    int j; int k; int nb; int nl; int isfn; int ok;
    j = 0;
    while (j < cxm_nown) {
        ok = 0; k = 0;
        while (k < cxm_nitem && !ok) {
            if (cxm_ibody[k] >= 0 && cxm_dname(cxm_src, cxm_ib[k], cxm_ibody[k], &nb, &nl, &isfn) && isfn
                && cxm_eqn(cxm_src + nb, nl, cxm_own[j]) && !cxm_haskw(cxm_src, cxm_ib[k], cxm_ibody[k], "static")) ok = 1;
            k = k + 1;
        }
        if (!ok) { cxm_start(u, cxm_ownl[j]); cxm_m("unisa owns "); cxm_m(cxm_own[j]); cxm_m(": no non-static function "); cxm_m(cxm_own[j]); cxm_m(" in this unit"); return cxm_fail(); }
        j = j + 1;
    }
    return 0;
}
/* scan the loaded unit: directives (mode 0: the unisa pragmas), then the file-scope items (cxm_ib..) */
static int cxm_grow_items(int u, int line) {
    int ncap = cxm_icap ? cxm_icap * 2 : CXM_ITEMS_INIT;
    if (ncap <= cxm_icap || (size_t)ncap > ((size_t)-1) / sizeof(int)) { cxm_start(u, line); cxm_m("out of memory growing CXM_ITEMS for the module scan"); return cxm_fail(); }
    int *p;
    p = (int *)realloc(cxm_ib, (size_t)ncap * sizeof(int)); if (!p) { cxm_start(u, line); cxm_m("out of memory growing CXM_ITEMS for the module scan"); return cxm_fail(); } cxm_ib = p;
    p = (int *)realloc(cxm_ie, (size_t)ncap * sizeof(int)); if (!p) { cxm_start(u, line); cxm_m("out of memory growing CXM_ITEMS for the module scan"); return cxm_fail(); } cxm_ie = p;
    p = (int *)realloc(cxm_ibody, (size_t)ncap * sizeof(int)); if (!p) { cxm_start(u, line); cxm_m("out of memory growing CXM_ITEMS for the module scan"); return cxm_fail(); } cxm_ibody = p;
    p = (int *)realloc(cxm_iline, (size_t)ncap * sizeof(int)); if (!p) { cxm_start(u, line); cxm_m("out of memory growing CXM_ITEMS for the module scan"); return cxm_fail(); } cxm_iline = p;
    p = (int *)realloc(cxm_icond, (size_t)ncap * sizeof(int)); if (!p) { cxm_start(u, line); cxm_m("out of memory growing CXM_ITEMS for the module scan"); return cxm_fail(); } cxm_icond = p;
    p = (int *)realloc(cxm_ikind, (size_t)ncap * sizeof(int)); if (!p) { cxm_start(u, line); cxm_m("out of memory growing CXM_ITEMS for the module scan"); return cxm_fail(); } cxm_ikind = p;
    p = (int *)realloc(cxm_pk, (size_t)ncap * sizeof(int)); if (!p) { cxm_start(u, line); cxm_m("out of memory growing CXM_ITEMS for the module scan"); return cxm_fail(); } cxm_pk = p;
    cxm_icap = ncap;
    return 0;
}
/* A macro call at file scope needs no ';' when the macro gives whole items: MAX(int) for a function.  What follows the call is
   then an item of its own.  A macro that gives a part of a declaration, as `static` or a type, belongs to what follows. */
static int cxm_macgives(int u, int k);
int cxm_module_alias(int w, const char *s, int n);
/* what the macro that is the L characters at S gives in unit U; with V not negative, the macro of that module */
static int cxm_gives(int u, char *s, int l, int v) {
    int k, r = 0, n = 0;
    for (k = 0; v < 0 && k < cxm_nmac; k++) if (cxm_eqn(s, l, cxm_mac[k])) {
        int g = cxm_macgives(u, k);
        if (!g || (n++ && g != r)) return 0;
        r = g;
    }
    if (n || u < 0 || !cxm_on) return r;
    for (k = 0; k < cxm_nseenm; k++) {
        int w = cxm_seenmu[k] >> 2, g = cxm_seenmu[k] & 3;
        if (!cxm_eqn(s, l, cxm_seenm[k]) || (v < 0 ? !cxm_reach[u][w] : w != v)) continue;
        if (!g || (n++ && g != r)) return 0;
        r = g;
    }
    return r;
}
/* the end of the macro call at T[I] when the macro gives whole items, or I */
static int cxm_apart(int u, char *t, int i, int e) {
    int j = cxm_tok(t, i, e), b = cxm_tokb, l = cxm_tokl, v = -1;
    if (!l || !cxm_idch(t[b] & 255) || (t[b] >= '0' && t[b] <= '9') || cxm_declword(t + b, l)) return i;
    if (j + 1 < e && t[j] == ':' && t[j + 1] == ':') {
        v = cxm_module_alias(u, t + b, l); if (v < 0) return i;
        j = cxm_tok(t, j + 2, e); b = cxm_tokb; l = cxm_tokl;
    }
    int g = cxm_gives(u, t + b, l, v);
    if (g < 2) return g ? j : i;
    j = cxm_tok(t, j, e);
    return cxm_tokl == 1 && t[cxm_tokb] == '(' ? cxm_skipgrp(t, j, e) : i;
}
/* what macro K of the scanned unit gives: 1 whole items, 2 the same and it takes arguments, 0 anything else.  Nothing at all
   counts for a macro with arguments only: a word that is defined as nothing marks a declaration. */
static int cxm_macgives(int u, int k) {
    char *t = cxm_mact; int i = cxm_macb[k], e = k + 1 < cxm_nmac ? cxm_macb[k + 1] : cxm_nmact, args, b, d = 0, open = 0, eq = 0, body = 0, last = 0;
    if (cxm_macbad[k] & 4) return 0;
    while (cxm_idch(t[i] & 255)) i++;
    args = t[i] == '(';
    if (args) while (i < e && t[i++] != ')') { }
    b = i;
    while (e > b && (t[e - 1] & 255) <= 32) e--;
    if (e == b) return args * 2;
    if (t[e - 1] != '}' && t[e - 1] != ';' && t[e - 1] != ')') return 0;
    cxm_macbad[k] = cxm_macbad[k] | 4;
    while (i < e && d >= 0) {
        if (!open && (b = cxm_apart(u, t, i, e)) > i) { i = b; continue; }
        i = cxm_tok(t, i, e); if (cxm_tokl == 0) break;
        char c = cxm_tokl == 1 ? t[cxm_tokb] : 'a';
        open = 1;
        if (c == '{' && d == 0 && last == ')' && !eq) body = 1;
        if (c == '(' || c == '[' || c == '{') d++;
        if (c == ')' || c == ']' || c == '}') d--;
        if (c == '=' && d == 0) eq = 1;
        if (d == 0 && (c == ';' || (c == '}' && body))) open = eq = body = 0;
        last = c;
    }
    cxm_macbad[k] = cxm_macbad[k] & 3;
    return open ? 0 : 1 + args;
}
static int cxm_seen_room(int u, int more) {
    if (cxm_nseenm + more > cxm_seenmcap) {
        int ncap = (cxm_nseenm + more) * 2;
        cxm_str *p = (cxm_str *)realloc(cxm_seenm, (size_t)ncap * sizeof(cxm_str));
        if (p) cxm_seenm = p;
        int *pu = p ? (int *)realloc(cxm_seenmu, (size_t)ncap * sizeof(int)) : 0;
        if (!pu) { cxm_start(u, 1); cxm_m("out of memory growing CXM_MACROS"); return cxm_fail(); }
        cxm_seenmu = pu; cxm_seenmcap = ncap;
    }
    return 0;
}
/* keep what the macros of unit U give, for the units that use it */
static int cxm_macs_seen(int u) {
    if (cxm_seen_room(u, cxm_nmac)) return 1;
    for (int k = 0; k < cxm_nmac; k++) {
        int g = cxm_macgives(u, k);
        cxm_rec_tag('M'); cxm_rec_int(g); cxm_rec_str(cxm_mac[k], cxm_len(cxm_mac[k]));
        cxm_seenm[cxm_nseenm] = cxm_mac[k];
        cxm_seenmu[cxm_nseenm++] = u * 4 + g;
    }
    return 0;
}
int cxm_scan(int u, int mode) {
    char *s; int n; int i; int line; int bol; int depth; int cond; int seen; int ib; int iline; int icond; int body; int eq; int last; int q; int e;
    s = cxm_src; n = cxm_nsrc; i = 0; line = 1; bol = 1; depth = 0; cond = 0; seen = 0;
    ib = 0 - 1; iline = 0; icond = 0; body = 0 - 1; eq = 0; last = 0;
    int dead = 0;
    cxm_cmoved = 0;
    cxm_nitem = 0; cxm_nmac = 0; cxm_nmact = 0; cxm_nexp = 0; cxm_modseen = 0; cxm_nown = 0; cxm_safe = 0; cxm_nuns = 0; cxm_nimp = 0; cxf_nrel = 0; cxf_nomacros();
    while (i < n) {
        if (s[i] == '\n') { line = line + 1; bol = 1; i = i + 1; continue; }
        if ((s[i] & 255) <= 32) { i = i + 1; continue; }
        if (bol && s[i] == '#') {
            if (cxm_directive(u, mode, i, line, &cond, seen, &e, &dead)) return 1;
            if (mode == 2) {
                while (i < e) { if (s[i] == '\n') line = line + 1; else if (u >= 0) s[i] = ' '; i = i + 1; }
            } else i = e;
            continue;
        }
        if (dead) { while (i < n && s[i] != '\n') { if ((s[i] & 255) > 32) s[i] = ' '; i = i + 1; } continue; }  /* as a comment */
        bol = 0;
        if (ib < 0 && s[i] == ';') { i = i + 1; continue; }  /* it ends nothing, and is no declaration */
        seen = 1;
        if (ib < 0 && (e = cxm_apart(u, s, i, n)) > i) {
            while (i < e) { if (s[i] == '\n') line = line + 1; i = i + 1; }
            continue;
        }
        if (ib < 0) { ib = i; iline = line; icond = cond > 0; body = 0 - 1; eq = 0; }
        if (cond > 0) icond = 1;
        if (s[i] == '"' || s[i] == 39) {
            q = s[i]; i = i + 1;
            while (i < n && s[i] != q && s[i] != '\n') { if (s[i] == '\\') i = i + 1; i = i + 1; }
            if (i < n && s[i] == q) i = i + 1;
            last = q; continue;
        }
        if (cxm_idch(s[i] & 255)) {
            char *t = s + i + 1; /* the text ends in a zero byte */
            while (*t >= 'a' && *t <= 'z' || cxm_idch(*t & 255)) t++;
            i = (int)(t - s); last = 'a'; continue;
        }
        if (s[i] == '(' || s[i] == '[') depth = depth + 1;
        if (s[i] == ')' || s[i] == ']') { if (depth > 0) depth = depth - 1; }
        if (s[i] == '=' && depth == 0) eq = 1;
        if (s[i] == '{') { if (depth == 0 && eq == 0 && last == ')' && body < 0) body = i; depth = depth + 1; }
        if (s[i] == '}') {
            if (depth > 0) depth = depth - 1;
            if (depth == 0 && body >= 0) {
                if (u >= 0 && cxm_cmod[u]) { ib = 0 - 1; i = i + 1; last = '}'; continue; }  /* read after the preprocessor */
                if (cxm_nitem >= cxm_icap && cxm_grow_items(u, line)) return 1;
                cxm_ib[cxm_nitem] = ib; cxm_ie[cxm_nitem] = i + 1; cxm_ibody[cxm_nitem] = body; cxm_iline[cxm_nitem] = iline;
                cxm_icond[cxm_nitem] = icond; cxm_nitem = cxm_nitem + 1; ib = 0 - 1; i = i + 1; last = '}'; continue;
            }
        }
        if (s[i] == ';' && depth == 0 && u >= 0 && cxm_cmod[u]) ib = 0 - 1;
        else if (s[i] == ';' && depth == 0) {
            if (cxm_nitem >= cxm_icap && cxm_grow_items(u, line)) return 1;
            cxm_ib[cxm_nitem] = ib; cxm_ie[cxm_nitem] = i + 1; cxm_ibody[cxm_nitem] = 0 - 1; cxm_iline[cxm_nitem] = iline;
            cxm_icond[cxm_nitem] = icond; cxm_nitem = cxm_nitem + 1; ib = 0 - 1;
        }
        last = s[i]; i = i + 1;
    }
    if (mode == 0 && cxm_on && cxm_macs_seen(u)) return 1;
    if (cxm_nown > 0 && cxm_ownschk(u)) return 1;
    if (cxm_safe) return cxf_unit(u);  /* a file without `#pragma cx safe` is read after the preprocessor: cxm_released */
    return 0;
}

/* The check of releases alone, of the planned unit U as the preprocessor gave it: TEXT[0..N), where LINES[k] is the line of
   the file where line k of the text begins, and MARKS[2j] an offset from which on the line of the file is MARKS[2j+1] (lines
   of other files are blanks).  WALKED: a build, else `cx check`.  A safe file is read as its file has it, as the plan read
   it.  REFUSE: a file with `#pragma cx safe` that the plan passed, read after the preprocessor as a file without the pragma
   is, because a release or a use inside a macro (do { free(p); } while (0), if (p) free(p), (free(p), 0)) is seen there
   only; what that read proves is said as a refusal.  Returns how many it named. */
int cxm_released(int u, const char *text, int n, const int *lines, const int *marks, int nmarks, void (*walked)(int, int),
                 int refuse) {
    if (cxm_load(cxm_arg[u], u) || cxm_scan(u, 2)) return 0;
    cxf_said = 0;
    cxf_walked = walked;
    if (cxm_safe) {
        if (walked) cxf_unit(u);
    } else if (walked || refuse || (cxm_packaged && !cxu_iscpath(cxm_path[u]) && (u < cxm_rootn || !cxm_packaged(cxm_path[u])))) {
        if (n + 1 > cxm_srccap && cxm_grow_src(n + 1)) { cxf_walked = 0; return 0; }
        cxf_refuse = refuse;
        memcpy(cxm_src, text, (size_t)n); cxm_src[n] = 0; cxm_nsrc = n;
        cxm_clean(n);  /* the preprocessor keeps the comments */
        for (int i = 0, bol = 1; i < n; i++) {  /* what directives the preprocessor left are no code */
            if (cxm_src[i] == '\n') { bol = 1; continue; }
            if (bol && cxm_src[i] == '#') { while (i < n && cxm_src[i] != '\n') cxm_src[i++] = ' '; i--; continue; }
            if ((cxm_src[i] & 255) > 32) bol = 0;
        }
        cxf_nomacros();
        cxf_nrel = 0;  /* the macros that release are expanded: a name left is a function */
        cxf_lines = lines; cxf_marks = marks; cxf_nmarks = nmarks;
        cxf_unit(u);
        cxf_lines = cxf_marks = 0; cxf_nmarks = 0;
        cxf_refuse = 0;
    }
    cxf_walked = 0;
    return cxf_said;
}
/* Slow error path: accept only an unambiguous physical declaration in its unit. */
int cxm_static_definition_line(char *path, const char *name) {
    if (cxm_load(path, -1) != 0 || cxm_scan(-1, 2)) return 0;
    char *s = cxm_src;
    int hit = 0;
    for (int k = 0; k < cxm_nitem; k++) {
        int begin = cxm_ib[k], body = cxm_ibody[k], end = body < 0 ? cxm_ie[k] : body;
        if (!cxm_haskw(s, begin, end, "static")) continue;
        int line = cxm_iline[k], p = begin;
        while (begin < end) {
            int i = begin, next = end, nb, nl, isfn;
            while (i < end && body < 0) {
                i = cxm_tok(s, i, end);
                if (cxm_tokl != 1) continue;
                char c = s[cxm_tokb];
                if (c == '(' || c == '[' || c == '{') i = cxm_skipgrp(s, i, end);
                else if (c == ',') { next = cxm_tokb; break; }
            }
            if (cxm_dname(s, begin, next, &nb, &nl, &isfn) &&
                (body >= 0 || !isfn) && cxm_eqn(s + nb, nl, (char *)name)) {
                if (hit || cxm_icond[k]) return 0;
                while (p < nb) { if (s[p] == '\n') line = line + 1; p = p + 1; }
                hit = line;
            }
            begin = next + 1;
        }
    }
    return hit;
}

static int cxm_hv(char *s) { int h = 0; while (*s) { h = (h * 31 + (*s & 255)) & 65535; s = s + 1; } return h & 511; }
static void cxm_packs_forget(void);
static int cxm_npriv_fn;
static void cxm_symreset(void) { int i = 0; cxm_packs_forget(); cxm_nsym = 0; cxm_nlisted = 0; cxm_nsplit = 0; cxm_ntalias = 0; cxm_nqual = 0; cxm_npriv_fn = 0; while (i < 512) { cxm_hd[i] = 0; i = i + 1; } }
/* the symbol of KIND and with the place B in unit u has its text in cxm_ift */
static int cxm_intext(int u, int kind, int b) { return !cxm_cmod[u] && (kind == 0 || (kind == 1 && b >= 0)); }
int cxm_addsym(char *t, int l, int u, int line, int kind, int b, int e) {
    int h;
    if (cxm_nsym >= cxm_symcap && cxm_grow_syms(u, line)) return 1;
    if (!(cxm_sym[cxm_nsym] = cxm_keepn(t, l))) { cxm_start(u, line); cxm_m("out of memory keeping a name"); return cxm_fail(); }
    cxm_symu[cxm_nsym] = u; cxm_syml[cxm_nsym] = line; cxm_symk[cxm_nsym] = kind; cxm_symb[cxm_nsym] = b; cxm_syme[cxm_nsym] = e;
    if (cxm_recu >= 0) {                             /* a place in cxm_ift counts from the start of the module's text */
        int at = cxm_intext(u, kind, b);
        cxm_rec_tag('S'); cxm_rec_int(line); cxm_rec_int(kind); cxm_rec_int(at ? b - cxm_tb[u] : b); cxm_rec_int(at ? e - cxm_tb[u] : e);
        cxm_rec_str(cxm_sym[cxm_nsym], cxm_len(cxm_sym[cxm_nsym]));
    }
    h = cxm_hv(cxm_sym[cxm_nsym]); cxm_hn[cxm_nsym] = cxm_hd[h]; cxm_hd[h] = cxm_nsym + 1;
    cxm_nsym = cxm_nsym + 1;
    if (kind == 3) cxm_npriv_fn = cxm_npriv_fn + 1;
    if (kind >= 4 || (kind == 0 && (cxm_haslist[u] || cxm_cmod[u]))) cxm_nlisted = cxm_nlisted + 1;
    return 0;
}
/* use k of unit w is `use a as q`: it gives the names of the module as q::name only */
static int cxm_isqual(int w, int k) { return cxm_ualias[w][k][0] && !cxm_usym[w][k][0]; }
/* 1 when unit w itself uses module v, and with it the function NAME under that name */
static int cxm_usesfn(int w, int v, char *name) {
    int k = 0;
    while (k < cxm_nuse[w]) {
        if (cxm_use[w][k] == v && !cxm_isqual(w, k) && (!cxm_usym[w][k][0] || (!cxm_ualias[w][k][0] && cxm_eq(cxm_usym[w][k], name)))) return 1;
        k = k + 1;
    }
    return 0;
}
/* 1 when unit w has module v by `use v as q`, and the name NAME of v in no other way */
int cxm_hidden(int w, int v, const char *name) {
    int k = 0;
    while (k < cxm_nuse[w]) {
        if (cxm_use[w][k] == v && cxm_isqual(w, k)) return !cxm_usesfn(w, v, (char *)name);
        k = k + 1;
    }
    return 0;
}
/* 1 when a module other than d lists the name and unit w sees it there: a macro module d keeps to itself then does not count.
   Types and macros come through other modules, a function only from a module that w uses.  The macros of a module without
   a list are public, so a function does not count before them */
int cxm_outranked(int w, int d, const char *name) {
    int i;
    if (!cxm_nlisted) return 0;
    i = cxm_hd[cxm_hv((char *)name)];
    while (i) {
        i = i - 1;
        int v = cxm_symu[i];
        if (v != d && cxm_eq(cxm_sym[i], (char *)name) &&
            (cxm_symk[i] >= 4 ? cxm_reach[w][v] && !cxm_hidden(w, v, name) : cxm_haslist[d] && cxm_symk[i] == 0 && (cxm_haslist[v] || cxm_cmod[v]) && cxm_usesfn(w, v, (char *)name))) return 1;
        i = cxm_hn[i];
    }
    return 0;
}
/* 1 when module d has an export list and the macro NAME of it is not on the list */
int cxm_macro_private(int d, const char *name) {
    int i;
    if (!cxm_haslist[d]) return 0;
    i = cxm_hd[cxm_hv((char *)name)];
    while (i) {
        i = i - 1;
        if (cxm_symk[i] == 4 && cxm_symu[i] == d && cxm_eq(cxm_sym[i], (char *)name)) return 0;
        i = cxm_hn[i];
    }
    return 1;
}
int cxm_ismac(char *t, int l) { int k; k = 0; while (k < cxm_nmac) { if (cxm_eqn(t, l, cxm_mac[k])) return 1; k = k + 1; } return 0; }
int cxm_reserved(char *t, int l) {
    if (l >= 3 && t[0] == 'c' && t[1] == 'x' && t[2] == '_') return 3;
    if (l >= 4 && t[0] == '_' && t[1] == 'c' && t[2] == 'x' && t[3] == '_') return 4;
    if (l >= 4 && t[0] == '_' && t[1] == '_' && t[2] == 'u' && t[3] == '_') return 4;
    return 0;
}
/* the export checks of one exported item s[b..e) named nm: #if, module macros, reserved prefix */
int cxm_exportok(int u, int k, int b, int e, char *nm, int nl) {
    char *s; int i; int r;
    s = cxm_src;
    if (cxm_icond[k]) {
        cxm_start(u, cxm_iline[k]); cxm_m("module "); cxm_m(cxm_name[u]); cxm_m(" exports "); cxm_mn(nm, nl);
        cxm_m(" under #if (conditional interface)"); return cxm_fail();
    }
    i = b;
    while (i < e) {
        i = cxm_tok(s, i, e); if (cxm_tokl == 0) break;
        if (cxm_idch(s[cxm_tokb] & 255) && cxm_ismac(s + cxm_tokb, cxm_tokl) && !cxm_exported(s + cxm_tokb, cxm_tokl)) {
            cxm_start(u, cxm_iline[k]); cxm_m("exported "); cxm_mn(nm, nl); cxm_m(" uses macro "); cxm_mn(s + cxm_tokb, cxm_tokl);
            cxm_m("; make it an enum constant or export it"); return cxm_fail();
        }
    }
    r = cxm_reserved(nm, nl);
    if (r) {
        cxm_start(u, cxm_iline[k]); cxm_m("module "); cxm_m(cxm_name[u]); cxm_m(" exports "); cxm_mn(nm, nl);
        cxm_m("; the "); cxm_mn(nm, r); cxm_m(" prefix is reserved for the prelude"); return cxm_fail();
    }
    return 0;
}
/* append s[b..e), a part of cxm_src or cxm_mact, to cxm_ift with blanks collapsed (string and character constants as they are) */
int cxm_emit(char *s, int b, int e) {
    int i; int sp; int q;
    i = b; sp = 0;
    while (i < e && (s[i] & 255) <= 32) i = i + 1;
    while (i < e) {
        if ((s[i] & 255) <= 32) { sp = 1; i = i + 1; continue; }
        if (cxm_nift >= cxm_iftcap - 2 && cxm_grow_ift(cxm_nift + 64)) return 1;
        if (sp) { cxm_ift[cxm_nift] = ' '; cxm_nift = cxm_nift + 1; sp = 0; }
        if (s[i] == '"' || s[i] == 39) {
            q = s[i]; cxm_ift[cxm_nift] = s[i]; cxm_nift = cxm_nift + 1; i = i + 1;
            while (i < e && s[i] != q) { if (cxm_nift >= cxm_iftcap - 2 && cxm_grow_ift(cxm_nift + 64)) return 1;
                if (s[i] == '\\' && i + 1 < e) { cxm_ift[cxm_nift] = s[i]; cxm_nift = cxm_nift + 1; i = i + 1; }
                cxm_ift[cxm_nift] = s[i]; cxm_nift = cxm_nift + 1; i = i + 1;
            }
            if (i < e) { cxm_ift[cxm_nift] = s[i]; cxm_nift = cxm_nift + 1; i = i + 1; }
            continue;
        }
        cxm_ift[cxm_nift] = s[i]; cxm_nift = cxm_nift + 1; i = i + 1;
    }
    return 0;
}
/* the names a type item defines: its typedef name, "struct T" for a tag with a body, its enum constants */
int cxm_typenames(int u, int k, int b, int e, int istypedef, int tb, int te) {
    char *s; int i; int j; int nb; int nl; int isfn; char *key; int kb; int kl; int d; int prev;
    s = cxm_src; i = b;
    while (i < e) {
        i = cxm_tok(s, i, e); if (cxm_tokl == 0) break;
        if (cxm_is(s, "struct") || cxm_is(s, "union") || cxm_is(s, "enum")) {
            kb = cxm_tokb; kl = cxm_tokl;
            j = cxm_tok(s, i, e);
            if (cxm_tokl > 0 && cxm_idch(s[cxm_tokb] & 255)) {
                int tb2; int tl2; tb2 = cxm_tokb; tl2 = cxm_tokl;
                cxm_tok(s, j, e);
                if (cxm_tokl == 1 && s[cxm_tokb] == '{') {
                    key = cxm_keeptag(s + kb, kl, s + tb2, tl2);
                    if (cxm_exportok(u, k, b, b, s + tb2, tl2)) return 1;
                    if (cxm_addsym(key, cxm_len(key), u, cxm_iline[k], 1, tb, te)) return 1;
                }
            }
            if (s[kb] == 'e') {           /* enum constants: identifiers at the start of the body or after a ',' */
                while (i < e) { i = cxm_tok(s, i, e); if (cxm_tokl == 0 || (cxm_tokl == 1 && s[cxm_tokb] == '{')) break; }
                d = 1; prev = 1;
                while (i < e && d > 0) {
                    i = cxm_tok(s, i, e); if (cxm_tokl == 0) break;
                    if (cxm_tokl == 1 && (s[cxm_tokb] == '{' || s[cxm_tokb] == '(' || s[cxm_tokb] == '[')) d = d + 1;
                    if (cxm_tokl == 1 && (s[cxm_tokb] == '}' || s[cxm_tokb] == ')' || s[cxm_tokb] == ']')) d = d - 1;
                    if (d == 1 && prev && cxm_idch(s[cxm_tokb] & 255)) {
                        if (cxm_exportok(u, k, b, b, s + cxm_tokb, cxm_tokl)) return 1;
                        if (cxm_addsym(s + cxm_tokb, cxm_tokl, u, cxm_iline[k], 1, tb, te)) return 1;
                    }
                    prev = d == 1 && cxm_tokl == 1 && s[cxm_tokb] == ',';
                }
            }
            break;
        }
        if (cxm_is(s, "typedef") || cxm_is(s, "const") || cxm_is(s, "volatile")) continue;
        break;
    }
    if (istypedef && cxm_dname(s, b, e, &nb, &nl, &isfn)) {
        if (cxm_exportok(u, k, b, b, s + nb, nl)) return 1;
        if (cxm_addsym(s + nb, nl, u, cxm_iline[k], 1, tb, te)) return 1;
    }
    return 0;
}
/* the ',' that ends the declarator at I, or E */
static int cxm_declend(char *s, int i, int e) {
    while (i < e) {
        i = cxm_tok(s, i, e); if (cxm_tokl == 0) break;
        if (cxm_tokl != 1) continue;
        if (s[cxm_tokb] == '(' || s[cxm_tokb] == '[' || s[cxm_tokb] == '{') i = cxm_skipgrp(s, i, e);
        else if (s[cxm_tokb] == ',') return cxm_tokb;
    }
    return e;
}
/* 1 when unit u has the type name KEY already; with INNER only when cxm_innernames gave it */
static int cxm_hasinner(int u, char *key, int inner) {
    int i = cxm_hd[cxm_hv(key)];
    while (i) {
        i = i - 1;
        if (cxm_symu[i] == u && cxm_symk[i] == 1 && (!inner || cxm_symb[i] < 0) && cxm_eq(cxm_sym[i], key)) return 1;
        i = cxm_hn[i];
    }
    return 0;
}
static int cxm_addinner(int u, int k, char *key) {
    return !cxm_hasinner(u, key, 0) && cxm_addsym(key, cxm_len(key), u, cxm_iline[k], 1, 0 - 1, 0 - 1);
}
/* the type names of item k that cxm_typenames does not give: tags and constants inside another type, or in one
   declaration with an object or a function, and the names after the first of a typedef */
static int cxm_innernames(int u, int k) {
    char *s = cxm_src, *key = 0; int e = cxm_ibody[k] >= 0 ? cxm_ibody[k] : cxm_ie[k], i = cxm_ib[k];
    while (i < e) {
        i = cxm_tok(s, i, e); if (cxm_tokl == 0) break;
        int en = cxm_is(s, "enum"), kl;
        if (!en && !cxm_is(s, "struct") && !cxm_is(s, "union")) continue;
        int kb = cxm_tokb; kl = cxm_tokl;
        int j = cxm_tok(s, i, e), d = 1, first = 1;
        if (cxm_tokl > 0 && cxm_idch(s[cxm_tokb] & 255)) {
            key = cxm_keeptag(s + kb, kl, s + cxm_tokb, cxm_tokl);
            j = cxm_tok(s, j, e);
        } else kl = 0;
        if (cxm_tokl != 1 || s[cxm_tokb] != '{') continue;
        if (kl && cxm_addinner(u, k, key)) return 1;
        while (en && j < e && d > 0) {
            j = cxm_tok(s, j, e); if (cxm_tokl == 0) break;
            char c = cxm_tokl == 1 ? s[cxm_tokb] : 0;
            if (c == '{' || c == '(' || c == '[') d = d + 1;
            if (c == '}' || c == ')' || c == ']') d = d - 1;
            if (d == 1 && first && cxm_idch(s[cxm_tokb] & 255)) {
                key = cxm_keepx(s + cxm_tokb, cxm_tokl);
                if (cxm_addinner(u, k, key)) return 1;
            }
            first = d == 1 && c == ',';
        }
    }
    if (!cxm_haskw(s, cxm_ib[k], e, "typedef")) return 0;
    for (i = cxm_ib[k]; i < e; ) {
        int next = cxm_declend(s, i, e), nb, nl, isfn;
        if (cxm_dname(s, i, next, &nb, &nl, &isfn)) {
            key = cxm_keepx(s + nb, nl);
            if (cxm_addinner(u, k, key)) return 1;
        }
        i = next + 1;
    }
    return 0;
}
/* the static functions and objects of item k: only the body of a macro of the module may name them elsewhere */
static int cxm_staticnames(int u, int k) {
    char *s = cxm_src; int i = cxm_ib[k], e = cxm_ibody[k] >= 0 ? cxm_ibody[k] : cxm_ie[k];
    if (!cxm_haskw(s, i, e, "static")) return 0;
    while (i < e) {
        int next = cxm_ibody[k] >= 0 ? e : cxm_declend(s, i, e), nb, nl, isfn;
        if (cxm_dname(s, i, next, &nb, &nl, &isfn) && cxm_addsym(s + nb, nl, u, cxm_iline[k], 0 - 1, 0, 0)) return 1;
        i = next + 1;
    }
    return 0;
}
/* item k declares the type NAME: a typedef name, a tag with a body, or an enum constant, also of a type inside it */
static int cxm_itemtype(int k, char *name) {
    char *s = cxm_src; int b = cxm_ib[k], e = cxm_ie[k], i = b, nb, nl, isfn;
    while (i < e) {
        i = cxm_tok(s, i, e); if (cxm_tokl == 0) break;
        int en = cxm_is(s, "enum");
        if (!en && !cxm_is(s, "struct") && !cxm_is(s, "union")) continue;
        int j = cxm_tok(s, i, e), tag = 0;
        if (cxm_tokl > 0 && cxm_idch(s[cxm_tokb] & 255)) { tag = cxm_is(s, name); j = cxm_tok(s, j, e); }
        if (cxm_tokl != 1 || s[cxm_tokb] != '{') continue;
        if (tag) return 1;
        if (!en) continue;
        int first = 1;
        while (j < e) {
            j = cxm_tok(s, j, e);
            if (cxm_tokl == 0 || (cxm_tokl == 1 && s[cxm_tokb] == '}')) break;
            if (first && cxm_is(s, name)) return 1;
            first = cxm_tokl == 1 && s[cxm_tokb] == ',';
            if (cxm_tokl == 1 && (s[cxm_tokb] == '(' || s[cxm_tokb] == '[' || s[cxm_tokb] == '{')) j = cxm_skipgrp(s, j, e);
        }
        i = j;
    }
    if (!cxm_haskw(s, b, e, "typedef")) return 0;
    while (b < e) {                                  /* each declarator */
        int next = cxm_declend(s, b, e);
        if (cxm_dname(s, b, next, &nb, &nl, &isfn) && cxm_eqn(s + nb, nl, name)) return 1;
        b = next + 1;
    }
    return 0;
}
/* write the listed macro NAME of module u into cxm_ift.  0 done, 1 refused, 2 the module has no such macro */
static int cxm_exportmac(int u, char *name) {
    int k = 0, hit = -1, n = 0, bad = 0, i, e, b, pb = 0, pe = 0, r; char *t;
    while (k < cxm_nmac) {
        if (cxm_eq(cxm_mac[k], name) && cxm_macb[k] >= 0) {
            t = cxm_mact + cxm_macb[k]; r = 0;       /* a name of 64 bytes or more is cut short in cxm_mac */
            while (cxm_idch(t[r])) r = r + 1;
            if (cxm_eqn(t, r, name)) { hit = k; n = n + 1; bad |= cxm_macbad[k]; }
        }
        k = k + 1;
    }
    if (hit < 0 || (n == 1 && bad == 2)) return 2;
    if (n > 1 || bad) {
        cxm_start(u, cxm_macln[hit]); cxm_m("module "); cxm_m(cxm_name[u]); cxm_m(" exports "); cxm_m(name);
        cxm_m(bad & 1 ? " under #if (conditional interface)" : ", a macro it defines more than once"); return cxm_fail();
    }
    r = cxm_reserved(name, cxm_len(name));
    if (r) {
        cxm_start(u, cxm_macln[hit]); cxm_m("module "); cxm_m(cxm_name[u]); cxm_m(" exports "); cxm_m(name);
        cxm_m("; the "); cxm_mn(name, r); cxm_m(" prefix is reserved for the prelude"); return cxm_fail();
    }
    t = cxm_mact; b = cxm_macb[hit]; e = cxm_nmact; k = hit + 1;
    if (k < cxm_nmac && cxm_macb[k] >= 0) e = cxm_macb[k];
    i = b + cxm_len(name);
    if (i < e && t[i] == '(') { pb = i; while (i < e && t[i] != ')') i = i + 1; pe = i; }
    while (i < e) {                                  /* the macros it uses are part of the interface too */
        i = cxm_tok(t, i, e); if (cxm_tokl == 0) break;
        int tb = cxm_tokb, tl = cxm_tokl, q = pb, param = 0;
        if (!cxm_idch(t[tb]) || cxm_eqn(t + tb, tl, name) || !cxm_ismac(t + tb, tl) || cxm_exported(t + tb, tl)) continue;
        while (q < pe && !param) { q = cxm_tok(t, q, pe); param = cxm_tokl == tl && !memcmp(t + cxm_tokb, t + tb, (size_t)tl); }
        if (param) continue;
        cxm_start(u, cxm_macln[hit]); cxm_m("exported "); cxm_m(name); cxm_m(" uses macro "); cxm_mn(t + tb, tl);
        cxm_m("; export it too"); return cxm_fail();
    }
    if (cxm_nift + 16 >= cxm_iftcap && cxm_grow_ift(cxm_nift + 16)) { cxm_start(u, 1); cxm_m("interface too large"); return cxm_fail(); }
    memcpy(cxm_ift + cxm_nift, "#define ", 8); cxm_nift = cxm_nift + 8;
    if (cxm_emit(t, b, e)) { cxm_start(u, 1); cxm_m("interface too large"); return cxm_fail(); }
    cxm_ift[cxm_nift] = '\n'; cxm_nift = cxm_nift + 1;
    return cxm_addsym(name, cxm_len(name), u, cxm_macln[hit], 4, 0, 0);
}
/* The cxpack.tsv beside unit u, read once for a directory: *n is its size, -1 for no such file, -2 and -3 as cxm_rd says,
   -4 for a path that is too long. */
#define CXM_PACKS 256 /* directories whose cxpack.tsv is kept; a further one is read again when asked */
static struct { char *dir, *text; int n; } cxm_packs[CXM_PACKS]; static int cxm_npack;
static void cxm_packs_forget(void) {
    while (cxm_npack > 0) { cxm_npack = cxm_npack - 1; free(cxm_packs[cxm_npack].dir); free(cxm_packs[cxm_npack].text); }
}
static char *cxm_pack(int u, int *n) {
    static char text[65536]; char man[CXM_PATHW];
    int dl = cxm_len(cxm_path[u]);
    while (dl > 0 && cxm_path[u][dl - 1] != '/') dl = dl - 1;
    if (dl + 12 >= CXM_PATHW) { *n = -4; return 0; }
    cxm_cpyn(man, cxm_path[u], dl, CXM_PATHW);
    for (int k = 0; k < cxm_npack; k++) if (cxm_eq(cxm_packs[k].dir, man)) { *n = cxm_packs[k].n; return cxm_packs[k].text; }
    char *dir = (char *)malloc((size_t)dl + 1), *kept = 0;
    if (dir) cxm_cpy(dir, man, dl + 1);
    cxm_cpy(man + dl, "cxpack.tsv", CXM_PATHW - dl);
    *n = cxm_rd(man, text, 65535);
    text[*n > 0 ? *n : 0] = 0;
    if (*n > 0 && dir && (kept = (char *)malloc((size_t)*n + 1)) != 0) memcpy(kept, text, (size_t)*n + 1);
    if (!dir || (*n > 0 && !kept) || cxm_npack == CXM_PACKS) { free(dir); free(kept); return text; }
    cxm_packs[cxm_npack].dir = dir; cxm_packs[cxm_npack].text = kept; cxm_packs[cxm_npack].n = *n; cxm_npack = cxm_npack + 1;
    return kept;
}
/* 1 if nm is on the public list of the cxpack.tsv row for this file.  0 if that row exists and omits nm.
   2 if there is no manifest, or no row whose path is this file. */
int cxm_listed(int u, char *nm, int nl) {
    char rel[CXM_PATHW];
    int dl; int k; int n; int i; int hit;
    char *s = cxm_pack(u, &n);
    if (n == -4) { cxm_start(u, 1); cxm_m("cxpack.tsv path too long"); cxm_fail(); return -1; }
    if (n == -1) return 2;
    if (n < 0) { cxm_start(u, 1); cxm_m(n == -2 ? "cxpack.tsv too large" : "cannot read cxpack.tsv"); cxm_fail(); return -1; }
    dl = cxm_len(cxm_path[u]);
    while (dl > 0 && cxm_path[u][dl - 1] != '/') dl = dl - 1;
    k = 0;
    while (dl + k < cxm_len(cxm_path[u]) && k < CXM_PATHW - 1) { rel[k] = cxm_path[u][dl + k]; k = k + 1; }
    rel[k] = 0;
    i = 0; hit = 0;
    while (i < n) {
        int line; int t1; int t2; int rl;
        line = i;
        while (i < n && s[i] != '\n') i = i + 1;
        if (line < i && s[line] != '#') {
            t1 = line; while (t1 < i && s[t1] != '\t') t1 = t1 + 1;
            t2 = t1 + 1; while (t2 < i && s[t2] != '\t') t2 = t2 + 1;
            rl = cxm_len(rel);
            if (t1 < i && t2 < i && t2 - (t1 + 1) == rl) {
                int q; q = 0;
                while (q < rl && s[t1 + 1 + q] == rel[q]) q = q + 1;
                if (q == rl) {
                    int p; int end;
                    hit = 1; p = t2 + 1; end = i;
                    if (end > p && s[end - 1] == '\r') end = end - 1;
                    while (p < end) {
                        int b; int e;
                        b = p; while (p < end && s[p] != ',') p = p + 1; e = p;
                        while (b < e && s[b] == ' ') b = b + 1;
                        while (e > b && (s[e - 1] == ' ' || s[e - 1] == '\r')) e = e - 1;
                        if (e - b == nl) {
                            int q2; q2 = 0;
                            while (q2 < nl && s[b + q2] == nm[q2]) q2 = q2 + 1;
                            if (q2 == nl) return 1;
                        }
                        if (p < end && s[p] == ',') p = p + 1;
                    }
                }
            }
        }
        if (i < n && s[i] == '\n') i = i + 1;
    }
    if (hit) return 0;
    return 2;
}
/* project the loaded unit u.  lib: a used module -- classify every item, refuse by name, and write its interface
   text into cxm_ift; otherwise only record its non-static function definitions (collision check) */
int cxm_project(int u, int lib) {
    char *s; int k; int b; int e; int nb; int nl; int isfn; int j; int found; int ntypes; int tb;
    s = cxm_src;
    k = 0;
    while (k < cxm_nitem) {                          /* 0 private or nothing, 1 exported type, 2 exported function */
        b = cxm_ib[k]; e = cxm_ie[k]; cxm_ikind[k] = 0;
        cxm_tok(s, b, e);
        if (cxm_tokl == 0 || (cxm_tokl == 1 && s[cxm_tokb] == ';') || cxm_is(s, "_Static_assert")) { k = k + 1; continue; }
        if (cxm_haskw(s, b, cxm_ibody[k] >= 0 ? cxm_ibody[k] : e, "typedef")) cxm_ikind[k] = 1;
        else if (cxm_haskw(s, b, cxm_ibody[k] >= 0 ? cxm_ibody[k] : e, "static")) cxm_ikind[k] = 0;
        else if (cxm_ibody[k] >= 0) cxm_ikind[k] = 2;
        else if ((cxm_firstis(s, b, e, "struct") || cxm_firstis(s, b, e, "union") || cxm_firstis(s, b, e, "enum"))
                 && !cxm_dname(s, b, e, &nb, &nl, &isfn)) cxm_ikind[k] = 1;
        else cxm_ikind[k] = 3;                       /* a declaration: checked below */
        k = k + 1;
    }
    if (!lib) {                                      /* a module that no file uses keeps what it does not list, too */
        k = 0;
        while (k < cxm_nitem) {
            if (cxm_ikind[k] == 2 && cxm_dname(s, cxm_ib[k], cxm_ibody[k], &nb, &nl, &isfn))
                if (cxm_addsym(s + nb, nl, u, cxm_iline[k], !cxm_nexp || cxm_exported(s + nb, nl) || cxm_eqn(s + nb, nl, "main") ? 2 : 3, 0, 0)) return 1;
            k = k + 1;
        }
        return 0;
    }
    cxm_haslist[u] = cxm_nexp > 0;
    cxm_tb[u] = cxm_nift;
    j = 0;
    while (j < cxm_nexp) {                           /* every listed name is a non-static function, a type or a macro of this unit */
        int why; why = 6;
        k = 0;
        while (k < cxm_nitem && why != 0) {
            if (cxm_dname(s, cxm_ib[k], cxm_ibody[k] >= 0 ? cxm_ibody[k] : cxm_ie[k], &nb, &nl, &isfn) && cxm_eqn(s + nb, nl, cxm_exp[j])) {
                if (cxm_ikind[k] == 2) why = 0;
                else if (cxm_ibody[k] >= 0) why = 7;
                else if (!isfn && why == 6) why = 8;
            }
            k = k + 1;
        }
        if (why != 0) {
            k = 0;
            while (k < cxm_nitem && !(cxm_ikind[k] == 1 && cxm_itemtype(k, cxm_exp[j]))) k = k + 1;
            if (k < cxm_nitem) {
                if (cxm_exportok(u, k, 0, 0, cxm_exp[j], cxm_len(cxm_exp[j])) ||
                    cxm_addsym(cxm_exp[j], cxm_len(cxm_exp[j]), u, cxm_iline[k], 5, 0, 0)) return 1;
                why = 0;
            } else {
                k = cxm_exportmac(u, cxm_exp[j]);
                if (k == 1) return 1;
                if (k == 0) why = 0;
            }
            if (why == 0 && (k = cxm_listed(u, cxm_exp[j], cxm_len(cxm_exp[j]))) != 1 && k != 2) {
                if (k == 0) { cxm_start(u, cxm_expl[j]); cxm_m("module "); cxm_m(cxm_name[u]); cxm_m(" export list differs from cxpack.tsv: "); cxm_m(cxm_exp[j]); cxm_fail(); }
                return 1;
            }
        }
        if (why != 0) {
            cxm_start(u, cxm_expl[j]); cxm_m("module "); cxm_m(cxm_name[u]); cxm_m(" exports "); cxm_m(cxm_exp[j]);
            cxm_m(why == 6 ? " but does not define it" : why == 7 ? "; it is static" : "; an object is not exported, export a function"); return cxm_fail();
        }
        j = j + 1;
    }
    k = 0;
    while (k < cxm_nitem) {
        b = cxm_ib[k]; e = cxm_ie[k];
        if (cxm_ikind[k] == 2) {
            if (!cxm_dname(s, b, cxm_ibody[k], &nb, &nl, &isfn)) { cxm_ikind[k] = 0; k = k + 1; continue; }
            if (cxm_eqn(s + nb, nl, "main")) { cxm_start(0 - 1, 0); cxm_m("module "); cxm_m(cxm_name[u]); cxm_m(" defines main (a used module is a library)"); return cxm_fail(); }
            if (cxm_exportok(u, k, b, cxm_ibody[k], s + nb, nl)) return 1;
        }
        if (cxm_ikind[k] == 3) {
            if (!cxm_dname(s, b, e, &nb, &nl, &isfn)) { cxm_ikind[k] = 0; k = k + 1; continue; }
            if (isfn) {
                found = 0; j = 0;
                while (j < cxm_nitem && !found) {
                    int nb2; int nl2; int f2;
                    if (cxm_ibody[j] >= 0 && cxm_dname(s, cxm_ib[j], cxm_ibody[j], &nb2, &nl2, &f2) && nl2 == nl) {
                        int q; q = 0; while (q < nl && s[nb + q] == s[nb2 + q]) q = q + 1; if (q == nl) found = 1;
                    }
                    j = j + 1;
                }
                j = 0;
                while (j < cxm_nimp && !found) {
                    if (cxm_eqn(s + nb, nl, cxm_imp[j])) found = 1;
                    j = j + 1;
                }
                if (!found) {
                    cxm_start(u, cxm_iline[k]); cxm_m("module "); cxm_m(cxm_name[u]); cxm_m(" declares "); cxm_mn(s + nb, nl);
                    cxm_m(" but does not define it (a module exports its own definitions)"); return cxm_fail();
                }
            } else if (!cxm_haskw(s, b, e, "extern")) {
                cxm_start(u, cxm_iline[k]); cxm_m("module "); cxm_m(cxm_name[u]); cxm_m(" exports object "); cxm_mn(s + nb, nl);
                cxm_m("; make it static and export a function"); return cxm_fail();
            }
            cxm_ikind[k] = 0;
        }
        k = k + 1;
    }
    ntypes = 0;
    k = 0;
    while (k < cxm_nitem) {
        if (cxm_ikind[k] == 1) {
            int td; td = cxm_haskw(s, cxm_ib[k], cxm_ie[k], "typedef");
            if (td && cxm_dname(s, cxm_ib[k], cxm_ie[k], &nb, &nl, &isfn)) j = 0;
            else {                                   /* the tag, or the enum keyword of an anonymous enum */
                j = cxm_tok(s, cxm_ib[k], cxm_ie[k]);
                while (cxm_tokl > 0 && (cxm_is(s, "const") || cxm_is(s, "volatile") || cxm_is(s, "typedef"))) j = cxm_tok(s, j, cxm_ie[k]);
                nb = cxm_tokb; nl = cxm_tokl;
                cxm_tok(s, j, cxm_ie[k]); if (cxm_tokl > 0 && cxm_idch(s[cxm_tokb] & 255)) { nb = cxm_tokb; nl = cxm_tokl; }
            }
            if (cxm_exportok(u, k, cxm_ib[k], cxm_ie[k], s + nb, nl)) return 1;
            tb = cxm_nift;
            if (cxm_emit(cxm_src, cxm_ib[k], cxm_ie[k])) { cxm_start(u, cxm_iline[k]); cxm_m("interface too large"); return cxm_fail(); }
            if (cxm_typenames(u, k, cxm_ib[k], cxm_ie[k], td, tb, cxm_nift)) return 1;
            cxm_ift[cxm_nift] = '\n'; cxm_nift = cxm_nift + 1; ntypes = ntypes + 1;
        }
        k = k + 1;
    }
    k = 0;
    while (k < cxm_nitem) { if (cxm_innernames(u, k)) return 1; k = k + 1; }
    k = 0;
    while (k < cxm_nitem) { if (cxm_staticnames(u, k)) return 1; k = k + 1; }
    cxm_te[u] = cxm_nift; cxm_fb[u] = cxm_nift;
    k = 0;
    while (k < cxm_nitem) {
        if (cxm_ikind[k] == 2) {
            int pub; int fb;
            cxm_dname(s, cxm_ib[k], cxm_ibody[k], &nb, &nl, &isfn);
            pub = cxm_listed(u, s + nb, nl);
            if (pub < 0) return 1;
            if (cxm_nexp > 0) {                      /* the source list decides; a cxpack.tsv row must agree with it */
                int in; in = cxm_exported(s + nb, nl);
                if (pub != 2 && pub != in) {
                    cxm_start(u, cxm_iline[k]); cxm_m("module "); cxm_m(cxm_name[u]); cxm_m(" export list differs from cxpack.tsv: "); cxm_mn(s + nb, nl); return cxm_fail();
                }
                pub = in;
            }
            if (pub == 0) { if (cxm_addsym(s + nb, nl, u, cxm_iline[k], 3, 0, 0)) return 1; k = k + 1; continue; }
            fb = cxm_nift;
            if (cxm_emit(cxm_src, cxm_ib[k], cxm_ibody[k])) { cxm_start(u, cxm_iline[k]); cxm_m("out of memory growing CXM_IFMAX"); return cxm_fail(); }
            cxm_ift[cxm_nift] = ';'; cxm_ift[cxm_nift + 1] = '\n'; cxm_nift = cxm_nift + 2;
            if (cxm_addsym(s + nb, nl, u, cxm_iline[k], 0, fb, cxm_nift)) return 1;
        }
        k = k + 1;
    }
    cxm_fe[u] = cxm_nift;
    return 0;
}
/* What the plan has to know of the loaded C module u: its public names.  Whether each is a function or a type, and
   whether it is defined, is seen after the preprocessor. */
static int cxu_cproject(int u) {
    if (!cxm_nexp) {
        cxm_start(u, 1); cxm_m("C module "); cxm_m(cxm_name[u]);
        cxm_m(" exports nothing; write \"#pragma cx export NAME\""); return cxm_fail();
    }
    cxm_haslist[u] = 0; /* a private name is not in the table at all */
    for (int k = 0; k < cxm_nexp; k++) {
        char *name = cxm_exp[k], *tag = name;
        while (*tag && *tag != ' ') tag++;
        if (cxm_addsym(name, cxm_len(name), u, cxm_expl[k], *tag ? 1 : 0, 0, 0)) return 1;
    }
    cxm_tb[u] = cxm_te[u] = cxm_fb[u] = cxm_fe[u] = cxm_nift;
    return 0;
}
/* the CXIF text of module u into cxm_out: full (types, then prototypes) or the type part only.
   When SYM is non-empty, every prototype identifier equal to SYM is written as ALIAS (the
   symbol-level import rename: `use m::sym as alias`).  Types are never renamed. */
int cxm_text(int u, int full, char *sym, char *alias) {
    char g[CXM_NAMEW]; int k;
    cxm_nout = 0; cxm_out_err = 0;
    k = cxm_cpy(g, cxm_stem[u], CXM_NAMEW);
    while (k > 0) { k = k - 1; if (!cxm_idch(g[k] & 255)) g[k] = '_'; }
    cxm_o("/* CXIF v0 module "); cxm_o(cxm_stem[u]); if (!full) cxm_o(" types");
    if (sym && sym[0]) { cxm_o(" "); cxm_o(sym); cxm_o(" as "); cxm_o(alias); }
    cxm_o(" src-sha256 "); cxm_o(cxm_sha[u]); cxm_o(" -- generated, do not edit */\n");
    cxm_o("#ifndef CXIF_"); cxm_o(g); cxm_o("_"); cxm_o(cxm_sha[u]);
    if (sym && sym[0]) { cxm_o("_"); cxm_o(sym); }
    cxm_o("\n");
    cxm_o("#define CXIF_"); cxm_o(g); cxm_o("_"); cxm_o(cxm_sha[u]);
    if (sym && sym[0]) { cxm_o("_"); cxm_o(sym); }
    cxm_o("\n");
    cxm_on2(cxm_ift + cxm_tb[u], cxm_te[u] - cxm_tb[u]);
    if (full) {
        if (sym && sym[0]) {
            k = 0;
            while (k < cxm_nsym) {
                if (cxm_symu[k] == u && cxm_symk[k] == 0 && cxm_eq(cxm_sym[k], sym))
                    cxm_on_rename(cxm_ift, cxm_symb[k], cxm_syme[k], sym, alias ? alias : "");
                k = k + 1;
            }
        } else {
            cxm_on_rename(cxm_ift, cxm_fb[u], cxm_fe[u], "", "");
        }
    }
    cxm_o("#endif\n");
    if (cxm_out_err) { cxm_start(u, 1); cxm_m("out of memory growing CXM_IFMAX"); return cxm_fail(); }
    return 0;
}
int cxm_outsha(char *hex) {
    cxm_sha256_hex(cxm_out, (size_t)cxm_nout, hex);
    return 0;
}
/* finish a renamed-body path at out[p]: <sha16 of cxm_out>.cx, so the name follows the bytes
   (no fixed name shared between concurrent invocations) */
int cxm_bodyname(char *out, int p) {
    char hex[65]; int k;
    cxm_outsha(hex);
    k = 0; while (k < 16) { out[p] = hex[k]; p = p + 1; k = k + 1; }
    out[p] = '.'; out[p + 1] = 'c'; out[p + 2] = 'x'; out[p + 3] = 0;
    return 0;
}
static int cxm_memory_plan;
static int cxm_cache_owned;
static int cxm_cache_seq;

/* decimal V at D (NUL-terminated); returns the digit count */
static int cxm_ud(char *d, unsigned long v) {
    char r[24]; int n = 0; int k = 0;
    do { r[n] = (char)('0' + v % 10); v = v / 10; n = n + 1; } while (v > 0);
    while (n > 0) { n = n - 1; d[k] = r[n]; k = k + 1; }
    d[k] = 0;
    return k;
}

/* 1 when D names a file-system root: "", "/", "//", "C:", "C:\", "\\" (trailing separators ignored) */
static int cxm_rootdir(char *d) {
    int n = 0;
    while (d[n]) n = n + 1;
    while (n > 0 && (d[n - 1] == '/' || d[n - 1] == '\\')) n = n - 1;
    return n == 0 || (n == 2 && d[1] == ':');
}
/* the temp directory: $TMPDIR, then %TEMP% and %TMP% (Windows), then /tmp; a value naming a
   file-system root is skipped, so nothing is ever created directly in a root */
static char *cxm_tmpdir(void) {
    char *names[3]; char *td; int k = 0;
    names[0] = "TMPDIR"; names[1] = "TEMP"; names[2] = "TMP";
    while (k < 3) {
        td = getenv(names[k]);
        if (td && td[0] && !cxm_rootdir(td)) return td;
        k = k + 1;
    }
    return "/tmp";
}
/* 1 when cxm_out equals the bytes of PATH (a short or torn file is a miss) */
static int cxm_same(char *path) {
    int n = cxm_rd_cmp(path);
    int k = 0;
    if (n != cxm_nout) return 0;
    while (k < n && cxm_cmp_dyn[k] == cxm_out[k]) k = k + 1;
    return k == n;
}
/* make the per-user cache directory DIR (0700) and, once per process, prove the invoking user owns it:
   a probe file created inside must have the directory's owner (another user's directory is refused) */
static int cxm_cache_dir(char *dir, char *probe) {
    struct stat ds; struct stat ps; int k;
    if (mkdir(dir, 0700) != 0 && cxm_stat_errno() != EEXIST) return 1;
    if (stat(dir, &ds) != 0 || !S_ISDIR(ds.st_mode)) return 1;
    if (cxm_cache_owned) return 0;
    k = cxm_cpy(probe, dir, CXM_PATHW - 40);
    k = k + cxm_cpy(probe + k, "/.owner-", 9);
    k = k + cxm_ud(probe + k, (unsigned long)getpid());
    probe[k] = 0;
    if (cxm_wr(probe, "", 0)) return 1;
    k = stat(probe, &ps) != 0 || ps.st_uid != ds.st_uid;
    unlink(probe);
    if (k) return 1;
    cxm_cache_owned = 1;
    return 0;
}
/* write cxm_out to $TMPDIR/ua-cxif-<user>/<sha16>.h unless that file already holds these bytes;
   the bytes go to a per-process temp file first and are renamed into place */
int cxm_put(char *path) {
    char hex[65]; char tmp[CXM_PATHW]; char *td; char *usr; int p; int k; int d; char ch;
    cxm_outsha(hex);
    td = cxm_tmpdir();
    usr = getenv("USER");
    if (usr == 0 || usr[0] == 0) usr = getenv("LOGNAME");
    if (usr == 0 || usr[0] == 0) usr = getenv("USERNAME");
    if (usr == 0 || usr[0] == 0) usr = "u0";
    p = cxm_cpy(path, td, CXM_PATHW - 60);
    k = cxm_cpy(path + p, "/ua-cxif-", 12); p = p + k;
    k = 0;
    while (usr[k] != 0 && k < 16) {
        ch = usr[k];
        if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
            (ch >= '0' && ch <= '9') || ch == '_' || ch == '-') {
            path[p] = ch; p = p + 1;
        }
        k = k + 1;
    }
    path[p] = 0; d = p;
    path[p] = '/'; p = p + 1;
    k = 0; while (k < 16) { path[p] = hex[k]; p = p + 1; k = k + 1; }
    path[p] = '.'; path[p + 1] = 'h'; path[p + 2] = 0;
    if (cxm_memory_plan) {   /* the host captures the bytes; nothing reaches the file system */
        if (cxm_wr(path, cxm_out, cxm_nout)) { cxm_start(0 - 1, 0); cxm_m("cannot write the interface "); cxm_m(path); return cxm_fail(); }
        return 0;
    }
    path[d] = 0;
    k = cxm_cache_dir(path, tmp);
    if (k) { cxm_start(0 - 1, 0); cxm_m("cannot use the interface cache directory "); cxm_m(path); cxm_m(" (it must be a directory the invoking user owns)"); return cxm_fail(); }
    path[d] = '/';
    cxm_dep('G', path, 0, 0);
    if (cxm_same(path)) return 0;
    k = cxm_cpy(tmp, path, CXM_PATHW - 40);
    tmp[k] = '.'; k = k + 1;
    k = k + cxm_ud(tmp + k, (unsigned long)getpid());
    tmp[k] = '.'; k = k + 1;
    cxm_cache_seq = cxm_cache_seq + 1;
    k = k + cxm_ud(tmp + k, (unsigned long)cxm_cache_seq);
    k = k + cxm_cpy(tmp + k, ".tmp", 5);
    tmp[k] = 0;
    if (cxm_wr(tmp, cxm_out, cxm_nout)) { unlink(tmp); cxm_start(0 - 1, 0); cxm_m("cannot write the interface "); cxm_m(tmp); return cxm_fail(); }
    /* rename replaces the entry atomically; a host whose rename keeps an existing target (Windows) succeeds
       when that target already holds these bytes, else the stale entry is removed and the rename retried */
    if (rename(tmp, path) == 0) return 0;
    if (cxm_same(path)) { unlink(tmp); return 0; }
    unlink(path);
    if (rename(tmp, path) == 0 || cxm_same(path)) { unlink(tmp); return 0; }
    unlink(tmp);
    cxm_start(0 - 1, 0); cxm_m("cannot write the interface "); cxm_m(path);
    return cxm_fail();
}
/* atomically write cxm_out to path: skip if path already has the same bytes, else
   exclusively create a per-process temp file (O_CREAT|O_EXCL) in the same directory
   and rename into place without ever unlinking an existing path first */
static int cxm_put_atomic(char *path) {
    char tmp[CXM_PATHW]; int k; int fd = -1; int tries = 0; int off = 0;
    if (cxm_memory_plan) return cxm_wr(path, cxm_out, cxm_nout) ? 1 : 0;
    if (cxm_same(path)) return 0;
    while (tries < 32) {
        k = cxm_cpy(tmp, path, CXM_PATHW - 40);
        tmp[k] = '.'; k = k + 1;
        k = k + cxm_ud(tmp + k, (unsigned long)getpid());
        tmp[k] = '.'; k = k + 1;
        cxm_cache_seq = cxm_cache_seq + 1;
        k = k + cxm_ud(tmp + k, (unsigned long)cxm_cache_seq);
        k = k + cxm_cpy(tmp + k, ".tmp", 5);
        tmp[k] = 0;
        fd = open(tmp, O_WRONLY | O_CREAT | O_EXCL, 0600);
        if (fd >= 0) break;
        if (errno != EEXIST) return 1;
        tries = tries + 1;
    }
    if (fd < 0) return 1;
    while (off < cxm_nout) {
        long w = (long)write(fd, cxm_out + off, (size_t)(cxm_nout - off));
        if (w <= 0) { close(fd); unlink(tmp); return 1; }
        off = off + (int)w;
    }
    if (close(fd) != 0) { unlink(tmp); return 1; }
    if (rename(tmp, path) == 0) return 0;
    if (cxm_same(path)) { unlink(tmp); return 0; }
    unlink(tmp);
    return 1;
}
/* write a body-symbol-renamed copy of module v: "#define SYM ALIAS" then the original
   source, to a fresh temp file; returns the path in OUT (0 on failure).  The rename is a
   macro, so the function definition, its recursive calls and any static use of SYM all
   change symbol together. */
int cxm_rewrite(int v, char *sym, char *alias, char *out) {
    char *td; int n; int k; int p;
    n = cxm_rd_cmp(cxm_arg[v]);
    if (n < 0) return 1;
    td = cxm_tmpdir();
    p = cxm_cpy(out, td, CXM_PATHW - 40);
    k = cxm_cpy(out + p, "/ua-bodysrc-", 12); p = p + k;
    cxm_nout = 0; cxm_out_err = 0;
    if (sym && sym[0]) {
        if (alias && alias[0]) { cxm_o("#define "); cxm_o(sym); cxm_o(" "); cxm_o(alias); cxm_o("\n"); }
        /* every other exported function of v gets a per-symbol unique name, so the
           functions not imported by this symbol-level use do not clash at link time. */
        k = 0;
        while (k < cxm_nsym) {
            if (cxm_symu[k] == v && cxm_symk[k] == 0 && !cxm_eq(cxm_sym[k], sym)) {
                cxm_o("#define "); cxm_o(cxm_sym[k]); cxm_o(" ua_sym_"); cxm_od(k); cxm_o("\n");
            }
            k = k + 1;
        }
    }
    cxm_on2(cxm_cmp_dyn, n);
    if (cxm_out_err) { cxm_start(v, 1); cxm_m("out of memory growing CXM_IFMAX"); return cxm_fail(); }
    cxm_bodyname(out, p);
    return cxm_put_atomic(out);
}
int cxm_rewrite_multi(int u, int v, char *out) {
    char *td; int n; int k; int p;
    n = cxm_rd_cmp(cxm_arg[v]);
    if (n < 0) return 1;
    td = cxm_tmpdir();
    p = cxm_cpy(out, td, CXM_PATHW - 40);
    k = cxm_cpy(out + p, "/ua-bodysrc-", 12); p = p + k;
    cxm_nout = 0; cxm_out_err = 0;
    k = 0;
    while (k < cxm_nuse[u]) {
        if (cxm_use[u][k] == v && cxm_usym[u][k][0]) {
            if (cxm_ualias[u][k][0]) {
                cxm_o("#define "); cxm_o(cxm_usym[u][k]); cxm_o(" "); cxm_o(cxm_ualias[u][k]); cxm_o("\n");
            }
        }
        k = k + 1;
    }
    k = 0;
    while (k < cxm_nsym) {
        int imported = 0, z = 0;
        if (cxm_symu[k] == v && cxm_symk[k] == 0) {
            while (z < cxm_nuse[u]) {
                if (cxm_use[u][z] == v && cxm_usym[u][z][0] && cxm_eq(cxm_usym[u][z], cxm_sym[k])) { imported = 1; break; }
                z = z + 1;
            }
            if (!imported) { cxm_o("#define "); cxm_o(cxm_sym[k]); cxm_o(" ua_sym_"); cxm_od(k); cxm_o("\n"); }
        }
        k = k + 1;
    }
    cxm_on2(cxm_cmp_dyn, n);
    if (cxm_out_err) { cxm_start(v, 1); cxm_m("out of memory growing CXM_IFMAX"); return cxm_fail(); }
    cxm_bodyname(out, p);
    return cxm_put_atomic(out);
}
int cxm_srcsha(int u) {
    char hex[65];
    cxm_sha256_hex(cxm_src, (size_t)cxm_nsrc, hex);
    cxm_cpyn(cxm_sha[u], hex, 16, 17);
    return 0;
}
/* depth-first over `use`: a back edge is a cycle (named), the post-order is the dependency order */
int cxm_dfs(int u) {
    int k; int v; int j;
    cxm_color[u] = 1; cxm_stk[cxm_nstk] = u; cxm_nstk = cxm_nstk + 1;
    k = 0;
    while (k < cxm_nuse[u]) {
        v = cxm_use[u][k];
        if (cxm_color[v] == 1) {
            cxm_start(0 - 1, 0); cxm_m("module cycle: ");
            j = 0; while (cxm_stk[j] != v) j = j + 1;
            while (j < cxm_nstk) { cxm_m(cxm_name[cxm_stk[j]]); cxm_m(" -> "); j = j + 1; }
            cxm_m(cxm_name[v]);
            return cxm_fail();
        }
        if (cxm_color[v] == 0) { if (cxm_dfs(v)) return 1; }
        k = k + 1;
    }
    cxm_nstk = cxm_nstk - 1; cxm_color[u] = 2;
    cxm_topo[cxm_ntopo] = u; cxm_ntopo = cxm_ntopo + 1;
    return 0;
}
int cxm_samebytes(int a, int b) {
    int n; int k;
    if (cxm_symb[a] < 0 || cxm_symb[b] < 0) return 0; /* cxm_innernames has no text to compare */
    n = cxm_syme[a] - cxm_symb[a];
    if (n != cxm_syme[b] - cxm_symb[b]) return 0;
    k = 0; while (k < n && cxm_ift[cxm_symb[a] + k] == cxm_ift[cxm_symb[b] + k]) k = k + 1;
    return k == n;
}
/* 1 when unit w uses module v importing only SYM under an alias, or all under one of the module (so SYM is renamed away and does not clash) */
int cxm_aliased(int w, int v, char *sym) {
    int k;
    k = 0;
    while (k < cxm_nuse[w]) {
        if (cxm_use[w][k] == v && cxm_ualias[w][k][0] && (cxm_isqual(w, k) || cxm_eq(cxm_usym[w][k], sym))) return 1;
        k = k + 1;
    }
    return 0;
}
/* 1 when unit w imports symbol SYM of module v: w is v itself, or w directly uses
   v (full import, or a symbol-level import that names SYM), or w reaches v
   transitively (a transitive symbol-level filter is not tracked). */
int cxm_imports(int w, int v, char *sym) {
    int k, direct = 0;
    if (w == v) return 1;
    k = 0;
    while (k < cxm_nuse[w]) {
        if (cxm_use[w][k] == v) {
            if (!cxm_usym[w][k][0] && !cxm_isqual(w, k)) return 1;
            if (cxm_eq(cxm_usym[w][k], sym)) return 1;
            direct = 1;
        }
        k = k + 1;
    }
    return !direct && cxm_reach[w][v];
}
/* 1 when module v has the public function NAME */
static int cxm_hasfn(int v, char *name) {
    int i = cxm_hd[cxm_hv(name)];
    while (i) {
        i = i - 1;
        if (cxm_symu[i] == v && cxm_symk[i] == 0 && cxm_eq(cxm_sym[i], name)) return 1;
        i = cxm_hn[i];
    }
    return 0;
}
/* 1 when unit w uses module v itself; whole: with every public name */
static int cxm_direct(int w, int v, int whole) {
    int k = 0;
    while (k < cxm_nuse[w]) { if (cxm_use[w][k] == v && (!whole || (!cxm_usym[w][k][0] && !cxm_isqual(w, k)))) return 1; k = k + 1; }
    return 0;
}
/* 1 when the program defines a function NAME outside the modules */
static int cxm_ownfn(char *name) {
    int i = cxm_hd[cxm_hv(name)];
    while (i) { i = i - 1; if (cxm_symk[i] == 2 && cxm_eq(cxm_sym[i], name)) return 1; i = cxm_hn[i]; }
    return 0;
}
/* 1 when the program has a function NAME of its own beside that of module v: a unit calls the one of v by an alias, and no
   unit that defines the other takes v with that name */
static int cxm_beside(int v, char *name) {
    int i = cxm_hd[cxm_hv(name)], w = 0;
    if (!cxm_ownfn(name)) return 0;
    while (i) { i = i - 1; if (cxm_symk[i] == 2 && cxm_eq(cxm_sym[i], name) && cxm_usesfn(cxm_symu[i], v, name)) return 0; i = cxm_hn[i]; }
    while (w < cxm_n) { if (cxm_aliased(w, v, name)) return 1; w = w + 1; }
    return 0;
}
/* 1 when the function NAME of module v belongs to that module alone and other units reach it only by cxm_fn_home: a unit
   names the functions of v one by one, and has no use of this one without an alias, or the program has one beside it.  The
   program may then have another function of that name. */
int cxm_alone(int v, char *name) {
    int w;
    if (!cxm_named || v < 0 || v >= cxm_n) return 0;
    w = cxm_namer[v] - 1;
    return w >= 0 && cxm_hasfn(v, name) && (!cxm_usesfn(w, v, name) || cxm_beside(v, name));
}
/* cx_main.cx makes one word of q::name in a file that has `use a as q`: the two around U+2237, which no identifier of a
   program may contain.  A word that a macro brings to another file is _, the number of the module and the name instead. */
#define CXM_COLONS "\xE2\x88\xB7"
/* the module of an alias that is the N characters at S in unit w; S 0: of any; or -1 */
int cxm_module_alias(int w, const char *s, int n) {
    int k = 0;
    while (w >= 0 && w < cxm_n && k < cxm_nuse[w]) {
        if (cxm_isqual(w, k) && (!s || cxm_eqn((char *)s, n, cxm_ualias[w][k]))) return cxm_use[w][k];
        k = k + 1;
    }
    return -1;
}
/* the module in the word NAME of unit w, with the name behind it in *REST, or -1 */
int cxm_qualified(int w, const char *name, const char **rest) {
    int k = 0, v = 0;
    while (name[k] && !cxm_eqn((char *)name + k, 3, CXM_COLONS)) k = k + 1;
    if (!name[k]) return -1;
    *rest = name + k + 3;
    if (k != 1 || name[0] != '_' || **rest < '0' || **rest > '9') return cxm_module_alias(w, name, k);
    while (**rest >= '0' && **rest <= '9') { v = v * 10 + (**rest - '0'); *rest = *rest + 1; }
    *rest = *rest + 3;
    return v;
}
/* 1 when module v keeps the function NAME to itself, or has a static function or object of that name */
int cxm_private_fn(int u, char *nm);
static int cxm_keeps(int v, char *name) {
    int i = cxm_hd[cxm_hv(name)];
    while (i) { i = i - 1; if (cxm_symu[i] == v && cxm_symk[i] < 0 && cxm_eq(cxm_sym[i], name)) return 1; i = cxm_hn[i]; }
    return cxm_private_fn(v, name) != 0;
}
/* 1 for the word that the body of a macro of a module has for a name of that module, _::NUMBER::NAME, which no source can write */
static int cxm_inbody(char *name) { return name[0] == '_' && cxm_eqn(name + 1, 3, CXM_COLONS) && name[4] >= '0' && name[4] <= '9'; }
/* The module of the function that NAME means in unit w, with its name there in *REAL, or -1 when it is no alias and no
   function of one module alone. */
int cxm_fn_home(int w, char *name, char **real) {
    int k, v;
    const char *rest;
    if (!cxm_named || w < 0 || w >= cxm_n) return -1;
    v = cxm_qualified(w, name, &rest);
    if (v >= 0) { *real = (char *)rest; return cxm_hasfn(v, *real) || (cxm_inbody(name) && cxm_keeps(v, *real)) ? v : -1; }
    k = 0;
    while (k < cxm_nuse[w]) {
        if (cxm_usym[w][k][0] && cxm_ualias[w][k][0] && cxm_eq(cxm_ualias[w][k], name)) { *real = cxm_usym[w][k]; return cxm_use[w][k]; }
        k = k + 1;
    }
    *real = name;
    k = 0;
    while (k < cxm_nuse[w]) {
        v = cxm_use[w][k];
        if (!cxm_isqual(w, k) && (!cxm_usym[w][k][0] || cxm_eq(cxm_usym[w][k], name)) && cxm_alone(v, name)) return v;
        k = k + 1;
    }
    if (cxm_ownfn(name)) return -1;
    v = 0;
    while (v < cxm_n) { if (cxm_reach[w][v] && !cxm_direct(w, v, 0) && cxm_alone(v, name)) return v; v = v + 1; }
    return -1;
}
/* The same for a name that a C file only declares, in which no use can stand: the function that NAME means by the uses of
   any unit.  -2 when it means two functions, which is said here if SAY. */
int cxm_alias_home(char *name, char **real, int say) {
    int u = 0, k, v, home = -1, at = 0, line = 0;
    char *a, *s;
    if (!cxm_named) return -1;
    while (u < cxm_n) {
        k = 0;
        while (k < cxm_nuse[u]) {
            v = cxm_use[u][k]; a = cxm_ualias[u][k]; s = cxm_usym[u][k];
            if (cxm_isqual(u, k)) a = s; /* the function itself keeps its name */
            if (!a[0] && !s[0]) s = name;
            if (a[0] && !cxm_hasfn(v, s)) { k = k + 1; continue; } /* of a type */
            if (!cxm_eq(a[0] ? a : s, name) || (!a[0] && !cxm_alone(v, name))) { k = k + 1; continue; }
            if (home >= 0 && (v != home || !cxm_eq(s, *real))) {
                if (!say) return -2;
                cxm_start(u, cxm_uline[u][k]); cxm_m("a C file calls "); cxm_m(name); cxm_m(", which is "); cxm_m(cxm_name[v]);
                cxm_m("::"); cxm_m(s); cxm_m(" here and "); cxm_m(cxm_name[home]); cxm_m("::"); cxm_m(*real);
                cxm_m(" at "); cxm_m(cxm_arg[at]); cxm_m(":"); cxm_md(line); cxm_fail();
                return -2;
            }
            home = v; *real = s; at = u; line = cxm_uline[u][k];
            k = k + 1;
        }
        u = u + 1;
    }
    return home;
}
/* the name in KEY, which for a tag has its keyword before it */
static char *cxm_bare(char *key) {
    int k = 0;
    while (key[k] && key[k] != ' ') k = k + 1;
    return key[k] ? key + k + 1 : key;
}
/* module v shows the type, enumeration constant or macro NAME to a use of that name: it lists it, or has no list and declares
   the type; macro: only a macro */
static int cxm_shows(int v, char *name, int macro) {
    int i = 0;
    while (i < cxm_nsym) {
        if (cxm_symu[i] == v && (cxm_symk[i] == 4 || (!macro && (cxm_symk[i] > 4 || (cxm_symk[i] == 1 && !cxm_haslist[v])))) &&
            cxm_eq(cxm_bare(cxm_sym[i]), name)) return 1;
        i = i + 1;
    }
    return 0;
}
int cxm_private_fn(int u, char *name);
/* module v gives NAME to the files that use it; one without a list may have a constant or a macro that is not known here */
int cxm_public(int v, const char *name) {
    return cxm_hasfn(v, (char *)name) || cxm_shows(v, (char *)name, 0) || (!cxm_haslist[v] && !cxm_private_fn(v, (char *)name));
}
static int cxm_declares(int v, char *name, int j);
/* 1 when module v has NAME at file scope, listed or not: a function, type, constant, static object, or a macro that it lists */
int cxm_names(int v, const char *name) {
    char *s = (char *)name;
    return cxm_hasfn(v, s) || cxm_shows(v, s, 0) || cxm_keeps(v, s) || cxm_declares(v, s, 0);
}
/* The text of module v itself declares NAME, which is no function that it keeps to itself; with J 1 it is a tag. */
static int cxm_declares(int v, char *name, int j) {
    static char *const word[] = {"", "struct ", "union ", "enum "};
    char *key; int i;
    while (j < 4) {
        key = j ? cxm_keeptag(word[j], cxm_len(word[j]) - 1, name, cxm_len(name)) : name;
        i = cxm_hd[cxm_hv(key)];
        while (i) { i = i - 1; if (cxm_symu[i] == v && cxm_symk[i] >= 0 && cxm_symk[i] != 3 && cxm_eq(cxm_sym[i], key)) return 1; i = cxm_hn[i]; }
        j = j + 1;
    }
    return 0;
}
/* An alias is an identifier that means one thing in its unit. */
static int cxm_aliaschk(int u, int k) {
    int type = !cxm_hasfn(cxm_use[u][k], cxm_usym[u][k]); /* or an enumeration constant */
    static char *const keyword[] = {"break", "case", "continue", "default", "do", "else", "for", "goto", "if", "return", "switch",
        "while", "_Alignas", "_Alignof", "_Atomic", "_Generic", "_Static_assert", "__asm", "__asm__", "__typeof", "__typeof__",
        "__alignof", "__alignof__", "__attribute", "__attribute__", "__signed"}; /* those that cxm_kw does not know */
    char *a = cxm_ualias[u][k]; int i, qual = cxm_isqual(u, k), bad = (a[0] >= '0' && a[0] <= '9') || cxm_kw(a, cxm_len(a));
    i = 0; while (a[i]) { if (!cxm_idch(a[i] & 255)) bad = 1; i = i + 1; }
    i = 0; while (i < (int)(sizeof keyword / sizeof keyword[0])) { if (cxm_eq(a, keyword[i])) bad = 1; i = i + 1; }
    if (bad) { cxm_start(u, cxm_uline[u][k]); cxm_m("bad alias \""); cxm_m(a); cxm_m("\""); return cxm_fail(); }
    i = 0;
    while (i < cxm_nuse[u]) {
        int v = cxm_use[u][i], same = v == cxm_use[u][k];
        char *s = cxm_usym[u][i], *b = cxm_ualias[u][i];
        if (qual != cxm_isqual(u, i)) { i = i + 1; continue; } /* the alias of a module stands before a :: only */
        if (i < k && cxm_eq(b, a) && !(same && cxm_eq(s, cxm_usym[u][k]))) {
            cxm_start(u, cxm_uline[u][k]); cxm_m("alias "); cxm_m(a); cxm_m(" is that of "); cxm_m(cxm_name[v]); if (!qual) cxm_m("::"); cxm_m(s);
            cxm_m(" at line "); cxm_md(cxm_uline[u][i]); return cxm_fail();
        }
        if (qual) { i = i + 1; continue; }
        if (!b[0] && (!s[0] || cxm_eq(s, a)) && cxm_hasfn(v, a) && !(same && cxm_eq(a, cxm_usym[u][k]))) {
            cxm_start(u, cxm_uline[u][k]); cxm_m("alias "); cxm_m(a); cxm_m(" is a function of "); cxm_m(cxm_name[v]);
            cxm_m(", used at line "); cxm_md(cxm_uline[u][i]); return cxm_fail();
        }
        if (type && !b[0] && (!s[0] || cxm_eq(s, a)) && cxm_shows(v, a, 0) && !(same && cxm_eq(a, cxm_usym[u][k]))) {
            cxm_start(u, cxm_uline[u][k]); cxm_m("alias "); cxm_m(a); cxm_m(" is a name of "); cxm_m(cxm_name[v]);
            cxm_m(", used at line "); cxm_md(cxm_uline[u][i]); return cxm_fail();
        }
        i = i + 1;
    }
    if (qual) return 0;
    i = 0;
    while (type && i < cxm_nsym) {
        if (cxm_symu[i] == u && cxm_symk[i] == 1 && cxm_eq(cxm_bare(cxm_sym[i]), a)) {
            cxm_start(u, cxm_syml[i]); cxm_m(a); cxm_m(" is the alias of "); cxm_m(cxm_name[cxm_use[u][k]]); cxm_m("::"); cxm_m(cxm_usym[u][k]);
            cxm_m(" at line "); cxm_md(cxm_uline[u][k]); return cxm_fail();
        }
        i = i + 1;
    }
    i = cxm_hd[cxm_hv(a)];
    while (i) {
        i = i - 1;
        if (cxm_symu[i] == u && cxm_symk[i] != 1 && cxm_symk[i] < 4 && cxm_eq(cxm_sym[i], a)) {
            cxm_start(u, cxm_syml[i]); cxm_m(a); cxm_m(" is the alias of "); cxm_m(cxm_name[cxm_use[u][k]]); cxm_m("::"); cxm_m(cxm_usym[u][k]);
            cxm_m(" at line "); cxm_md(cxm_uline[u][k]); return cxm_fail();
        }
        i = cxm_hn[i];
    }
    return 0;
}
/* A name of module v that no function has, or that a tag has too: the two live in name spaces of their own. */
static int cxm_hastype(int v, char *name) { return !cxm_hasfn(v, name) || cxm_declares(v, name, 1); }
/* The module of the type or enumeration constant that the alias NAME is in unit w, with its name there in *REAL, or -1. */
int cxm_type_home(int w, char *name, char **real) {
    int k = 0;
    const char *rest;
    int v = cxm_qualified(w, name, &rest);
    if (v >= 0) { *real = (char *)rest; return cxm_hastype(v, *real) && (cxm_inbody(name) ? cxm_declares(v, *real, 0) : cxm_public(v, rest)) ? v : -1; }
    while (k < cxm_nuse[w]) {
        if (cxm_usym[w][k][0] && cxm_ualias[w][k][0] && cxm_eq(cxm_ualias[w][k], name) && cxm_hastype(cxm_use[w][k], cxm_usym[w][k])) {
            *real = cxm_usym[w][k]; return cxm_use[w][k];
        }
        k = k + 1;
    }
    return -1;
}
/* 1 when unit w has the name of module v only under an alias */
int cxm_renamed(int w, int v, char *name) {
    return cxm_aliased(w, v, name) && !cxm_usesfn(w, v, name) && (!cxm_hidden(w, v, name) || cxm_declares(v, name, 0));
}
/* a symbol-level use must name something its module exports (CX-U-2); a macro takes no alias */
int cxm_usechk(void) {
    int u; int k; int i; int v;
    u = 0;
    while (u < cxm_n) {
        k = 0;
        while (k < cxm_nuse[u]) {
            if (cxm_usym[u][k][0]) {
                v = cxm_use[u][k]; i = !cxm_hasfn(v, cxm_usym[u][k]);
                if (!i && cxm_ualias[u][k][0] && cxm_declares(v, cxm_usym[u][k], 1)) cxm_ntalias = cxm_ntalias + 1;
                if (i && cxm_shows(v, cxm_usym[u][k], 0)) {
                    if (cxm_ualias[u][k][0]) {
                        if (cxm_shows(v, cxm_usym[u][k], 1)) {
                            cxm_start(u, cxm_uline[u][k]); cxm_m(cxm_usym[u][k]); cxm_m(" of "); cxm_m(cxm_name[v]);
                            cxm_m(" is a macro and takes no alias: use "); cxm_m(cxm_name[v]); cxm_m(" as q and write q::"); cxm_m(cxm_usym[u][k]); return cxm_fail();
                        }
                        cxm_ntalias = cxm_ntalias + 1;
                    }
                } else if (i) {
                    if (cxm_missing(v, cxm_arg[u], cxm_uline[u][k], "", cxm_usym[u][k], CXM_MISS_USE)) return 1;
                    k = k + 1; continue;
                }
                if (cxm_ualias[u][k][0] && cxm_aliaschk(u, k)) return 1;
            } else if (cxm_isqual(u, k)) {
                if (cxm_separate) { cxm_start(u, cxm_uline[u][k]); cxm_m("a module takes an alias in cx only"); return cxm_fail(); }
                if (cxm_aliaschk(u, k)) return 1;
                cxm_ntalias = cxm_ntalias + 1; cxm_nqual = cxm_nqual + 1;
            }
            k = k + 1;
        }
        u = u + 1;
    }
    return cxm_missed();
}
/* module v, which declares the type KEY (a tag with its keyword), shows it to other files: it lists the name or has no list */
static int cxm_typepub(int v, char *key) {
    int i;
    if (!cxm_haslist[v]) return !cxm_hasinner(v, key, 1); /* else a file is told only when it uses the name */
    key = cxm_bare(key);
    i = cxm_hd[cxm_hv(key)];
    while (i) {
        i = i - 1;
        if (cxm_symk[i] >= 4 && cxm_symu[i] == v && cxm_eq(cxm_sym[i], key)) return 1;
        i = cxm_hn[i];
    }
    return 0;
}
/* B10 uses the planner's export table, not the names visible from a particular consumer. */
int cxm_check_export(int u, int function, const char *name) {
    if (function && u >= cxm_rootn) return 0; /* only report functions in explicitly named files */
    if (cxm_lib[u]) {
        if (function) return cxm_iscx[u] && !cxm_cmod[u] && cxm_hasfn(u, (char *)name);
        return cxm_typepub(u, (char *)name);
    }
    if (!cxm_module_decl[u]) return 0;
    if (!cxm_lists[u]) return 1;
    for (char **p = cxm_check_names[u]; p && *p; p++)
        if (cxm_eq(*p, (char *)name)) return 1;
    return 0;
}
/* What the enumeration constant NAME of module v is in unit w, which reaches v: 1 v keeps it to itself, 3 public.  When a module OTHER
   gives w a function of that name: 2 instead of 1, and instead of 3 it is 4 if w uses v with the name too, else 5.  0 when w is not concerned. */
int cxm_constant_standing(int w, int v, char *name, const char **other) {
    int k = 0, given = 0, both = 0;
    if (!cxm_reach[w][v] || cxm_hidden(w, v, name)) return 0;
    while (k < cxm_nuse[w]) {
        int d = cxm_use[w][k];
        if (cxm_usym[w][k][0] && cxm_ualias[w][k][0]) {
            if (d != v && cxm_eq(cxm_ualias[w][k], name) && cxm_hasfn(d, cxm_usym[w][k])) { both = 1; *other = cxm_name[d]; }
        } else if (cxm_usesfn(w, d, name)) {
            if (d == v) given = 1;
            else if (cxm_hasfn(d, name)) { both = 1; *other = cxm_name[d]; }
        }
        k = k + 1;
    }
    if (cxm_haslist[v] && !cxm_typepub(v, name)) return 1 + both;
    return !both ? 3 : given ? 4 : 5;
}
/* the type KEY of units a and b: 1 only a shows it, 2 only b does, 3 neither, 4 both do, 0 one of them does not declare it */
int cxm_type_rank(int a, int b, const char *key) {
    int i, has = 0; char *k = (char *)key;
    i = cxm_hd[cxm_hv(k)];
    while (i) {
        i = i - 1;
        if (cxm_symk[i] == 1 && cxm_eq(cxm_sym[i], k)) has = has | (cxm_symu[i] == a ? 1 : 0) | (cxm_symu[i] == b ? 2 : 0);
        i = cxm_hn[i];
    }
    if (has != 3) return 0;
    a = cxm_typepub(a, k); b = cxm_typepub(b, k);
    if (a && b) return 4;
    return a ? (b ? 0 : 1) : b ? 2 : 3;
}
const char *cxm_unit_module(int u) { return cxm_name[u]; }
/* unit u is a file of the command and lists no exports: such files have the functions of each other without a declaration */
int cxm_open(int u) { return !cxm_lib[u] && !cxm_haslist[u]; }
/* Exports of two C modules with one name: whether they are one type is seen after the preprocessor (cm_twins). */
static int *cxm_twin; static int cxm_ntwin, cxm_twincap;
static int cxm_twins(int a, int b) {
    if (cxm_ntwin + 2 > cxm_twincap) {
        int cap = cxm_twincap ? cxm_twincap * 2 : 64;
        int *grown = realloc(cxm_twin, (size_t)cap * sizeof *grown);
        if (!grown) { cxm_start(-1, 0); cxm_m("out of memory comparing exports"); return cxm_fail(); }
        cxm_twin = grown; cxm_twincap = cap;
    }
    cxm_twin[cxm_ntwin++] = a; cxm_twin[cxm_ntwin++] = b;
    return 0;
}
static int cxm_both(int a, int b) {
    cxm_start(0 - 1, 0); cxm_m(cxm_sym[a]); cxm_m(" exported by both ");
    cxm_m(cxm_name[cxm_symu[a]]); cxm_m(" ("); cxm_m(cxm_arg[cxm_symu[a]]); cxm_m(":"); cxm_md(cxm_syml[a]); cxm_m(") and ");
    cxm_m(cxm_name[cxm_symu[b]]); cxm_m(" ("); cxm_m(cxm_arg[cxm_symu[b]]); cxm_m(":"); cxm_md(cxm_syml[b]); cxm_m(")");
    return cxm_fail();
}
int cxm_collisions(void) {
    int a; int b; int w; int seen; int nb; int i;
    a = 0; cxm_ntwin = 0;
    while (a < cxm_nsym) {
        nb = 0; i = cxm_hd[cxm_hv(cxm_sym[a])];      /* the b > a with a's name, from the chain (highest index first), taken lowest first */
        while (i && i - 1 != a) { if (cxm_eq(cxm_sym[i - 1], cxm_sym[a])) { cxm_cb[nb] = i - 1; nb = nb + 1; } i = cxm_hn[i - 1]; }
        while (nb > 0) {
            nb = nb - 1; b = cxm_cb[nb];
            if (cxm_symu[a] != cxm_symu[b]) {
                if (cxm_symk[a] == 0 && cxm_symk[b] == 0) {
                    w = 0; seen = 0;
                    while (w < cxm_n && !seen) {
                        if (cxm_imports(w, cxm_symu[a], cxm_sym[a]) && cxm_imports(w, cxm_symu[b], cxm_sym[b])) {
                            if (!cxm_aliased(w, cxm_symu[a], cxm_sym[a]) && !cxm_aliased(w, cxm_symu[b], cxm_sym[b])) seen = 1;
                        }
                        w = w + 1;
                    }
                    if (!seen) continue;
                    if (cxm_cmod[cxm_symu[a]] && cxm_cmod[cxm_symu[b]]) { if (cxm_twins(a, b)) return 1; continue; }
                    return cxm_both(a, b);
                }
                if ((cxm_symk[a] == 4 && cxm_symk[b] != 1 && cxm_symk[b] != 3) || (cxm_symk[b] == 4 && cxm_symk[a] != 1 && cxm_symk[a] != 3)) {
                    /* a macro replaces the name of everything else, so another module may not list it for the same file */
                    w = 0; seen = 0;
                    while (w < cxm_n && !seen) {
                        if ((w == cxm_symu[a] || cxm_reach[w][cxm_symu[a]]) && (w == cxm_symu[b] || cxm_reach[w][cxm_symu[b]]) &&
                            !cxm_hidden(w, cxm_symu[a], cxm_sym[a]) && !cxm_hidden(w, cxm_symu[b], cxm_sym[b])) seen = 1;
                        w = w + 1;
                    }
                    if (!seen) continue;
                    if (cxm_symk[a] != 2 && cxm_symk[b] != 2) {
                        return cxm_both(a, b);
                    }
                }
                if ((cxm_symk[a] == 4 && cxm_symk[b] == 2) || (cxm_symk[a] == 2 && cxm_symk[b] == 4) || (cxm_symk[a] == 0 && cxm_symk[b] == 2) || (cxm_symk[a] == 2 && cxm_symk[b] == 0)) {
                    int d; int x; d = cxm_symk[a] == 2 ? a : b; x = cxm_symk[a] == 2 ? b : a;
                    if (cxm_symk[x] == 0 && cxm_beside(cxm_symu[x], cxm_sym[x])) continue;
                    if (cxm_symk[x] == 4 && cxm_hidden(cxm_symu[d], cxm_symu[x], cxm_sym[x])) continue;
                    cxm_start(cxm_symu[d], cxm_syml[d]); cxm_m(cxm_sym[d]); cxm_m(" is exported by "); cxm_m(cxm_name[cxm_symu[x]]); cxm_m(" ("); cxm_m(cxm_arg[cxm_symu[x]]); cxm_m(":"); cxm_md(cxm_syml[x]); cxm_m(")");
                    return cxm_fail();
                }
                if (cxm_symk[a] == 1 && cxm_symk[b] == 1) {
                    char *t = cxm_bare(cxm_sym[a]); int apart = 0;
                    w = 0; seen = 0;
                    while (w < cxm_n && !seen) {
                        if ((w == cxm_symu[a] || cxm_reach[w][cxm_symu[a]]) && (w == cxm_symu[b] || cxm_reach[w][cxm_symu[b]])) {
                            if (cxm_renamed(w, cxm_symu[a], t) || cxm_renamed(w, cxm_symu[b], t)) apart = 1;
                            else seen = 1;
                        }
                        w = w + 1;
                    }
                    if (apart && !seen) cxm_nsplit = cxm_nsplit + 1;
                    /* a type that one of them keeps to itself is told apart where a file uses the name */
                    if (seen && !(cxm_typepub(cxm_symu[a], cxm_sym[a]) && cxm_typepub(cxm_symu[b], cxm_sym[b]))) cxm_nsplit = cxm_nsplit + 1;
                    else if (seen && cxm_cmod[cxm_symu[a]] && cxm_cmod[cxm_symu[b]] && !cxm_eqn(cxm_sym[a], 5, "enum ")) {
                        if (cxm_twins(a, b)) return 1;
                    } else if (seen) {
                        cxm_start(0 - 1, 0); cxm_m("type "); cxm_m(cxm_sym[a]); cxm_m(" from "); cxm_m(cxm_name[cxm_symu[a]]); cxm_m(" and ");
                        cxm_m(cxm_name[cxm_symu[b]]); cxm_m(cxm_samebytes(a, b) ? " is defined twice" : " differ");
                        return cxm_fail();
                    }
                }
            }
        }
        a = a + 1;
    }
    return 0;
}
int cxm_addloc(int u, char *t, int l) {
    int i;
    if (l <= 0) return 0;
    i = 0;
    while (i < cxm_nloc) { if (cxm_eqn(t, l, cxm_locn[i])) return 0; i = i + 1; }
    if (cxm_nloc >= cxm_loccap && cxm_grow_locs(u)) return 1;
    cxm_rec_tag('L'); cxm_rec_str(t, l);
    if (!(cxm_locn[cxm_nloc] = cxm_keepn(t, l))) { cxm_start(u, 1); cxm_m("out of memory keeping a name"); return cxm_fail(); }
    cxm_nloc = cxm_nloc + 1;
    return 0;
}
/* 1 when unit u defines the name or directly uses the module that exports it */
int cxm_sees(int u, char *nm) {
    int i; int k; int v;
    i = 0;
    while (i < cxm_nloc) { if (cxm_eq(cxm_locn[i], nm)) return 1; i = i + 1; }
    k = 0;
    while (k < cxm_nuse[u]) {
        v = cxm_use[u][k];
        if (cxm_isqual(u, k)) { k = k + 1; continue; }
        /* a symbol-level use shows only its symbol, under the alias when it has one: walk that name's chain */
        if (!cxm_usym[u][k][0]) i = cxm_hd[cxm_hv(nm)];
        else if (cxm_eq(cxm_ualias[u][k][0] ? cxm_ualias[u][k] : cxm_usym[u][k], nm)) i = cxm_hd[cxm_hv(cxm_usym[u][k])];
        else i = 0;
        while (i) {
            i = i - 1;
            if ((cxm_symk[i] == 0 || cxm_symk[i] == 4) && cxm_symu[i] == v && cxm_eq(cxm_sym[i], cxm_usym[u][k][0] ? cxm_usym[u][k] : nm)) return 1;
            i = cxm_hn[i];
        }
        k = k + 1;
    }
    return 0;
}
/* kind 0 (module export) or kind 2 (a non-module unit's function). At most one: collisions already refused two. */
int cxm_owner(char *nm, int *ou) {
    int i; int a; int p;                             /* the chain runs from the highest index down: the lowest match wins, as a linear scan would */
    a = 0 - 1; p = 0 - 1;
    i = cxm_hd[cxm_hv(nm)];
    while (i) {
        i = i - 1;
        if (cxm_eq(cxm_sym[i], nm)) { if (cxm_symk[i] == 0 || cxm_symk[i] == 2) a = i; else if (cxm_symk[i] == 3) p = i; }
        i = cxm_hn[i];
    }
    if (a >= 0) { *ou = cxm_symu[a]; return 1; }
    if (p >= 0) { *ou = cxm_symu[p]; return 2; }   /* kind 3: a module's function that is not public */
    return 0;
}
/* NAME is a function that the C module u keeps to itself; known once the module is preprocessed (cxm_isolate) */
int cxm_c_keeps(int u, const char *name) {
    int i = cxm_hd[cxm_hv((char *)name)];
    while (i) { i = i - 1; if (cxm_symu[i] == u && cxm_symk[i] == -2 && cxm_eq(cxm_sym[i], (char *)name)) return 1; i = cxm_hn[i]; }
    return 0;
}
/* 1 when NAME is a function of module u that is not public */
int cxm_private_fn(int u, char *nm) {
    if (!cxm_npriv_fn) return 0;
    int i = cxm_hd[cxm_hv(nm)];
    if (u < 0) {
        while (i) {
            i = i - 1;
            if (cxm_symk[i] == 3 && cxm_eq(cxm_sym[i], nm)) return 1;
            i = cxm_hn[i];
        }
        return 0;
    }
    while (i) {
        i = i - 1;
        if (cxm_symk[i] == 3 && cxm_symu[i] == u && cxm_eq(cxm_sym[i], nm)) return 1;
        i = cxm_hn[i];
    }
    return 0;
}
/* ---- names that a module does not export ---- */
/* One use of the program in PATH:LINE for each name; said: how the program writes it, empty in the message
   for a C module; way: CXM_MISS_*.  They are reported together, one message for each module. */
typedef struct { int owner, line, way, done; char *path, *said, *name; } CxmMiss;
static CxmMiss *cxm_miss;
static int cxm_nmiss, cxm_misscap;
/* the names A and B, called without a declaration, belong to the same modules */
static int cxm_same_owners(char *a, char *b) {
    int i = 0;
    while (i < cxm_n) { if (!cxm_private_fn(i, a) != !cxm_private_fn(i, b)) return 0; i = i + 1; }
    return 1;
}
/* Keep a use for cxm_missed; a name that is there already stays at its first place. */
int cxm_missing(int owner, const char *path, int line, const char *said, const char *name, int way) {
    for (int i = 0; i < cxm_nmiss; i++)
        if (cxm_miss[i].owner == owner && cxm_eq(cxm_miss[i].name, (char *)name)) return 0;
    if (cxm_nmiss == cxm_misscap) {
        int cap = cxm_misscap ? cxm_misscap * 2 : 16;
        CxmMiss *grown = (CxmMiss *)realloc(cxm_miss, (size_t)cap * sizeof *grown);
        if (!grown) { cxm_start(-1, 0); cxm_m("out of memory"); return cxm_fail(); }
        cxm_miss = grown; cxm_misscap = cap;
    }
    int np = cxm_len((char *)path) + 1, ns = cxm_len((char *)said) + 1, nn = cxm_len((char *)name) + 1;
    char *text = (char *)malloc((size_t)(np + ns + nn));
    if (!text) { cxm_start(-1, 0); cxm_m("out of memory"); return cxm_fail(); }
    CxmMiss *m = &cxm_miss[cxm_nmiss++];
    m->owner = owner; m->line = line; m->way = way; m->done = 0;
    m->path = text; m->said = text + np; m->name = text + np + ns;
    memcpy(m->path, path, (size_t)np); memcpy(m->said, said, (size_t)ns); memcpy(m->name, name, (size_t)nn);
    return 0;
}
/* Report what cxm_missing kept and forget it: 1 when there was something. */
int cxm_missed(void) {
    int any = cxm_nmiss > 0;
    for (int i = 0; i < cxm_nmiss; i++) {
        CxmMiss *m = &cxm_miss[i];
        int more = 0, left = 0;
        if (m->done) continue;
        for (int j = i + 1; j < cxm_nmiss; j++) {
            CxmMiss *o = &cxm_miss[j];
            if (!o->done && o->owner == m->owner && (m->way != CXM_MISS_CALL || cxm_same_owners(m->name, o->name))) { o->done = 2; more = more + 1; }
        }
        cxm_start(-1, 0); cxm_m(m->path); cxm_m(":"); cxm_md(m->line);
        if (m->way == CXM_MISS_CALL) cxm_m(more ? ": call to undeclared functions " : ": call to undeclared function ");
        else if (m->way == CXM_MISS_USE) { cxm_m(": module "); cxm_m(cxm_name[m->owner]); cxm_m(" does not export "); }
        else {
            cxm_m(": CXM-module-name");
            if (more) { cxm_m(": "); cxm_m(cxm_name[m->owner]); cxm_m(" does not export "); }
            else {
                cxm_m(m->said[0] ? " " : ": ");
                if (m->said[0] && !cxm_eq(m->said, m->name)) { cxm_m(m->said); cxm_m(": "); }
            }
        }
        cxm_m(m->name);
        for (int j = i + 1; j < cxm_nmiss; j++) {
            CxmMiss *o = &cxm_miss[j];
            int near = cxm_eq(o->path, m->path);
            if (o->done != 2) continue;
            o->done = 1;
            /* the end of the message needs room for the names of the modules */
            if (left || cxm_nmsg + cxm_len(o->name) + (near ? 0 : cxm_len(o->path)) > 1500) { left = left + 1; continue; }
            cxm_m(", "); cxm_m(o->name);
            if (near && o->line == m->line) continue;
            cxm_m(near ? " (line " : " ("); if (!near) { cxm_m(o->path); cxm_m(":"); }
            cxm_md(o->line); cxm_m(")");
        }
        if (left) { cxm_m(" and "); cxm_md(left); cxm_m(" more"); }
        if (m->way == CXM_MISS_USE) { cxm_m(" (used by "); cxm_m(m->path); cxm_m(")"); }
        else if (m->way == CXM_MISS_CALL) {
            cxm_m(" (private to "); cxm_m(cxm_name[m->owner]);
            for (int k = m->owner + 1; k < cxm_n; k++) if (cxm_private_fn(k, m->name)) { cxm_m(" and "); cxm_m(cxm_name[k]); }
            cxm_m(")");
        } else if (!more) { cxm_m(" is not exported by "); cxm_m(cxm_name[m->owner]); }
        cxm_fail();
    }
    while (cxm_nmiss) free(cxm_miss[--cxm_nmiss].path);
    return any;
}
int cxm_base(char *p, char *out) {

    int n; int b;
    n = cxm_len(p); b = n;
    while (b > 0 && p[b - 1] != '/') b = b - 1;
    return cxm_cpy(out, p + b, CXM_NAMEW);
}
int cxm_callerr(int u, int line, char *nm, int owner) {
    char base[CXM_NAMEW]; char who[CXM_NAMEW]; int i; int pub;
    i = 0; pub = 0;
    while (i < cxm_nsym) { if (cxm_symu[i] == owner && (cxm_symk[i] == 0 || cxm_symk[i] == 2) && cxm_eq(cxm_sym[i], nm)) pub = 1; i = i + 1; }
    if (!pub) return cxm_missing(owner, cxm_arg[u], line, "", nm, CXM_MISS_CALL);
    cxm_start(u, line);
    cxm_m("call to undeclared function "); cxm_m(nm); cxm_m(" (declared in ");
    if (cxm_lib[owner] && cxm_name[owner][0]) cxm_m(cxm_name[owner]);
    else { cxm_base(cxm_arg[owner], who); cxm_m(who); }
    cxm_m(", which "); cxm_base(cxm_arg[u], base); cxm_m(base); cxm_m(cxm_hidden(u, owner, nm) ? " uses under an alias)" : " does not use)");
    return cxm_fail();
}
int cxm_isskip(char *t, int l) {
    if (cxm_eqn(t, l, "__attribute__") || cxm_eqn(t, l, "__attribute")) return 1;
    if (cxm_eqn(t, l, "__asm__") || cxm_eqn(t, l, "__asm") || cxm_eqn(t, l, "asm")) return 1;
    if (cxm_eqn(t, l, "__declspec") || cxm_eqn(t, l, "_Alignas")) return 1;
    return 0;
}
int cxm_unitinc;
/* index of the last non-blank byte in s[b..tb), or -1 */
int cxm_backc(char *s, int b, int tb) {
    int p;
    p = tb - 1;
    while (p >= b && (s[p] & 255) <= 32) p = p - 1;
    return p;
}
/* 1 when the previous token is a name that makes `NAME (` a declarator (`type NAME (`), not a statement keyword */
int cxm_declprev(char *s, int b, int p) {
    int q;
    if (p < b || !cxm_idch(s[p] & 255)) return 0;
    q = p;
    while (q > b && cxm_idch(s[q - 1] & 255)) q = q - 1;
    if (s[q] >= '0' && s[q] <= '9') return 0;
    if (cxm_eqn(s + q, p - q + 1, "return") || cxm_eqn(s + q, p - q + 1, "else") || cxm_eqn(s + q, p - q + 1, "case")) return 0;
    if (cxm_eqn(s + q, p - q + 1, "do") || cxm_eqn(s + q, p - q + 1, "goto") || cxm_eqn(s + q, p - q + 1, "sizeof")) return 0;
    return 1;
}
/* 1 when the unit has a quoted or angle #include line (its headers may declare names this scan cannot see) */
int cxm_hasinc(void) {
    int i; int j;
    i = 0;
    while (i < cxm_nsrc) {
        j = i;
        while (j < cxm_nsrc && (cxm_src[j] == ' ' || cxm_src[j] == '\t')) j = j + 1;
        if (j < cxm_nsrc && cxm_src[j] == '#') {
            j = j + 1;
            while (j < cxm_nsrc && (cxm_src[j] == ' ' || cxm_src[j] == '\t')) j = j + 1;
            if (j + 7 <= cxm_nsrc && cxm_eqn(cxm_src + j, 7, "include")) return 1;
        }
        while (i < cxm_nsrc && cxm_src[i] != '\n') i = i + 1;
        i = i + 1;
    }
    return 0;
}
/* the unit with the function NM that unit u calls and cannot see, or -1 */
static int cxm_unseen(int u, char *nm) {
    int owner;
    return cxm_owner(nm, &owner) && owner != u && !cxm_sees(u, nm) ? owner : -1;
}
/* A record has each call once: when unit u sees the first one, it sees the others.  A few names come twice. */
static char cxm_rec_of[256];
static void cxm_rec_call(char *nm) {
    static char *last[256];
    int h = cxm_hv(nm) & 255;
    if (cxm_recu < 0 || (cxm_rec_of[h] && cxm_eq(last[h], nm))) return;
    cxm_rec_of[h] = 1; last[h] = nm;
    cxm_rec_tag('C'); cxm_rec_str(nm, cxm_len(nm));
}
/* one file-scope item. A declaration's function declarator is local. Anything else followed by '(' is a call,
   except a member call (`.NAME(`, `->NAME(`), a `type NAME(` declarator, a `(*NAME)` function pointer, and any
   name in a unit that has an #include. A call whose name some other unit defines, and this unit cannot see, is refused. */
int cxm_scanreg(int u, char *s, int b, int e, int line) {
    int i; int from; int paren; int indecl; int seeneq;
    i = b; from = b; paren = 0; indecl = 0; seeneq = 0;
    while (i < e) {
        int tb; int tl; int after; int look; int line_here;
        i = cxm_tok(s, i, e);
        if (cxm_tokl == 0) break;
        while (from < cxm_tokb) { if (s[from] == '\n') line = line + 1; from = from + 1; }
        tb = cxm_tokb; tl = cxm_tokl; after = i; line_here = line; from = after;
        if (tl == 1 && !cxm_idch(s[tb] & 255)) {
            if (s[tb] == '(') paren = paren + 1;
            else if (s[tb] == ')') { if (paren > 0) paren = paren - 1; }
            else if (s[tb] == '{' || s[tb] == '}') { indecl = 0; seeneq = 0; }
            else if (s[tb] == ';' && paren == 0) { indecl = 0; seeneq = 0; }
            else if (s[tb] == '=' && paren == 0) { seeneq = 1; indecl = 0; }
            continue;
        }
        if (!cxm_idch(s[tb] & 255) || (s[tb] >= '0' && s[tb] <= '9')) continue;
        if (paren == 0 && !indecl && !seeneq && cxm_declword(s + tb, tl)) { indecl = 1; continue; }
        look = cxm_tok(s, after, e);
        if (cxm_tokl == 0) break;
        if (cxm_tokl == 1 && s[cxm_tokb] == ')') {
            int p1; int p2;
            p1 = cxm_backc(s, b, tb);
            if (p1 >= b && s[p1] == '*') {
                p2 = cxm_backc(s, b, p1);
                if (p2 >= b && s[p2] == '(' && cxm_addloc(u, s + tb, tl)) return 1;
            }
        }
        if (cxm_tokl == 1 && s[cxm_tokb] == '(' && cxm_isskip(s + tb, tl)) {
            i = cxm_skipgrp(s, look, e); from = after; continue;
        }
        if (cxm_tokl == 1 && s[cxm_tokb] == '(') {
            if (indecl && paren == 0 && !seeneq) { if (cxm_addloc(u, s + tb, tl)) return 1; }
            else if (!cxm_ismac(s + tb, tl)) {
                char *nm = cxm_keepx(s + tb, tl); int pc;
                pc = cxm_backc(s, b, tb);
                if (pc > b && s[pc] == ':' && s[pc - 1] == ':') { i = cxm_tokb; from = after; continue; } /* q::name: the front end knows */
                if (pc >= b && (s[pc] == '.' || (s[pc] == '>' && pc > b && s[pc - 1] == '-'))) { i = cxm_tokb; from = after; continue; }
                if (cxm_declprev(s, b, pc)) { if (cxm_addloc(u, nm, tl)) return 1; i = cxm_tokb; from = after; continue; }
                if (cxm_unitinc) { i = cxm_tokb; from = after; continue; }
                cxm_rec_call(nm);
                int owner = cxm_unseen(u, nm);
                if (owner >= 0) { cxm_callerr(u, line_here, nm, owner); cxm_badcalls = 1; }
            }
            i = cxm_tokb; from = after; continue;
        }
        i = cxm_tokb; from = after;
    }
    return 0;
}
static int cxu_includes(int u, int say);
static int cxm_nohold(int u) { cxm_start(u, 1); cxm_m("out of memory for the module scan"); return cxm_fail(); }
/* copy the tables of the scan to P (SAVE) or back from P; the size.  A table never shrinks, so what it held still fits. */
static size_t cxm_tables(char *p, int save) {
    size_t i4 = sizeof(int), ni = (size_t)cxm_nitem, nm = (size_t)cxm_nmac, ne = (size_t)cxm_nexp, at = 0;
    struct { void *p; size_t n; } t[] = {
        {cxm_ib, ni * i4}, {cxm_ie, ni * i4}, {cxm_ibody, ni * i4}, {cxm_iline, ni * i4}, {cxm_icond, ni * i4},
        {cxm_mac, nm * sizeof(cxm_str)}, {cxm_macb, nm * i4}, {cxm_macln, nm * i4}, {cxm_macbad, nm}, {cxm_mact, (size_t)cxm_nmact},
        {cxm_exp, ne * sizeof(cxm_str)}, {cxm_expl, ne * i4},
    };
    for (int k = 0; k < (int)(sizeof t / sizeof t[0]); k++) {
        if (p && t[k].n) { if (save) memcpy(p + at, t[k].p, t[k].n); else memcpy(t[k].p, p + at, t[k].n); }
        at += t[k].n;
    }
    return at;
}
/* the loaded text goes to unit U; no text is loaded then */
static void cxm_park(int u) {
    free(cxm_held[u].text);
    cxm_held[u].text = cxm_src; cxm_held[u].n = cxm_nsrc;
    cxm_src = 0; cxm_nsrc = cxm_srccap = 0;
}
static int cxm_hold_scan(int u) {
    struct cxm_hold *h = &cxm_held[u];
    char *p = (char *)malloc(cxm_tables(0, 1) + 1);
    if (!p) return cxm_nohold(u);
    cxm_tables(p, 1);
    free(h->tables); h->tables = p;
    h->nitem = cxm_nitem; h->nmac = cxm_nmac; h->nmact = cxm_nmact; h->nexp = cxm_nexp; h->modseen = cxm_modseen;
    return 0;
}
/* unit U as its scan left it */
static void cxm_unpark(int u) {
    struct cxm_hold *h = &cxm_held[u];
    free(cxm_src);
    cxm_src = h->text; cxm_nsrc = cxm_srccap = h->n; h->text = 0;
    cxm_nitem = h->nitem; cxm_nmac = h->nmac; cxm_nmact = h->nmact; cxm_nexp = h->nexp; cxm_modseen = h->modseen;
    cxm_nown = cxm_safe = cxm_nuns = cxm_nimp = cxf_nrel = 0;
    cxf_nomacros();
    cxm_tables(h->tables, 0);
}
/* the runs of the loaded text that differ from WAS, the text before the scan, go to P, when it is given; the size of them all */
static int cxm_runs(const char *was, char *p) {
    int at = 0, size = 0;
    while (at < cxm_nsrc) {
        if (was[at] == cxm_src[at]) { at++; continue; }
        int from = at;
        while (at < cxm_nsrc && was[at] != '\n') at++;    /* the scan blanks to the end of a line */
        if (at == from) at++;
        int n = at - from;
        if (p) { memcpy(p + size, &from, sizeof from); memcpy(p + size + sizeof from, &n, sizeof n); memcpy(p + size + 2 * sizeof n, was + from, (size_t)n); }
        size += (int)(2 * sizeof n) + n;
    }
    return size;
}
/* RAW of unit U in one piece: 0 when there is no memory */
static int cxm_make_whole(int u) {
    struct cxm_hold *h = &cxm_held[u];
    if (h->whole) return 1;
    char *p = (char *)malloc((size_t)h->nraw + 1);
    if (!p) return 0;
    memcpy(p, h->text, (size_t)h->nraw + 1);
    for (int k = 0; k < h->nruns;) {
        int from, n;
        memcpy(&from, h->raw + k, sizeof from); memcpy(&n, h->raw + k + sizeof from, sizeof n);
        memcpy(p + from, h->raw + k + 2 * sizeof n, (size_t)n);
        k += (int)(2 * sizeof n) + n;
    }
    free(h->raw); h->raw = p; h->whole = 1;
    return 1;
}
/* The first scan did not know the macros of the modules U uses.  Only one that gives whole items, and that U names,
   changes the items of U. */
static int cxm_usesitems(int u) {
    for (int k = 0; k < cxm_nseenm; k++) {
        if (!(cxm_seenmu[k] & 3) || !cxm_reach[u][cxm_seenmu[k] >> 2]) continue;
        if (!cxm_make_whole(u)) return 1;                    /* cxm_readagain says it */
        const char *end = cxm_held[u].raw + cxm_held[u].nraw;
        const char *name = cxm_seenm[k];
        size_t n = strlen(name);
        for (const char *p = cxm_held[u].raw; (p = (const char *)memchr(p, name[0], (size_t)(end - p))) != 0; p++)
            if ((size_t)(end - p) >= n && !memcmp(p, name, n)) return 1;
    }
    return 0;
}
/* The record of unit U, whose file is loaded as it is.  Only a module of the library has one: a program and its own modules are what
   changes between two plans.  0 for none; cxm_held says whether one is to be made. */
static int cxm_rec_find(int u) {
    struct cxm_hold *h = &cxm_held[u];
    int npack;
    if (!cxm_rec_get || u < cxm_rootn || !cxm_lib[u]) return 0;
    char *pack = cxm_pack(u, &npack);
    if (npack < -1) return 0;
    h->nrec = cxm_rec_get(cxm_path[u], cxm_name[u], pack, npack, cxm_src, cxm_nsrc, h->key, &h->rec);
    if (h->nrec > 0 && cxm_rec_ok(h->rec, h->nrec)) { h->state = REC_HAVE; return 1; }
    if (h->nrec > 0) cxm_rec_put(h->key, 0, 0);
    cxm_rec_forget(u);
    if (h->key[0]) h->state = REC_MAKE;
    return 0;
}
/* what cxm_firstscan finds in unit U, from its record */
static int cxm_rec_visit(int u) {
    struct cxm_hold *h = &cxm_held[u]; struct cxm_part r;
    h->raw = cxm_src; h->nraw = cxm_nsrc; h->whole = 1; cxm_src = 0; cxm_nsrc = cxm_srccap = 0;
    r.at = 0;
    while (cxm_rec_next(h->rec, h->nrec, &r) && r.tag != 'P') {
        if (r.tag == 'H') cxm_cpy(cxm_sha[u], r.s[0], 17);
        else if (r.tag == 'U') { if (cxm_adduse(u, r.s[0], r.l[0], r.v[0], r.s[1], r.l[1], r.s[2], r.l[2])) return 1; h = &cxm_held[u]; } /* a new unit moves the tables */
        else {
            if (cxm_seen_room(u, 1)) return 1;
            cxm_seenm[cxm_nseenm] = cxm_keepx(r.s[0], cxm_len(r.s[0])); cxm_seenmu[cxm_nseenm++] = u * 4 + r.v[0];
        }
    }
    return 0;
}
/* what cxm_project or cxu_cproject gives for unit U, from its record */
static int cxm_rec_project(int u) {
    struct cxm_hold *h = &cxm_held[u]; struct cxm_part r; int base = cxm_nift;
    r.at = 0;
    while (cxm_rec_next(h->rec, h->nrec, &r) && r.tag != 'L' && r.tag != 'C') {
        if (r.tag == 'P') { cxm_haslist[u] = (char)r.v[0]; cxm_tb[u] = base; }
        if (r.tag == 'S') {
            int in = cxm_intext(u, r.v[1], r.v[2]) ? base : 0;
            if (cxm_addsym(r.s[0], r.l[0], u, r.v[0], r.v[1], r.v[2] + in, r.v[3] + in)) return 1;
        }
        if (r.tag == 'I') {
            if (cxm_grow_ift(base + r.l[0] + 64)) { cxm_start(u, 1); cxm_m("interface too large"); return cxm_fail(); }
            memcpy(cxm_ift + base, r.s[0], (size_t)r.l[0]);
            cxm_te[u] = cxm_fb[u] = base + r.v[0]; cxm_fe[u] = cxm_nift = base + r.l[0];
        }
    }
    return 0;
}
/* the calls of unit U, from its record: 0 when it sees each, 1 when the file has to be read for the message */
static int cxm_rec_calls(int u) {
    struct cxm_hold *h = &cxm_held[u]; struct cxm_part r; int bad = 0;
    r.at = 0;
    while (!bad && cxm_rec_next(h->rec, h->nrec, &r)) {
        if (r.tag == 'L') bad = cxm_addloc(u, r.s[0], r.l[0]);
        if (r.tag == 'C') bad = cxm_unseen(u, r.s[0]) >= 0;
    }
    return bad;
}
/* scan the loaded unit U for its directives and keep all that the plan asks of it later */
static int cxm_firstscan(int u) {
    struct cxm_hold *h = &cxm_held[u];
    cxm_rec_on(u);
    /* the plan of `cx check` refuses a file with an #include, that of a build does not: no record hides it */
    if (cxm_recu >= 0 && !cxm_cmod[u] && cxu_includes(u, 0)) cxm_recbad = 1;
    cxm_srcsha(u); h->inc = cxm_hasinc(); h->nraw = cxm_nsrc;
    cxm_rec_tag('H'); cxm_rec_str(cxm_sha[u], 16);
    /* the scan works on a copy of the size it needs; the buffer has the text before the scan and then takes the next file */
    char *was = cxm_src; int cap = cxm_srccap;
    if (!(cxm_src = (char *)malloc((size_t)cxm_nsrc + 1))) { cxm_src = was; return cxm_nohold(u); }
    memcpy(cxm_src, was, (size_t)cxm_nsrc + 1); cxm_srccap = cxm_nsrc;
    int bad = cxm_scan(u, 0) || cxm_hold_scan(u);
    h = &cxm_held[u]; /* a use in the scan may have added a unit and moved the tables */
    h->nruns = cxm_runs(was, 0);
    if (!bad && !(h->raw = (char *)malloc((size_t)h->nruns + 1))) bad = cxm_nohold(u);
    if (!bad) cxm_runs(was, h->raw);
    cxm_rec_off();
    cxm_park(u);
    cxm_src = was; cxm_srccap = cap;
    return bad;
}
/* Scan unit U again from RAW.  Its items then depend on other files, or its record is not enough. */
static int cxm_readagain(int u) {
    struct cxm_hold *h = &cxm_held[u];
    if (!h->whole) return cxm_nohold(u);
    free(cxm_src);
    cxm_src = h->raw; cxm_nsrc = cxm_srccap = h->nraw; h->raw = 0; h->whole = 0;
    if (h->state == REC_HAVE) cxm_clean(cxm_nsrc);
    cxm_rec_forget(u);
    return cxm_scan(u, 1) || cxm_hold_scan(u);
}
/* make U the loaded unit again, with the scan its interface is made of */
static int cxm_rescan(int u) {
    struct cxm_hold *h = &cxm_held[u];
    /* what a macro of this file gives may depend on one of another file, too, and on which was read first: such a file has that name */
    if (!cxm_usesitems(u)) {
        if (h->state == REC_HAVE) return 0;
        cxm_unpark(u); free(h->raw); h->raw = 0; h->whole = 0; return 0;
    }
    return cxm_readagain(u);
}
/* the record of unit U is whole: the driver gets it */
static void cxm_rec_end(int u) {
    cxm_rec_tag('E');
    cxm_rec_off();
    if (cxm_held[u].state == REC_MAKE) cxm_rec_put(cxm_held[u].key, cxm_held[u].rec, cxm_held[u].nrec);
}
/* refuse a call in a .cx unit that would be compiled as an implicit declaration */
int cxm_checkcalls(void) {
    int u;
    cxm_badcalls = 0;
    u = 0;
    while (u < cxm_n) {
        int k;
        cxm_nloc = 0;
        if (cxm_held[u].state == REC_HAVE && !cxm_cmod[u] && cxm_rec_calls(u)) {
            cxm_nloc = 0;
            if (cxm_readagain(u)) return 1;
            cxm_park(u);
        }
        cxm_rec_on(u);
        if (!cxm_iscx[u] || cxm_cmod[u] || !cxm_held[u].text) { cxm_rec_end(u); cxm_forget(u); u = u + 1; continue; }
        cxm_unpark(u);
        memset(cxm_rec_of, 0, sizeof cxm_rec_of);
        cxm_unitinc = cxm_held[u].inc;
        k = 0;
        while (k < cxm_nitem) {
            if (cxm_scanreg(u, cxm_src, cxm_ib[k], cxm_ie[k], cxm_iline[k])) return 1;
            k = k + 1;
        }
        cxm_rec_end(u);
        cxm_forget(u);
        u = u + 1;
    }
    return cxm_missed() || cxm_badcalls;
}
/* ---- CX-M-6: a .cx file has no #include ---- */
/* An #include, #include_next or #import with the operand ARG stands at LINE of PATH, which is unit u or a file that it
   includes.  1 after a message when PATH is cx code: a .cx file, or a script without a suffix. */
int cxm_include_refused(int u, const char *path, const char *arg, int line) {
    char *p = (char *)path;
    int n = cxm_len(p);
    if (!(n > 3 && cxm_eq(p + n - 3, ".cx")) && !(u >= 0 && u < cxm_n && cxm_iscx[u] && !cxm_cmod[u] && cxm_eq(p, cxm_arg[u]))) return 0;
    cxm_start(-1, 0);
    cxm_m("CXM-include-in-cx: "); cxm_m(p); cxm_m(":"); cxm_md(line);
    cxm_m(": #include is not allowed in a .cx file; use \"#pragma cx use\", or a C module for C code\n");
    cxm_say(2, cxm_msg, cxm_nmsg);
    return 1;
}
static int cxu_unspliced(int i) { for (int k; (k = cxm_mark(cxm_src, i)) != 0;) i += k; return i; }
static int cxu_unblank(int i) {
    for (i = cxu_unspliced(i); cxm_src[i] == ' ' || cxm_src[i] == '\t'; i = cxu_unspliced(i + 1)) {}
    return i;
}
/* `cx check` names each one in the loaded unit, also in a group that #if skips here.  Without SAY only 1 for one. */
static int cxu_includes(int u, int say) {
    int bad = 0, line = 1;
    if (cxm_cmod[u]) return 0;
    for (int i = 0; i < cxm_nsrc; i++) {
        int first = line, j = cxu_unblank(i), hash = cxm_src[j] == '#' ? j + 1 : 0;
        if (cxm_src[j] == '%' && cxm_src[cxu_unspliced(j + 1)] == ':') hash = cxu_unspliced(j + 1) + 1;
        if (hash) {
            char word[16];
            int n = 0;
            for (j = cxu_unblank(hash); n < 15 && cxm_idch(cxm_src[j] & 255); j = cxu_unspliced(j + 1)) word[n++] = cxm_src[j];
            word[n] = 0;
            if (cxm_eq(word, "include") || cxm_eq(word, "include_next") || cxm_eq(word, "import"))
                bad |= say ? cxm_include_refused(u, cxm_arg[u], cxm_src + cxu_unblank(j), first) : 1;
        }
        /* a splice is \001 here, and still a backslash in a string */
        for (; i < cxm_nsrc && (cxm_src[i] != '\n' || (i && (cxm_src[i - 1] == 1 || cxm_src[i - 1] == '\\'))); i++)
            line += cxm_src[i] == '\n';
        line++;
    }
    return bad;
}
/* read the uses of unit u; the list of units may grow */
static int cxu_visit(int u) {
    if (cxm_room(cxm_n)) return 1;
    if (cxm_iscx[u]) {
        int r = cxm_fetch(cxm_arg[u], u);
        if (r > 0) return 1;
        if (r == 0) {
            cxm_forget(u);
            if (cxm_rec_find(u)) { cxm_seen[u] = 1; int rv = cxm_rec_visit(u); cxm_lists[u] = cxm_haslist[u]; return rv; }
            cxm_clean(cxm_nsrc);
            if ((cxm_memory_plan && cxu_includes(u, 1)) || cxm_firstscan(u)) return 1;
        }
        cxm_lists[u] = r == 0 && cxm_nexp > 0;
        cxm_module_decl[u] = r == 0 && cxm_modseen;
        if (cxm_memory_plan && u < cxm_rootn && cxm_module_decl[u] && cxm_lists[u]) {
            size_t bytes = (size_t)cxm_nexp * sizeof(cxm_str);
            char **names = malloc(bytes + sizeof(char *));
            if (!names) return cxm_nohold(u);
            memcpy(names, cxm_exp, bytes);
            names[cxm_nexp] = 0;
            cxm_check_names[u] = names;
        }
    }
    cxm_seen[u] = 1;
    return 0;
}
/* the program's units: paths[0..n) as given (the command line), then every module their `use` closure reaches.
   0 with cxm_n units (cxm_arg[u] is the path to compile, the given string for a command-line unit), 1 refused. */
int cxm_plan_inner(char **paths, int n) {
    int u; int k; int t; int v; int r; int direct;
    cxm_n = 0; cxm_on = 1; cxm_symreset(); cxm_nift = 0; cxm_ntopo = 0; cxm_nstk = 0; cxm_nren = 0; cxm_named = 0; cxm_nseenm = 0;
    cxm_rootn = n;
    cxm_dl_forget();
    for (u = 0; u < cxm_cap; u = u + 1) {
        cxm_forget(u);
        if (cxm_check_names[u]) { free(cxm_check_names[u]); cxm_check_names[u] = 0; }
    }
    u = 0;
    while (u < n) {
        if (cxm_room(u)) { cxm_on = 0; return 1; }
        cxm_arg[u] = paths[u];
        if (cxm_norm(paths[u], cxm_path[u])) cxm_cpy(cxm_path[u], paths[u], CXM_PATHW);
        cxm_stemof(paths[u], cxm_stem[u]); cxm_cpy(cxm_name[u], cxm_stem[u], CXM_NAMEW);
        cxm_iscx[u] = cxu_iscxunit(paths[u]); cxm_lib[u] = 0; cxm_nuse[u] = 0; cxm_cmod[u] = 0; cxm_seen[u] = 0; cxm_lists[u] = 0;
        cxm_module_decl[u] = 0;
        if (cxm_memory_plan && cxu_iscpath(paths[u]) && cxu_marked(paths[u])) {   /* `cx check` of a C module that nobody uses */
            cxm_iscx[u] = cxm_cmod[u] = cxm_lib[u] = 1; cxm_stem[u][cxm_len(cxm_stem[u]) - 2] = 0;
        }
        u = u + 1;
    }
    cxm_n = n;
    u = 0;
    while (u < cxm_n) {                              /* breadth-first: the list grows while it is walked */
        cxm_full[u][0] = 0; cxm_typ[u][0] = 0; cxm_ninc[u] = 0; cxm_color[u] = 0; cxm_bodysrc[u][0] = 0; cxm_namer[u] = 0;
        k = 0; while (k <= cxm_cap) { cxm_reach[u][k] = 0; k = k + 1; }
        if (cxu_visit(u)) { cxm_on = 0; return 1; }
        for (k = 0; k < u; k = k + 1)                /* a .c file of the command line that turned out to be a C module */
            if (!cxm_seen[k] && cxu_visit(k)) { cxm_on = 0; return 1; }
        u = u + 1;
    }
    u = 0;
    while (u < cxm_n) { if (cxm_color[u] == 0 && cxm_dfs(u)) { cxm_on = 0; return 1; } u = u + 1; }
    k = 1;
    while (k) {                                      /* reach = the transitive closure of use */
        int i = 0;
        k = 0;
        while (i < cxm_ntopo) {                      /* dependencies first: one pass makes the closure, the next one sees it */
            u = cxm_topo[i]; i = i + 1;
            t = 0;
            while (t < cxm_nuse[u]) {
                v = cxm_use[u][t];
                if (cxm_reach[u][v] < 2) { cxm_reach[u][v] = 2; k = 1; }
                r = 0; while (r < cxm_n) { if (cxm_reach[v][r] && !cxm_reach[u][r]) { cxm_reach[u][r] = 1; k = 1; } r = r + 1; }
                t = t + 1;
            }
        }
    }
    r = 0; u = 0; while (u < cxm_n) { if (cxm_lib[u] || (cxm_n > 1 && cxm_lists[u])) r = 1; u = u + 1; }
    if (r == 0) return 0;                            /* no module: every list stays as it was */
    u = 0;
    while (u < cxm_n) {
        if (cxm_iscx[u]) {
            if (!cxm_held[u].text && !cxm_held[u].rec) { u = u + 1; continue; } /* a missing command-line source: the driver names it */
            if (cxm_rescan(u)) { cxm_on = 0; return 1; }
            if (cxm_held[u].state == REC_HAVE) {
                if (cxm_rec_project(u)) { cxm_on = 0; return 1; }
                u = u + 1; continue;
            }
            cxm_rec_on(u);
            cxm_rec_tag('P'); cxm_rec_int(!cxm_cmod[u] && cxm_nexp > 0);
            if (cxm_cmod[u] ? cxu_cproject(u) : cxm_project(u, cxm_lib[u])) { cxm_on = 0; return 1; }
            if (cxm_recu >= 0) { cxm_rec_tag('I'); cxm_rec_int(cxm_te[u] - cxm_tb[u]); cxm_rec_str(cxm_ift + cxm_tb[u], cxm_fe[u] - cxm_tb[u]); }
            cxm_rec_off();
            cxm_park(u);
        }
        u = u + 1;
    }
    if (cxm_usechk()) { cxm_on = 0; return 1; }
    if (cxm_collisions()) { cxm_on = 0; return 1; }
    if (cxm_checkcalls()) { cxm_on = 0; return 1; }
    u = 0;
    while (u < cxm_n) {
        if (cxm_lib[u]) {
            if (cxm_text(u, 1, 0, 0) || cxm_put(cxm_full[u])) { cxm_on = 0; return 1; }
            if (cxm_te[u] > cxm_tb[u] && (cxm_text(u, 0, 0, 0) || cxm_put(cxm_typ[u]))) { cxm_on = 0; return 1; }
        }
        u = u + 1;
    }
    u = 0;
    while (u < cxm_n) {                              /* each unit: its use closure, dependencies first */
        if (cxm_iscx[u]) {
            t = 0;
            while (t < cxm_ntopo) {
                v = cxm_topo[t];
                if (v != u && cxm_reach[u][v]) {
                    int direct = 0, full = 0, anysym = 0;
                    k = 0;
                    while (k < cxm_nuse[u]) {
                        if (cxm_use[u][k] == v) {
                            direct = 1;
                            if (cxm_usym[u][k][0] || cxm_isqual(u, k)) anysym = 1; else full = 1;
                        }
                        k = k + 1;
                    }
                    if (direct) {
                        if (!full && !cxm_namer[v]) cxm_namer[v] = u + 1;
                        if (full || !cxm_separate) {
                            if (cxm_incroom(u)) { cxm_on = 0; return 1; }
                            cxm_inc[u][cxm_ninc[u]] = 2 * v + 1; cxm_ninc[u] = cxm_ninc[u] + 1;
                        } else if (anysym) {
                            k = 0;
                            while (k < cxm_nuse[u]) {
                                if (cxm_use[u][k] == v && cxm_usym[u][k][0]) {
                                    if (cxm_renroom() || cxm_incroom(u) || cxm_text(v, 1, cxm_usym[u][k], cxm_ualias[u][k]) || cxm_put(cxm_renpool[cxm_nren])) { cxm_on = 0; return 1; }
                                    cxm_inc[u][cxm_ninc[u]] = 0 - (cxm_nren + 1); cxm_nren = cxm_nren + 1; cxm_ninc[u] = cxm_ninc[u] + 1;
                                }
                                k = k + 1;
                            }
                            if (!cxm_bodysrc[v][0] && !cxm_cmod[v]) {
                                if (cxm_rewrite_multi(u, v, cxm_bodysrc[v])) { cxm_on = 0; return 1; }
                            }
                        }
                    }
                    else if (cxm_typ[v][0]) { if (cxm_incroom(u)) { cxm_on = 0; return 1; } cxm_inc[u][cxm_ninc[u]] = 2 * v; cxm_ninc[u] = cxm_ninc[u] + 1; }
                }
                t = t + 1;
            }
        }
        u = u + 1;
    }
    return 0;
}
int cxm_plan(char **paths, int n) {
    cxm_warn_reset();
    int rc = cxm_plan_inner(paths, n);
    cxm_dl_forget(); /* a later question reads the directories as they are then */
    cxm_warn_summary();
    return rc;
}

/* The host captures cxm_wr calls instead of materializing files in this mode. */
int cxm_plan_memory(char **paths, int n) {
    cxm_memory_plan = 1;
    int rc = cxm_plan(paths, n);
    cxm_memory_plan = 0;
    return rc;
}
/* the k-th interface file unit u is compiled with (after cx.h and the -include list) */
char *cxm_incpath(int u, int k) { int x; x = cxm_inc[u][k]; if (x < 0) return cxm_renpool[0 - x - 1]; return (x & 1) ? cxm_full[x / 2] : cxm_typ[x / 2]; }
int cxm_nincof(char *path) { int u; u = cxm_find(path); return u >= 0 ? cxm_ninc[u] : 0; }
/* the number of units of the plan: the size of the tables of the files of a program in cx_main.cx */
int cxm_units(void) { return cxm_n; }
/* On the checked DAG every direct dependency has a strictly smaller closure. */
int cxm_dependency_count(int u) {
    int n = 0, v = 0;
    while (v < cxm_n) { if (cxm_reach[u][v]) n = n + 1; v = v + 1; }
    return n;
}
/* 0, or as in cxm_reach */
int cxm_reaches(int u, int v) {
    if (u < 0 || u >= cxm_n || v < 0 || v >= cxm_n) return 0;
    return cxm_reach[u][v];
}
int cxm_is_c(int u) { return cxm_cmod[u]; }
/* 2: module (cx or C), 1: other cx source, 0: plain C. */
int cxm_unit_kind(int u) { return cxm_lib[u] || cxm_module_decl[u] ? 2 : cxm_iscx[u]; }
/* -cx-plan: index, path, forced includes (cx.h for a .cx unit, the -include list, the interfaces), one unit a line */
int cxm_planprint(char **opt, int nopt) {
    int u; int k;
    u = 0;
    while (u < cxm_n) {
        cxm_nout = 0; cxm_out_err = 0;
        cxm_nmsg = 0; cxm_md(u); cxm_on2(cxm_msg, cxm_nmsg);
        cxm_o("\t"); cxm_o(cxm_bodysrc[u][0] ? cxm_bodysrc[u] : cxm_arg[u]);
        if (cxm_iscx[u] && !cxm_cmod[u]) cxm_o("\tcx.h");
        k = 0; while (k < nopt) { cxm_o("\t"); cxm_o(opt[k]); k = k + 1; }
        k = 0; while (k < cxm_ninc[u]) { cxm_o("\t"); cxm_o(cxm_incpath(u, k)); k = k + 1; }
        cxm_o("\n");
        if (cxm_out_err) { cxm_start(u, 1); cxm_m("out of memory growing CXM_IFMAX"); return cxm_fail(); }
        cxm_say(1, cxm_out, cxm_nout);
        u = u + 1;
    }
    return 0;
}
/* -cx-interface M.cx: the CXIF of one module, printed */
int cxm_interface_inner(char *path) {
    int r;
    if (cxm_room(0)) return 1;
    cxm_on = 0; cxm_n = 1; cxm_symreset(); cxm_nift = 0;
    cxm_arg[0] = path;
    if (cxm_norm(path, cxm_path[0])) cxm_cpy(cxm_path[0], path, CXM_PATHW);
    cxm_stemof(path, cxm_stem[0]); cxm_cpy(cxm_name[0], cxm_stem[0], CXM_NAMEW);
    r = cxm_load(path, 0);
    if (r < 0) { cxm_start(0 - 1, 0); cxm_m("cannot read "); cxm_m(path); return cxm_fail(); }
    if (r > 0) return 1;
    cxm_srcsha(0);
    if (cxm_scan(0, 1) || cxm_project(0, 1) || cxm_text(0, 1, 0, 0)) return 1;
    cxm_say(1, cxm_out, cxm_nout);
    return 0;
}
int cxm_interface(char *path) {
    cxm_warn_reset();
    int rc = cxm_interface_inner(path);
    cxm_warn_summary();
    return rc;
}

/* ---- C modules after the preprocessor (CX-M-7, B4-B14) ----
   The driver hands over the merged text of all units with every macro expanded.  A C module's text is read here as C:
   which names it defines at file scope, whether each export is a function or a type that users can work with, and which
   names have to be told apart from those of the other units.  A name is told apart by a new spelling, so no back end
   has to know of modules: NAME of unit N becomes __cxmN_NAME.  The result is a list of edits of the text.  A program
   without a C module never comes here. */
enum { CM_ID = 1, CM_NUM, CM_STR, CM_PUN };
enum { CM_MEMBER = 1, CM_TAGPOS, CM_QUOTED };          /* how a token is not an ordinary name; QUOTED: __func__ */
enum { CM_FN = 1, CM_VAR, CM_TYPE, CM_TAG, CM_CONST };
enum { CM_STATIC = 1, CM_DEFINED = 2, CM_PUBLIC = 4, CM_SHOWN = 8, CM_SYSTEM = 16, CM_RENAME = 32, CM_OPEN = 64 };
typedef struct { int at, mate; unsigned short len; unsigned char kind, how; } CmTok;
/* spec: the first token of the declaration; decl: of the declarator; body: the '{' of a function or a record, or -1 */
typedef struct { int tok, unit, next, spec, decl, body, text; unsigned char kind, flags; } CmName; /* text: of the new spelling, or -1 */
typedef struct { int at, len, text; } CmEdit;
typedef struct { int flags, tag, body, type, end; } CmSpec; /* tag: the struct, union or enum word; type: a typedef name */
typedef struct { int n, name, over; char op[16]; int open[16]; } CmChain; /* derivations from the name outwards: p, a, f; over: it has more */
static CmTok *cm_t; static int cm_nt, cm_ct;
static CmName *cm_n; static int cm_nn, cm_cn;
static CmEdit *cm_e; static int cm_ne, cm_ce;
static char *cm_pool; static int cm_np, cm_cp;
static int *cm_o; static int cm_nopen, cm_co;             /* tags that only an exported typedef makes usable */
static int *cm_pub; static int cm_npub, cm_cpub;          /* exported tags; one that a file uses by an alias has a new name */
static int *cm_eq; static int cm_neq, cm_ceq;             /* pairs of entries that have to be one type (cxm_equal) */
static int *cm_first; static int cm_firstcap;           /* the tokens of the unit at this place of the text */
static int cm_hash[4096];
static char *cm_s;
static int (*cm_supplied)(int);
static int (*cm_where)(int, char *, int);

static int cm_grow(void **p, int *cap, int need, size_t size) {
    if (need <= *cap) return 1;
    int cap2 = *cap ? *cap * 2 : 1024;
    while (cap2 < need) cap2 *= 2;
    void *grown = realloc(*p, (size_t)cap2 * size);
    if (!grown) { cxm_start(-1, 0); cxm_m("out of memory reading a C module"); cxm_fail(); return 0; }
    *p = grown; *cap = cap2;
    return 1;
}
static int cm_at(int at, const char *text) {           /* start a message at a place of the text */
    char where[CXM_PATHW + 16];
    cxm_start(-1, 0);
    if (cm_where(at, where, sizeof where)) { cxm_m(where); cxm_m(": "); }
    cxm_m((char *)text);
    return 1;
}
static int cm_mt(int t) { return cxm_mn(cm_s + cm_t[t].at, cm_t[t].len); }
static int cm_is(int t, const char *w) { const char *s = cm_s + cm_t[t].at; return cm_t[t].kind == CM_ID && *s == *w && cxm_eqn((char *)s, cm_t[t].len, (char *)w); }
static int cm_ch(int t, int e, int c) { return t < e && cm_t[t].kind == CM_PUN && cm_s[cm_t[t].at] == c; }
static int cm_same(int a, int b) { return cm_t[a].len == cm_t[b].len && !memcmp(cm_s + cm_t[a].at, cm_s + cm_t[b].at, cm_t[a].len); }
static int cm_in(int t, const char *const *words) {
    for (; *words; words++) if (cm_is(t, *words)) return 1;
    return 0;
}
static unsigned cm_h(const char *s, int n) {
    unsigned h = 2166136261u;
    for (int i = 0; i < n; i++) h = (h ^ (unsigned char)s[i]) * 16777619u;
    return h;
}

/* The tokens of text[b..e); directive lines and comments are none.  The macros of a C module have done their work: their
   lines are blanked, so that nothing which reads the text of the whole program takes one for a name of the program. */
static int cm_lex(int b, int e, int module) {
    static int open[4096];
    int depth = 0, line = 1;
    for (int i = b; i < e;) {
        int c = cm_s[i] & 255;
        if (c == '\n') { line = 1; i++; continue; }
        if (c <= 32) { i++; continue; }
        if (c == '/' && i + 1 < e && cm_s[i + 1] == '*') {
            for (i += 2; i + 1 < e && (cm_s[i] != '*' || cm_s[i + 1] != '/'); i++) {}
            i += 2; continue;
        }
        if (c == '/' && i + 1 < e && cm_s[i + 1] == '/') { while (i < e && cm_s[i] != '\n') i++; continue; }
        if (c == '#' && line) {
            int j = i + 1, from = i;
            while (j < e && (cm_s[j] == ' ' || cm_s[j] == '\t')) j++;
            while (i < e && (cm_s[i] != '\n' || cm_s[i - 1] == '\\')) i++;
            if (module && j + 6 < e && cxm_eqn(cm_s + j, 6, "define") && !cm_supplied(from))
                for (; from < i; from++) if (cm_s[from] != '\n') cm_s[from] = ' ';
            continue;
        }
        line = 0;
        if (!cm_grow((void **)&cm_t, &cm_ct, cm_nt + 1, sizeof *cm_t)) return 0;
        int j = i + 1, kind = CM_PUN;
        if (c == '"' || c == '\'') {
            while (j < e && cm_s[j] != c && cm_s[j] != '\n') j += cm_s[j] == '\\' ? 2 : 1;
            j++; kind = CM_STR;
        } else if (cxm_idch(c) || c == '$' || c >= 128) {
            kind = c >= '0' && c <= '9' ? CM_NUM : CM_ID;
            while (j < e && (cxm_idch(cm_s[j] & 255) || cm_s[j] == '$' || (cm_s[j] & 128) || (kind == CM_NUM && (cm_s[j] == '.' ||
                   ((cm_s[j] == '+' || cm_s[j] == '-') && (cm_s[j - 1] == 'e' || cm_s[j - 1] == 'E' || cm_s[j - 1] == 'p' || cm_s[j - 1] == 'P')))))) j++;
        } else if (c == '.' && j < e && cm_s[j] >= '0' && cm_s[j] <= '9') {
            kind = CM_NUM;
            while (j < e && (cxm_idch(cm_s[j] & 255) || cm_s[j] == '.')) j++;
        }
        CmTok *t = &cm_t[cm_nt];
        t->at = i; t->len = (unsigned short)(j - i > 65535 ? 65535 : j - i); t->kind = (unsigned char)kind; t->how = 0; t->mate = -1;
        if (kind == CM_PUN && (c == '(' || c == '[' || c == '{')) {
            if (depth == 4096) { cm_at(i, "brackets nested too deep in a C module"); cxm_fail(); return 0; }
            open[depth++] = cm_nt;
        } else if (kind == CM_PUN && (c == ')' || c == ']' || c == '}')) {
            int o = depth ? cm_s[cm_t[open[depth - 1]].at] : 0;
            if (o != (c == ')' ? '(' : c == ']' ? '[' : '{')) { cm_at(i, "unmatched bracket"); cxm_fail(); return 0; }
            t->mate = open[--depth]; cm_t[t->mate].mate = cm_nt;
        }
        cm_nt++; i = j;
    }
    if (depth) { cm_at(cm_t[open[depth - 1]].at, "unmatched bracket"); cxm_fail(); return 0; }
    return 1;
}

static int cm_add(int tok, int unit, int kind, int flags, int spec, int decl, int body) {
    if (!cm_grow((void **)&cm_n, &cm_cn, cm_nn + 1, sizeof *cm_n)) return 0;
    CmName *n = &cm_n[cm_nn];
    n->tok = tok; n->unit = unit; n->kind = (unsigned char)kind; n->spec = spec; n->decl = decl; n->body = body; n->text = -1;
    n->flags = (unsigned char)(flags | (cm_supplied(cm_t[tok].at) ? CM_SYSTEM : 0));
    unsigned h = cm_h(cm_s + cm_t[tok].at, cm_t[tok].len) & 4095;
    n->next = cm_hash[h]; cm_hash[h] = ++cm_nn;
    return 1;
}
/* the best entry of unit's file scope for the spelling of tok (a definition before a declaration), or -1 */
static int cm_find(int unit, const char *s, int l, int tag) {
    int best = -1;
    for (int i = cm_hash[cm_h(s, l) & 4095]; i; i = cm_n[i - 1].next) {
        CmName *n = &cm_n[i - 1];
        if (n->unit != unit || (n->kind == CM_TAG) != tag || cm_t[n->tok].len != l || memcmp(cm_s + cm_t[n->tok].at, s, (size_t)l)) continue;
        if (best < 0 || (n->flags & CM_DEFINED && !(cm_n[best].flags & CM_DEFINED))) best = i - 1;
    }
    return best;
}
static int cm_look(int unit, int tok, int tag) { return cm_find(unit, cm_s + cm_t[tok].at, cm_t[tok].len, tag); }

/* past __attribute__((...)) and the like at i, or i */
static int cm_note(int i, int e) {
    static const char *const notes[] = {"__attribute__", "__attribute", "__asm__", "__asm", "asm", "__declspec", "_Alignas", "__extension__", 0};
    while (i < e && cm_in(i, notes)) {
        i++;
        while (i < e && (cm_is(i, "volatile") || cm_is(i, "__volatile__"))) i++;
        if (cm_ch(i, e, '(')) i = cm_t[i].mate + 1;
    }
    return i;
}
static CmSpec cm_spec(int i, int e) {
    static const char *const plain[] = {"const", "volatile", "restrict", "inline", "__inline", "__inline__", "_Noreturn", "register",
        "auto", "_Thread_local", "__thread", "__const", "__const__", "__volatile__", "__volatile", "__restrict", "__restrict__", 0};
    static const char *const types[] = {"void", "char", "short", "int", "long", "float", "double", "signed", "unsigned", "_Bool",
        "_Complex", "__signed__", "__signed", "__int128", "__int128_t", "__uint128_t", 0};
    CmSpec r = {0, -1, -1, -1, 0};
    int base = 0;
    while (i < e) {
        int j = cm_note(i, e);
        if (j != i) { i = j; continue; }
        if (cm_t[i].kind != CM_ID) break;
        if (cm_is(i, "typedef")) r.flags |= 1;
        else if (cm_is(i, "extern")) r.flags |= 2;
        else if (cm_is(i, "static")) r.flags |= 4;
        else if (cm_in(i, plain)) {}
        else if (cm_is(i, "struct") || cm_is(i, "union") || cm_is(i, "enum")) {
            base = 1; r.tag = i;
            j = cm_note(i + 1, e);
            if (j < e && cm_t[j].kind == CM_ID) j = cm_note(j + 1, e);
            if (cm_ch(j, e, '{')) { r.body = j; j = cm_t[j].mate + 1; }
            i = j; continue;
        } else if (cm_in(i, types)) base = 1;
        else if (cm_is(i, "_Atomic") && !cm_ch(i + 1, e, '(')) {}
        else if (cm_is(i, "_Atomic") || cm_is(i, "typeof") || cm_is(i, "__typeof__") || cm_is(i, "__typeof")) {
            base = 1; i++;
            if (cm_ch(i, e, '(')) i = cm_t[i].mate + 1;
            continue;
        } else if (!base) { base = 1; r.type = i; }
        else break;
        i++;
    }
    r.end = i;
    return r;
}
/* the declarator at i: its name (-1 when it has none) and derivations; the index after it */
static int cm_decl(int i, int e, CmChain *c) {
    static const char *const quals[] = {"const", "volatile", "restrict", "__restrict", "__restrict__", "_Atomic", "__const", 0};
    int stars = 0;
    for (;;) {
        int j = cm_note(i, e);
        if (j != i) { i = j; continue; }
        if (cm_ch(i, e, '*')) { stars++; i++; continue; }
        if (i < e && cm_in(i, quals)) { i++; continue; }
        break;
    }
    if (i < e && cm_t[i].kind == CM_ID) c->name = i++;
    else if (cm_ch(i, e, '(') && c->name < 0) {
        int j = cm_note(i + 1, e);
        if (cm_ch(j, e, '*') || cm_ch(j, e, '(') || (j < e && cm_t[j].kind == CM_ID && cm_spec(j, cm_t[i].mate).end == j + 1 &&
            cm_spec(j, cm_t[i].mate).type == j)) { cm_decl(i + 1, cm_t[i].mate, c); i = cm_t[i].mate + 1; }
    }
    for (;;) {
        int j = cm_note(i, e);
        if (j != i) { i = j; continue; }
        if (!cm_ch(i, e, '(') && !cm_ch(i, e, '[')) break;
        if (c->n < 16) { c->op[c->n] = cm_ch(i, e, '(') ? 'f' : 'a'; c->open[c->n++] = i; }
        else c->over = 1;
        i = cm_t[i].mate + 1;
    }
    while (stars-- > 0) if (c->n < 16) c->op[c->n++] = 'p'; else c->over = 1;
    return i;
}
/* the file-scope declarations of a unit's tokens [i,e) */
static int cm_items(int unit, int i, int e) {
    while (i < e) {
        int start = i, more = 1;
        if (cm_ch(i, e, ';')) { i++; continue; }
        if (cm_is(i, "extern") && i + 1 < e && cm_t[i + 1].kind == CM_STR && cm_ch(i + 2, e, '{')) { i += 3; continue; }
        if (cm_ch(i, e, '}')) { i++; continue; }
        CmSpec sp = cm_spec(i, e);
        i = sp.end;
        while (more && i < e && !cm_ch(i, e, ';')) {
            CmChain c = {0, -1};
            int decl = i;
            i = cm_decl(i, e, &c);
            int fn = c.n && c.op[0] == 'f' && !(sp.flags & 1), body = -1;
            if (c.name < 0) break;
            if (fn && !cm_ch(i, e, ';') && !cm_ch(i, e, ',')) {      /* a definition; old-style parameters may come first */
                while (i < e && !cm_ch(i, e, '{')) i++;
                if (i < e) body = i;
            }
            int init = cm_ch(i, e, '=');
            int kind = sp.flags & 1 ? CM_TYPE : fn ? CM_FN : CM_VAR;
            int flags = (sp.flags & 4 ? CM_STATIC : 0) | (kind == CM_TYPE || body >= 0 || (kind == CM_VAR && (init || !(sp.flags & 2))) ? CM_DEFINED : 0);
            if (!cm_add(c.name, unit, kind, flags, start, decl, body)) return 0;
            if (body >= 0) { i = cm_t[body].mate + 1; more = 2; break; }
            while (i < e && !cm_ch(i, e, ',') && !cm_ch(i, e, ';')) i = cm_t[i].mate > i ? cm_t[i].mate + 1 : i + 1;
            more = cm_ch(i, e, ',');
            i += more;
        }
        if (more != 2) while (i < e && !cm_ch(i, e, ';')) i = cm_t[i].mate > i ? cm_t[i].mate + 1 : i + 1;
        if (i == start) i++;
    }
    return 1;
}
/* member names, tags and enum constants of tokens [b,e); what stands outside of function bodies has file scope */
static int cm_records(int unit, int b, int e, int names) {
    int fn = names, out = 0;
    for (int i = b; i < e; i++) {
        if (i >= out) {
            while (fn < cm_nn && (cm_n[fn].body < 0 || cm_t[cm_n[fn].body].mate < i || cm_n[fn].kind != CM_FN)) fn++;
            int in = fn < cm_nn && i > cm_n[fn].body;
            out = in ? cm_t[cm_n[fn].body].mate : 0;
        }
        int file = i >= out;
        if (cm_t[i].kind != CM_ID) continue;
        if (i > b && (cm_ch(i - 1, e, '.') || (cm_ch(i - 1, e, '>') && cm_ch(i - 2, e, '-') && cm_t[i - 1].at == cm_t[i - 2].at + 1))) {
            if (cm_t[i].how != CM_MEMBER) cm_t[i].how = CM_MEMBER;
            continue;
        }
        char c = cm_s[cm_t[i].at];
        if (c != '_' && c != 'a' && c != 'o' && c != 'e' && c != 's' && c != 'u') continue;   /* none of the words below */
        if (cm_is(i, "__attribute__") || cm_is(i, "__attribute")) {
            int end = cm_note(i, i + 2 < e ? e : i + 1);
            if (cm_ch(i + 1, e, '(')) end = cm_t[i + 1].mate;
            for (int j = i + 1; j < end; j++) if (cm_t[j].kind == CM_ID && !(j > i + 2 && cm_is(j - 2, "cleanup"))) cm_t[j].how = CM_MEMBER;
            continue;
        }
        if ((cm_is(i, "asm") || cm_is(i, "__asm__") || cm_is(i, "__asm"))) {   /* [name] names an operand */
            int j = i + 1;
            while (j < e && cm_t[j].kind == CM_ID) j++;
            if (cm_ch(j, e, '(')) for (int k = j; k < cm_t[j].mate; k++)
                if (cm_ch(k, e, '[') && cm_t[k].mate == k + 2 && cm_t[k + 3].kind == CM_STR) cm_t[k + 1].how = CM_MEMBER;
            continue;
        }
        if ((cm_is(i, "offsetof") || cm_is(i, "__builtin_offsetof")) && cm_ch(i + 1, e, '(')) {
            int j = i + 2, end = cm_t[i + 1].mate;
            while (j < end && !cm_ch(j, e, ',')) j = cm_t[j].mate > j ? cm_t[j].mate + 1 : j + 1;
            for (; j < end; j = cm_t[j].mate > j ? cm_t[j].mate + 1 : j + 1) if (cm_t[j].kind == CM_ID) cm_t[j].how = CM_MEMBER;
            continue;
        }
        int en = cm_is(i, "enum");
        if (cm_t[i].how || (!en && !cm_is(i, "struct") && !cm_is(i, "union"))) continue;
        int j = cm_note(i + 1, e), tag = -1;
        if (j < e && cm_t[j].kind == CM_ID) { tag = j; cm_t[j].how = CM_TAGPOS; j = cm_note(j + 1, e); }
        int body = cm_ch(j, e, '{') ? j : -1;
        if (file && tag >= 0 && (body >= 0 || cm_ch(j, e, ';')) &&
            !cm_add(tag, unit, CM_TAG, body >= 0 ? CM_DEFINED : 0, i, i, body)) return 0;
        if (body < 0) continue;
        int end = cm_t[body].mate;
        j = body + 1;
        if (en) {
            for (int first = 1; j < end; first = cm_ch(j, e, ','), j = cm_t[j].mate > j ? cm_t[j].mate + 1 : j + 1)
                if (first && cm_t[j].kind == CM_ID && file && !cm_add(j, unit, CM_CONST, CM_DEFINED, i, i, body)) return 0;
            continue;
        }
        while (j < end) {
            if (cm_ch(j, e, ';')) { j++; continue; }
            CmSpec sp = cm_spec(j, end);
            int at = sp.end;
            while (at < end && !cm_ch(at, e, ';')) {
                CmChain c = {0, -1};
                at = cm_decl(at, end, &c);
                if (c.name >= 0) cm_t[c.name].how = CM_MEMBER;
                while (at < end && !cm_ch(at, e, ',') && !cm_ch(at, e, ';')) at = cm_t[at].mate > at ? cm_t[at].mate + 1 : at + 1;
                if (cm_ch(at, e, ',')) at++;
            }
            j = at + 1;
        }
    }
    return 1;
}

/* ---- B10: can a user of the module work with the types of an exported name? ---- */
static int cm_unit, cm_owner;                          /* the module and the exported name (a CmName) being checked */
static int cm_no(int tok, const char *mid, const char *end) {
    int at = cm_n[cm_owner].tok;
    cm_at(cm_t[at].at, "exported "); cm_mt(at); cxm_m((char *)mid); if (tok >= 0) cm_mt(tok); cxm_m((char *)end);
    return cxm_fail();
}
static int cm_type(CmSpec sp, CmChain *c, int param, int depth);
static int cm_params(int open, int depth) {
    int i = open + 1, e = cm_t[open].mate;
    while (i < e) {
        int end = i;
        while (end < e && !cm_ch(end, e, ',')) end = cm_t[end].mate > end ? cm_t[end].mate + 1 : end + 1;
        if (!cm_ch(i, e, '.')) {
            CmSpec sp = cm_spec(i, end);
            CmChain c = {0, -1};
            cm_decl(sp.end, end, &c);
            if (cm_type(sp, &c, 1, depth)) return 1;
        }
        i = end + 1;
    }
    return 0;
}
/* The records or typedefs A and B of two C modules have to be one type: the program is refused unless the front end, which
   knows the members, finds each of them at the same place in both. */
static int cm_equal(int a, int b) {
    for (int i = 0; i < cm_neq; i += 2) if (cm_eq[i] == a && cm_eq[i + 1] == b) return 1;
    if (!cm_grow((void **)&cm_eq, &cm_ceq, cm_neq + 2, sizeof *cm_eq)) return 0;
    cm_eq[cm_neq++] = a; cm_eq[cm_neq++] = b;
    return 1;
}
/* both are definitions with the same keyword, struct or union */
static int cm_alike(int a, int b) { return cm_n[a].flags & cm_n[b].flags & CM_DEFINED && cm_same(cm_n[a].spec, cm_n[b].spec); }
/* the exported type of a C module that the checked one uses, with the name of its entry d; or -1 */
static int cm_lender(int d) {
    for (int v = 0; v < cxm_n; v++) {
        if (v == cm_unit || !cxm_cmod[v] || !cxm_reach[cm_unit][v]) continue;
        int o = cm_look(v, cm_n[d].tok, cm_n[d].kind == CM_TAG);
        if (o < 0 || cm_n[o].flags & CM_SYSTEM || cm_n[o].kind != cm_n[d].kind || !(cm_n[o].flags & (CM_PUBLIC | CM_OPEN))) continue;
        if (cm_n[d].kind == CM_TAG ? cm_alike(d, o) : cm_spec(cm_n[o].spec, cm_nt).body >= 0) return o;
    }
    return -1;
}
/* the base type sp, used by value or behind a pointer; name: the typedef it was reached by, or -1 */
static int cm_base(CmSpec sp, int value, int name, int depth) {
    static const char *const lists[] = {"va_list", "__builtin_va_list", "__gnuc_va_list", 0};
    static const char *const records[] = {"div_t", "ldiv_t", "lldiv_t", "imaxdiv_t", "fpos_t", "mbstate_t", "sigset_t", "fd_set", "FILE",
        "DIR", "jmp_buf", "sigjmp_buf", "pthread_mutex_t", "pthread_cond_t", "pthread_attr_t", "siginfo_t", "stack_t", "glob_t", 0};
    int member = cm_n[cm_owner].kind != CM_FN;
    if (sp.type >= 0) {
        if (cm_in(sp.type, lists)) return cm_no(sp.type, member ? " has a member of type " : " takes or returns ", ", which cannot leave a C module");
        int d = cm_look(cm_unit, sp.type, 0);
        if (d < 0 || cm_n[d].kind != CM_TYPE || cm_n[d].flags & CM_SYSTEM) {
            if (value && cm_in(sp.type, records)) return cm_no(sp.type, member ? " has a member of type " : " takes or returns by value ", ", which comes from a system header");
            return 0;
        }
        if (depth > 64) return cm_no(sp.type, " uses ", " through more than 64 typedefs");
        CmSpec under = cm_spec(cm_n[d].spec, cm_nt);
        if (cm_n[d].flags & CM_PUBLIC && under.body >= 0) return 0;
        CmChain c = {0, -1};
        cm_decl(cm_n[d].decl, cm_nt, &c);
        if (!c.n) return cm_base(under, value, sp.type, depth + 1);
        return cm_type(under, &c, value == 2, depth + 1);
    }
    if (sp.tag < 0 || cm_is(sp.tag, "enum")) return 0;
    int tag = cm_note(sp.tag + 1, cm_nt);
    if (cm_t[tag].kind != CM_ID) {                     /* no tag: part of an exported record, or only a typedef name */
        if (name < 0) return 0;
        int own = cm_look(cm_unit, name, 0), lent = own < 0 ? -1 : cm_lender(own);
        if (lent >= 0) return !cm_equal(own, lent);
        return cm_no(name, member ? " needs " : " uses ", ", a struct or union without a tag that is not exported; give it a tag or export it");
    }
    int r = cm_look(cm_unit, tag, 1);
    if (r < 0 || cm_n[r].flags & CM_SYSTEM || (value && !(cm_n[r].flags & CM_DEFINED))) {
        if (!value) return 0;
        return cm_no(tag, member ? " has a member of type struct or union " : " takes or returns by value the struct or union ", ", which is not defined in this module; a type from a system header cannot be used by value");
    }
    if (cm_n[r].flags & (CM_PUBLIC | CM_OPEN)) return 0;
    int lent = value ? cm_lender(r) : -1;
    if (lent >= 0) return !cm_equal(r, lent);
    if (value) return cm_no(tag, member ? " has a member of type struct or union " : " takes or returns by value the struct or union ", ", which is not exported");
    for (int i = 0; i < cm_nn; i++) if (cm_n[i].unit == cm_unit && cm_n[i].kind == CM_TAG && cm_same(cm_n[i].tok, tag)) cm_n[i].flags |= CM_SHOWN;
    return 0;
}
static int cm_type(CmSpec sp, CmChain *c, int param, int depth) {
    if (c->over) return cm_no(-1, " has a type of more than 16 pointers, arrays and functions", "");
    for (int k = 0; k < c->n; k++) if (c->op[k] == 'f' && cm_params(c->open[k], depth)) return 1;
    int value = !c->n ? param ? 2 : 1 : c->op[c->n - 1] != 'p' && !(param && c->n == 1 && c->op[0] == 'a');
    return cm_base(sp, value, -1, depth);
}
/* the members of an exported record whose '{' is body */
static int cm_members(int body, int depth) {
    int i = body + 1, e = cm_t[body].mate;
    while (i < e) {
        if (cm_ch(i, e, ';')) { i++; continue; }
        CmSpec sp = cm_spec(i, e);
        int j = sp.end, tag = sp.tag >= 0 ? cm_note(sp.tag + 1, e) : -1;
        int own = sp.body >= 0 && !cm_is(sp.tag, "enum") && tag == sp.body;
        if (own && depth >= 64) return cm_no(-1, " has more than 64 records inside each other", "");
        if (own && cm_members(sp.body, depth + 1)) return 1;
        while (j < e && !cm_ch(j, e, ';')) {
            CmChain c = {0, -1};
            j = cm_decl(j, e, &c);
            if (!own && cm_type(sp, &c, 0, 0)) return 1;
            while (j < e && !cm_ch(j, e, ',') && !cm_ch(j, e, ';')) j = cm_t[j].mate > j ? cm_t[j].mate + 1 : j + 1;
            if (cm_ch(j, e, ',')) j++;
        }
        i = j + 1;
    }
    return 0;
}

/* set flags on every entry of the unit with the spelling and space of entry d */
static void cm_flag(int d, int flags) {
    CmTok *t = &cm_t[cm_n[d].tok];
    for (int i = cm_hash[cm_h(cm_s + t->at, t->len) & 4095]; i; i = cm_n[i - 1].next) {
        CmName *n = &cm_n[i - 1];
        if (n->unit == cm_n[d].unit && (n->kind == CM_TAG) == (cm_n[d].kind == CM_TAG) && cm_same(n->tok, cm_n[d].tok)) n->flags |= flags;
    }
}
static void cm_consts(int unit, int body) {
    for (int i = 0; i < cm_nn; i++) if (cm_n[i].unit == unit && cm_n[i].kind == CM_CONST && cm_n[i].body == body) cm_flag(i, CM_PUBLIC);
}
/* the export lines of module u: each names a function or a type that the module defines */
static int cm_exports(int u) {
    for (int k = 0; k < cxm_nsym; k++) {
        if (cxm_symu[k] != u || cxm_symk[k] == 6) continue;
        char *s = cxm_sym[k], *why = 0;
        int sp = 0;
        while (s[sp] && s[sp] != ' ') sp++;
        int tag = s[sp] == ' ', d = cm_find(u, tag ? s + sp + 1 : s, cxm_len(tag ? s + sp + 1 : s), tag);
        if (d < 0 || cm_n[d].flags & CM_SYSTEM || !(cm_n[d].flags & CM_DEFINED)) why = " but does not define it";
        else if (tag && !(cm_t[cm_n[d].spec].len == sp && !memcmp(cm_s + cm_t[cm_n[d].spec].at, s, (size_t)sp))) why = " but defines it as another kind of type";
        else if (cm_n[d].kind == CM_VAR) why = ", a variable; make it static and export a function";
        else if (cm_n[d].kind == CM_CONST) why = ", an enum constant; export its enum";
        else if (cm_n[d].kind == CM_FN) {
            cm_flag(d, CM_PUBLIC);
            for (int i = 0; i < cm_nn && !why; i++)
                if (cm_n[i].unit == u && cm_n[i].kind == CM_FN && cm_n[i].flags & CM_STATIC && cm_same(cm_n[i].tok, cm_n[d].tok)) why = "; it is static";
        }
        if (why) {
            cxm_start(u, cxm_syml[k]); cxm_m("module "); cxm_m(cxm_name[u]); cxm_m(" exports "); cxm_m(s); cxm_m(why);
            return cxm_fail();
        }
        cm_flag(d, CM_PUBLIC);
        if (tag) {
            if (cm_is(cm_n[d].spec, "enum")) cm_consts(u, cm_n[d].body);
            if (!cm_grow((void **)&cm_pub, &cm_cpub, cm_npub + 1, sizeof *cm_pub)) return 1;
            cm_pub[cm_npub++] = d;
        }
        if (cm_n[d].kind != CM_TYPE) continue;
        CmSpec ty = cm_spec(cm_n[d].spec, cm_nt);
        CmChain c = {0, -1};
        cm_decl(cm_n[d].decl, cm_nt, &c);
        if (c.n || ty.body < 0) continue;              /* `typedef struct S T;` alone names a type that stays closed */
        if (cm_is(ty.tag, "enum") && ty.body >= 0) cm_consts(u, ty.body);
        int name = cm_note(ty.tag + 1, cm_nt), r = cm_t[name].kind == CM_ID ? cm_look(u, name, 1) : -1;
        if (r < 0 || cm_n[r].flags & CM_OPEN) continue;
        cm_flag(r, CM_OPEN);
        if (!cm_grow((void **)&cm_o, &cm_co, cm_nopen + 1, sizeof *cm_o)) return 1;
        cm_o[cm_nopen++] = r;
    }
    return 0;
}
/* B10 for each of them, once all are known */
static int cm_signatures(int u) {
    cm_unit = u;
    for (int i = 0; i < cm_nn; i++) {
        CmName *n = &cm_n[i];
        if (n->unit != u) continue;
        if (n->kind == CM_FN && n->flags & CM_DEFINED && cxm_eqn(cm_s + cm_t[n->tok].at, cm_t[n->tok].len, "main")) {
            cm_at(cm_t[n->tok].at, "C module "); cxm_m(cxm_name[u]); cxm_m(" defines main (a used module is a library)");
            return cxm_fail();
        }
        if (!(n->flags & CM_DEFINED) || !(n->flags & (CM_PUBLIC | CM_OPEN)) || n->kind == CM_CONST) continue;
        cm_owner = i;
        if (n->kind == CM_TAG) {
            if (n->body >= 0 && !cm_is(n->spec, "enum") && cm_members(n->body, 0)) return 1;
            continue;
        }
        CmSpec sp = cm_spec(n->spec, cm_nt);
        CmChain c = {0, -1};
        cm_decl(n->decl, cm_nt, &c);
        if (n->kind == CM_TYPE && !c.n && sp.tag >= 0 && sp.body < 0) {
            if (cm_base(sp, 0, -1, 0)) return 1;
            continue;
        }
        if (n->kind == CM_TYPE && !c.n && sp.tag >= 0) {
            if (sp.body >= 0 && !cm_is(sp.tag, "enum") && cm_t[cm_note(sp.tag + 1, cm_nt)].kind != CM_ID && cm_members(sp.body, 0)) return 1;
            continue;
        }
        if (cm_type(sp, &c, 0, 0)) return 1;
    }
    return 0;
}

/* ---- names ---- */
#define CM_PREFIX "__cxm"
/* The new spelling, at OUT with room for 80, of the name of L characters at S in unit u; its size with the 0.  The name
   tables of the back ends hold 63 characters: a longer one keeps its start and ends with a hash of the whole, so that two
   long names never become one. */
static int cm_spell(char *out, int u, const char *s, int l) {
    int k = 0;
    for (const char *p = CM_PREFIX; *p; p++) out[k++] = *p;
    if (u >= 100) out[k++] = (char)('0' + u / 100);
    if (u >= 10) out[k++] = (char)('0' + u / 10 % 10);
    out[k++] = (char)('0' + u % 10); out[k++] = '_';
    int room = 62 - k, keep = l <= room ? l : room - 17;
    for (int i = 0; i < keep; i++) out[k++] = s[i];
    if (keep < l) {
        unsigned long long h = 14695981039346656037ull;
        for (int i = 0; i < l; i++) h = (h ^ (unsigned char)s[i]) * 1099511628211ull;
        out[k++] = '_';
        for (int i = 60; i >= 0; i -= 4) out[k++] = "0123456789abcdef"[h >> i & 15];
    }
    out[k++] = 0;
    return k;
}
/* the new spelling of entry d */
static int cm_new(int d) {
    CmName *n = &cm_n[d];
    if (n->text >= 0) return n->text;
    if (!cm_grow((void **)&cm_pool, &cm_cp, cm_np + 80, 1)) return -1;
    n->text = cm_np;
    cm_np += cm_spell(cm_pool + cm_np, n->unit, cm_s + cm_t[n->tok].at, cm_t[n->tok].len);
    return n->text;
}
/* 1 when v is a C module that does not list NAME: if v has the name, its text has it as OUT, with room for 80 */
int cxm_c_private(int v, const char *name, char *out) {
    if (!cxm_cmod[v] || cxm_hasfn(v, (char *)name) || cxm_shows(v, (char *)name, 0)) return 0;
    cm_spell(out, v, name, cxm_len((char *)name));
    return 1;
}
static int cm_edit(int t, int text) {
    if (text < 0 || !cm_grow((void **)&cm_e, &cm_ce, cm_ne + 1, sizeof *cm_e)) return 0;
    cm_e[cm_ne].at = cm_t[t].at; cm_e[cm_ne].len = cm_t[t].len; cm_e[cm_ne++].text = text;
    return 1;
}
/* a function or variable that other files could take for theirs by its name */
static int cm_extern(CmName *n) {
    if (n->flags & CM_SYSTEM || !(n->flags & CM_DEFINED) || (n->kind != CM_FN && n->kind != CM_VAR)) return 0;
    return cxm_cmod[n->unit] ? n->flags & CM_PUBLIC : !(n->flags & CM_STATIC);
}
/* how unit w writes entry d of a module it uses: 1 by its own name, 2 by an alias of w's k-th use */
static int cm_uses(int w, int d, int *k) {
    CmTok *t = &cm_t[cm_n[d].tok];
    for (*k = 0; *k < cxm_nuse[w]; ++*k) {
        if (cxm_use[w][*k] != cm_n[d].unit || cxm_isqual(w, *k)) continue;
        if (!cxm_usym[w][*k][0]) return 1;
        if (cxm_eqn(cm_s + t->at, t->len, cxm_usym[w][*k])) return cxm_ualias[w][*k][0] ? 2 : 1;
    }
    return 0;
}
/* The public name of a C module that token T of unit w means by an alias, of its own or of the module; -1: none, or no alias
   of a C module; -2: the module does not export the name, which cxm_missing keeps */
static int cm_alias(int w, int t) {
    char *word;
    const char *rest;
    int tag = cm_t[t].how == CM_TAGPOS, l = cm_t[t].len;
    for (int k = 0; k < cxm_nuse[w]; k++)
        if (cxm_usym[w][k][0] && cxm_ualias[w][k][0] && cxm_cmod[cxm_use[w][k]] && cxm_eqn(cm_s + cm_t[t].at, l, cxm_ualias[w][k]))
            return cm_find(cxm_use[w][k], cxm_usym[w][k], cxm_len(cxm_usym[w][k]), tag);
    if (!memchr(cm_s + cm_t[t].at, CXM_COLONS[0] & 255, (size_t)l)) return -1;
    word = cxm_keepx(cm_s + cm_t[t].at, l);
    int v = cxm_qualified(w, word, &rest);
    if (v < 0 || !cxm_cmod[v]) return -1;
    int d = cm_find(v, rest, cxm_len((char *)rest), tag);
    if (d >= 0 && cm_n[d].flags & CM_PUBLIC) return d;
    char where[CXM_PATHW + 16];
    int n = cm_where(cm_t[t].at, where, sizeof where) ? cxm_len(where) : 0, line = 0;
    while (n > 0 && where[n - 1] != ':') n--;
    for (int i = n; n && where[i]; i++) line = line * 10 + where[i] - '0';
    where[n ? n - 1 : 0] = 0;
    cxm_missing(v, where, line, "", rest, CXM_MISS_ALIAS);
    return -2;
}
/* The public name d of a C module and what .cx modules have by that name.  A file that sees both means the public one, which
   takes a new name; two public ones are refused where a file writes the name, also when they are declared alike. */
static int cm_apart(int d, int units, const int *orig) {
    CmName *n = &cm_n[d];
    int v = n->unit, tag = n->kind == CM_TAG;
    char *name;
    for (int i = cm_hash[cm_h(cm_s + cm_t[n->tok].at, cm_t[n->tok].len) & 4095]; i; i = cm_n[i - 1].next) {
        CmName *o = &cm_n[i - 1];
        int x = o->unit, both = 0;
        if (x == v || !cxm_iscx[x] || cxm_cmod[x] || !(o->flags & CM_DEFINED) || (o->kind == CM_TAG) != tag || !cm_same(o->tok, n->tok) ||
            (n->kind == CM_FN && (o->kind == CM_FN || o->kind == CM_VAR)) || (n->kind == CM_CONST && o->kind == CM_FN)) continue; /* cxm_constant_standing */
        name = cxm_keepx(cm_s + cm_t[n->tok].at, cm_t[n->tok].len);
        int shown = cxm_shows(x, name, 0) && cm_n[i - 1].kind != CM_VAR;
        for (int p = 0; p < units; p++) {
            int w = orig[p];
            if (w == x || w == v || !cxm_reach[w][x] || !cxm_reach[w][v] || cxm_hidden(w, v, name)) continue;
            both = 1;
            for (int t = cm_first[p]; shown && !cxm_hidden(w, x, name) && t < cm_first[p + 1]; t++) {
                if (cm_t[t].kind != CM_ID || cm_t[t].how == CM_MEMBER || (cm_t[t].how == CM_TAGPOS) != tag || !cm_same(t, n->tok)) continue;
                int own = cm_look(w, t, tag);
                if (own >= 0 && cm_n[own].flags & CM_DEFINED) break;
                cm_at(cm_t[t].at, ""); cxm_m(name); cxm_m(" is exported by both "); cxm_m(cxm_name[v]); cxm_m(" and "); cxm_m(cxm_name[x]);
                return cxm_fail();
            }
        }
        if (both) cm_flag(d, CM_RENAME);
    }
    return 0;
}
/* The names that two C modules export: a struct or union, or a typedef of one, is one type in both.  The front end compares them. */
static int cm_twins(void) {
    for (int i = 0; i < cxm_ntwin; i += 2) {
        int d[2], one = 1;
        for (int k = 0; k < 2; k++) {
            char *s = cxm_sym[cxm_twin[i + k]], *bare = cxm_bare(s);
            d[k] = cm_find(cxm_symu[cxm_twin[i + k]], bare, cxm_len(bare), bare != s);
            if (d[k] < 0) return 1;
            if (cm_n[d[k]].kind == CM_TAG) continue;
            CmSpec sp = cm_spec(cm_n[d[k]].spec, cm_nt);
            CmChain c = {0, -1};
            cm_decl(cm_n[d[k]].decl, cm_nt, &c);
            if (cm_n[d[k]].kind != CM_TYPE || c.n || c.over || sp.tag < 0 || cm_is(sp.tag, "enum")) one = 0;
        }
        if (!one) return cxm_both(cxm_twin[i], cxm_twin[i + 1]);
        if (!cm_equal(d[0], d[1])) return 1;
    }
    return 0;
}
/* Which definitions of other files need a new name: a C module writes the same name and means another thing by it, or
   a file uses the name under an alias. */
static int cm_clashes(int units, const int *orig) {
    int k;
    for (int d = 0; d < cm_nn; d++)
        if (cxm_cmod[cm_n[d].unit] && (cm_n[d].flags & (CM_PUBLIC | CM_DEFINED | CM_RENAME)) == (CM_PUBLIC | CM_DEFINED) && cm_apart(d, units, orig)) return 1;
    for (int p = 0; p < units; p++) {
        int b = orig[p];
        int aliases = 0;
        for (k = 0; k < cxm_nuse[b]; k++) aliases = aliases || (cxm_cmod[cxm_use[b][k]] && cxm_ualias[b][k][0]);
        for (int t = cm_first[p]; aliases && t < cm_first[p + 1]; t++) {
            int d = cm_t[t].kind == CM_ID && cm_t[t].how != CM_MEMBER ? cm_alias(b, t) : -1;
            if (d >= 0) cm_flag(d, CM_RENAME);
        }
        if (!cxm_cmod[b]) continue;
        for (int t = cm_first[p]; t < cm_first[p + 1]; t++) {
            if (cm_t[t].kind != CM_ID || cm_t[t].how) continue;
            int own = 0;
            for (int i = cm_hash[cm_h(cm_s + cm_t[t].at, cm_t[t].len) & 4095]; i; i = cm_n[i - 1].next) {
                CmName *n = &cm_n[i - 1];
                if (n->unit == b || n->flags & CM_RENAME || !cm_extern(n) || !cm_same(n->tok, t) || cm_is(t, "main")) continue;
                if (!own) { int d = cm_look(b, t, 0); own = d >= 0 && cm_n[d].flags & CM_DEFINED && (!(cm_n[d].flags & CM_PUBLIC) || (cm_n[d].kind == CM_CONST && n->kind == CM_FN)) ? 1 : 2; }
                if (own == 2 && cm_uses(b, i - 1, &k) != 1) cm_flag(i - 1, CM_RENAME);
            }
        }
    }
    return 0;
}
/* the type, tag or constant with a new name that token t means in unit w, which reaches its C module, also through other
   modules; D: the entry of w itself.  -1: none */
static int cm_renamed(int w, int t, int d) {
    char *name;
    if (d >= 0 && cm_n[d].flags & CM_DEFINED) return -1;
    for (int i = cm_hash[cm_h(cm_s + cm_t[t].at, cm_t[t].len) & 4095]; i; i = cm_n[i - 1].next) {
        CmName *n = &cm_n[i - 1];
        if ((n->flags & (CM_RENAME | CM_PUBLIC | CM_DEFINED)) != (CM_RENAME | CM_PUBLIC | CM_DEFINED) || !cxm_cmod[n->unit] || n->kind == CM_FN ||
            (n->kind == CM_TAG) != (cm_t[t].how == CM_TAGPOS) || !cm_same(n->tok, t)) continue;
        name = cxm_keepx(cm_s + cm_t[t].at, cm_t[t].len);
        if (cxm_reach[w][n->unit] && !cxm_hidden(w, n->unit, name)) return i - 1;
    }
    return -1;
}
/* the entry whose new name token t of unit w takes, -1 for none, -2 after a refusal */
static int cm_target(int w, int t) {
    int k, d = cm_alias(w, t);
    if (d != -1) return d;
    d = cm_look(w, t, cm_t[t].how == CM_TAGPOS);
    if (cm_t[t].how == CM_TAGPOS) {
        int shown = -1;
        for (k = 0; k < cxm_nuse[w]; k++) {
            int v = cxm_use[w][k], o = cxm_cmod[v] ? cm_look(v, t, 1) : -1;
            if (o < 0 || o == shown || !(cm_n[o].flags & CM_SHOWN) || cm_n[o].flags & CM_PUBLIC) continue;
            if (d >= 0 && cm_n[d].flags & CM_DEFINED) shown = d;
            if (shown >= 0 && cxm_cmod[cm_n[shown].unit] && cm_alike(shown, o)) {
                if (!cm_equal(shown, o)) return -2;
                continue;
            }
            if (shown >= 0) {
                cm_at(cm_t[t].at, "struct or union "); cm_mt(t); cxm_m(" is ");
                char where[CXM_PATHW + 16];
                if (shown == d) {
                    cxm_m("defined here and is also a type that the used module "); cxm_m(cxm_name[v]); cxm_m(" shows");
                } else { cxm_m("shown by the two used modules "); cxm_m(cxm_name[cm_n[shown].unit]); cxm_m(" and "); cxm_m(cxm_name[v]); }
                if (cm_where(cm_t[cm_n[o].tok].at, where, sizeof where)) { cxm_m(" ("); cxm_m(where); cxm_m(")"); }
                cxm_fail();
                return -2;
            }
            shown = o;
        }
        if (cxm_cmod[w] && d >= 0) return cm_n[d].flags & CM_SYSTEM || (cm_n[d].flags & CM_PUBLIC && !(cm_n[d].flags & CM_RENAME)) ? -1 : d;
        return shown >= 0 ? shown : cm_renamed(w, t, d);
    }
    if (cxm_cmod[w] && d >= 0) {
        if (cm_n[d].flags & CM_SYSTEM) return -1;
        if (cm_n[d].flags & CM_DEFINED) return !(cm_n[d].flags & CM_PUBLIC) || cm_n[d].flags & CM_RENAME ? d : -1;
    }
    for (int i = cm_hash[cm_h(cm_s + cm_t[t].at, cm_t[t].len) & 4095]; i; i = cm_n[i - 1].next) {
        CmName *n = &cm_n[i - 1];
        if (!(n->flags & CM_RENAME) || !cm_extern(n) || !cm_same(n->tok, t)) continue;
        if (n->unit == w || cm_uses(w, i - 1, &k) == 1 || (!cxm_cmod[w] && !cxm_cmod[n->unit])) return i - 1;
    }
    return cm_renamed(w, t, d);
}
/* The hashes of the names for which cm_target can give an entry: those of a C module and those with a new name. */
static unsigned char cm_wanted[4096];
static void cm_want(void) {
    memset(cm_wanted, 0, sizeof cm_wanted);
    for (int h = 0; h < 4096; h++)
        for (int i = cm_hash[h]; i && !cm_wanted[h]; i = cm_n[i - 1].next) cm_wanted[h] = cxm_cmod[cm_n[i - 1].unit] || cm_n[i - 1].flags & CM_RENAME;
}
/* 1 when unit w has a name of a C module under another name */
static int cm_picks(int w) {
    for (int k = 0; k < cxm_nuse[w]; k++) if (cxm_usym[w][k][0] && cxm_ualias[w][k][0] && cxm_cmod[cxm_use[w][k]]) return 1;
    return 0;
}
/* 1 when token t of a unit that picks no name can be such a name; a byte above 127 may stand for :: */
static int cm_may(int t) {
    unsigned h = 2166136261u, high = 0;
    for (const unsigned char *s = (const unsigned char *)cm_s + cm_t[t].at, *e = s + cm_t[t].len; s < e; s++) { h = (h ^ *s) * 16777619u; high |= *s; }
    return high > 127 || cm_wanted[h & 4095];
}
/* Read and check the C modules in text, whose p-th unit (orig[p] in the plan) ends at end[p].  0 when there is nothing
   to do or all is well; cxm_edits then gives the changes in order.  1 after a refusal. */
static int cm_none(int at) { return 0; }
static int cm_nowhere(int at, char *out, int cap) { return 0; }
/* The C module u is preprocessed: text[b..e).  Which types, tags and constants it gives is known now, before the files that
   use it are read, and a macro that a .cx module keeps to itself does not stand in front of them. */
int cxm_learn(int u, char *text, size_t b, size_t e) {
    char *name;
    if (e > 0x7fffffff) return 0;                      /* cxm_isolate refuses it */
    cm_nt = cm_nn = 0;
    cm_s = text; cm_supplied = cm_none; cm_where = cm_nowhere;
    for (int i = 0; i < 4096; i++) cm_hash[i] = 0;
    if (!cm_lex((int)b, (int)e, 0) || !cm_items(u, 0, cm_nt) || !cm_records(u, 0, cm_nt, 0)) return 1;
    for (int k = 0, had = cxm_nsym; k < had; k++) {
        if (cxm_symu[k] != u) continue;
        char *s = cxm_bare(cxm_sym[k]);
        int d = cm_find(u, s, cxm_len(s), s != cxm_sym[k]);
        if (d < 0 || (cm_n[d].kind != CM_TYPE && cm_n[d].kind != CM_TAG)) continue;
        cm_flag(d, CM_PUBLIC);
        int body = cm_n[d].kind == CM_TAG ? cm_n[d].body : cm_spec(cm_n[d].spec, cm_nt).body;
        if (body >= 0) cm_consts(u, body);
    }
    for (int i = 0; i < cm_nn; i++) {
        if (!(cm_n[i].flags & CM_PUBLIC)) continue;
        name = cxm_keepx(cm_s + cm_t[cm_n[i].tok].at, cm_t[cm_n[i].tok].len);
        for (int k = 0; k < cxm_nsym; k++) {
            int x = cxm_symu[k];
            if (cxm_symk[k] != 4 || x == u || !cxm_eq(cxm_sym[k], name)) continue;
            for (int w = 0; w < cxm_n; w++) if (cxm_reach[w][u] && cxm_reach[w][x] && !cxm_hidden(w, u, name) && !cxm_hidden(w, x, name)) {
                cxm_start(x, cxm_syml[k]); cxm_m(name); cxm_m(" is exported by both "); cxm_m(cxm_name[u]); cxm_m(" and "); cxm_m(cxm_name[x]);
                return cxm_fail();
            }
        }
        if (cxm_addsym(name, cxm_len(name), u, 0, 6, 0, 0)) return 1;
    }
    return 0;
}
int cxm_isolate(char *text, const size_t *end, const int *orig, int units, int (*supplied)(int), int (*where)(int, char *, int)) {
    int any = 0;
    cm_nt = cm_nn = cm_ne = cm_np = cm_nopen = cm_npub = cm_neq = 0;
    for (int p = 0; p < units; p++) any |= cxm_cmod[orig[p]];
    if (!any) return 0;
    if (end[units - 1] > 0x7fffffff) { cxm_start(-1, 0); cxm_m("program too large for a C module"); return cxm_fail(); }
    if (units + 1 > cm_firstcap) {
        int *q = (int *)realloc(cm_first, sizeof *q * (size_t)(units + 1));
        if (!q) { cxm_start(-1, 0); cxm_m("out of memory for the units of a C module"); return cxm_fail(); }
        cm_first = q; cm_firstcap = units + 1;
    }
    cm_s = text; cm_supplied = supplied; cm_where = where;
    for (int i = 0; i < 4096; i++) cm_hash[i] = 0;
    for (int p = 0; p < units; p++) {
        int names = cm_nn;
        cm_first[p] = cm_nt;
        if (!cm_lex(p ? (int)end[p - 1] : 0, (int)end[p], cxm_cmod[orig[p]])) return 1;
        for (int t = cm_first[p]; t < cm_nt; t++)
            if (cm_t[t].kind == CM_ID && cm_t[t].len > 6 && cm_s[cm_t[t].at] == '_' && !memcmp(cm_s + cm_t[t].at, CM_PREFIX, 5) && cm_s[cm_t[t].at + 5] >= '0' && cm_s[cm_t[t].at + 5] <= '9') {
                cm_at(cm_t[t].at, "names that start with " CM_PREFIX " and a digit belong to the compiler: "); cm_mt(t);
                return cxm_fail();
            }
        if (!cm_items(orig[p], cm_first[p], cm_nt) || !cm_records(orig[p], cm_first[p], cm_nt, names)) return 1;
    }
    cm_first[units] = cm_nt;
    for (int p = 0; p < units; p++) if (cxm_cmod[orig[p]] && (cm_exports(orig[p]) || cm_signatures(orig[p]))) return 1;
    if (cm_clashes(units, orig) || cm_twins()) return 1;
    cm_want();
    for (int p = 0; p < units; p++) {
        int w = orig[p], fn = 0, picks = cm_picks(w);
        for (int t = cm_first[p]; t < cm_first[p + 1]; t++) {
            if (cm_t[t].kind != CM_ID || cm_t[t].how == CM_MEMBER) continue;
            int func = cm_is(t, "__func__") || cm_is(t, "__FUNCTION__") || cm_is(t, "__PRETTY_FUNCTION__");
            if (func) {                                /* the name as it was written */
                while (fn < cm_nn && (cm_n[fn].body < 0 || cm_n[fn].kind != CM_FN || cm_t[cm_n[fn].body].mate < t)) fn++;
                if (fn == cm_nn || t < cm_n[fn].body) continue;
                int d = cm_target(w, cm_n[fn].tok);
                if (d < 0) continue;
                CmTok *n = &cm_t[cm_n[fn].tok];
                if (!cm_grow((void **)&cm_pool, &cm_cp, cm_np + n->len + 3, 1)) return 1;
                int at = cm_np;
                cm_pool[cm_np++] = '"'; memcpy(cm_pool + cm_np, cm_s + n->at, n->len); cm_np += n->len;
                cm_pool[cm_np++] = '"'; cm_pool[cm_np++] = 0;
                if (!cm_edit(t, at)) return 1;
                continue;
            }
            if (!picks && !cm_may(t)) continue;
            int d = cm_target(w, t);
            if (d == -2) return 1;
            if (d >= 0 && !supplied(cm_t[t].at) && !cm_edit(t, cm_new(d))) return 1;
        }
    }
    for (int i = 0; i < cm_nn; i++) {
        CmName *n = &cm_n[i];
        if (cxm_cmod[n->unit] && n->kind == CM_FN && (n->flags & (CM_DEFINED | CM_PUBLIC)) == CM_DEFINED &&
            cxm_addsym(cm_s + cm_t[n->tok].at, cm_t[n->tok].len, n->unit, 0, -2, 0, 0)) return 1;
    }
    for (int i = 0; i < cm_neq; i++) {                 /* the text goes away, and with it a name that stays as it was */
        CmName *n = &cm_n[cm_eq[i]];
        if (n->text >= 0) continue;
        CmTok *t = &cm_t[n->tok];
        if (!cm_grow((void **)&cm_pool, &cm_cp, cm_np + t->len + 1, 1)) return 1;
        n->text = cm_np;
        memcpy(cm_pool + cm_np, cm_s + t->at, t->len); cm_np += t->len;
        cm_pool[cm_np++] = 0;
    }
    return 0;
}
/* The k-th pair of types that must be equal: the modules, the names in the program and what they are, 't' for a typedef, 'T'
   for a tag; 0 after the last pair. */
int cxm_equal(int k, int unit[2], const char *name[2]) {
    if (2 * k >= cm_neq) return 0;
    for (int i = 0; i < 2; i++) {
        CmName *n = &cm_n[cm_eq[2 * k + i]];
        unit[i] = n->unit; name[i] = cm_pool + n->text;
    }
    return cm_n[cm_eq[2 * k]].kind == CM_TYPE ? 't' : 'T';
}
/* whether the tag with this new spelling is that of a type that its module exports by a typedef name */
int cxm_tag_open(const char *name) {
    for (int i = 0; i < cm_npub; i++) if (cm_n[cm_pub[i]].text >= 0 && cxm_eq(cm_pool + cm_n[cm_pub[i]].text, (char *)name)) return 1;
    for (int i = 0; i < cm_nopen; i++) if (cm_n[cm_o[i]].text >= 0 && cxm_eq(cm_pool + cm_n[cm_o[i]].text, (char *)name)) return 1;
    return 0;
}
/* the k-th change: *len characters at *at become the result; 0 after the last one */
const char *cxm_edits(int k, int *at, int *len) {
    if (k >= cm_ne) return 0;
    *at = cm_e[k].at; *len = cm_e[k].len;
    return cm_pool + cm_e[k].text;
}
/* ---- host-driver prelude: non-static function prototypes for one unit ----
   The installed compiler resolves a call to a function defined later in the same
   unit; the host compiler needs a declaration first.  cxm_prelude scans the unit
   text SRC[0..N) with the same item scanner, emits `<declarator>;` for every
   non-static function definition (a static function is not visible to a later
   caller even under the installed compiler, so it is left alone), and returns the
   byte offset in SRC of the first such definition in *OFFP.  The caller splices the
   prototype text there: after the unit's leading type definitions, and with no
   newline, so later line numbers do not move.  Returns the byte length written to
   OUT, 0 when the unit has no non-static function, -1 on overflow or scan failure. */
int cxm_buf(char *src, int n) {
    if (n < 0 || ((!cxm_src || n > cxm_srccap) && cxm_grow_src(n > 0 ? n : 1))) return -1;
    for (int i = 0; i < n; i++) cxm_src[i] = src[i];
    cxm_clean(n);
    return 0;
}
/* identifier NAME[0..NL) appears as a whole token in S[B..E), ignoring string
   and character literals (comments were already blanked by cxm_buf). */
int cxm_hasid(char *s, int b, int e, char *name, int nl) {
    int i; int st; int q;
    i = b;
    while (i < e) {
        if (s[i] == '"' || s[i] == 39) {
            q = s[i]; i = i + 1;
            while (i < e && s[i] != q && s[i] != '\n') { if (s[i] == '\\' && i + 1 < e) i = i + 1; i = i + 1; }
            if (i < e && s[i] == q) i = i + 1;
            continue;
        }
        if (cxm_idch(s[i] & 255)) {
            int u; int same;
            st = i; while (i < e && cxm_idch(s[i] & 255)) i = i + 1;
            if (i - st == nl) {
                same = 1; u = 0;
                while (u < nl) { if (s[st + u] != name[u]) { same = 0; break; } u = u + 1; }
                if (same) return 1;
            }
            continue;
        }
        i = i + 1;
    }
    return 0;
}
/* tag name of the first struct/union/enum in S[B..E), if any */
int cxm_tagname(char *s, int b, int e, int *nb, int *nl) {
    int i; int j;
    i = b;
    while (i < e) {
        i = cxm_tok(s, i, e); if (cxm_tokl == 0) return 0;
        if (cxm_eqn(s + cxm_tokb, cxm_tokl, "struct") || cxm_eqn(s + cxm_tokb, cxm_tokl, "union") ||
            cxm_eqn(s + cxm_tokb, cxm_tokl, "enum")) {
            j = cxm_tok(s, i, e);
            if (cxm_tokl > 0 && cxm_idch(s[cxm_tokb] & 255)) { *nb = cxm_tokb; *nl = cxm_tokl; return 1; }
            return 0;
        }
    }
    return 0;
}
/* signature S[SB..SE) names a type that is declared by a file-scope item only
   after byte P (so inserting the prototype at P would be too early).  Only
   in-unit declarations are considered: a type that comes from a header is
   assumed to be visible already. */
int cxm_typedep_late(char *s, int P, int sb, int se) {
    int j; int nb; int nl; int isfn;
    j = 0;
    while (j < cxm_nitem) {
        if (cxm_ie[j] <= P || cxm_ibody[j] >= 0) { j = j + 1; continue; }
        nb = 0; nl = 0;
        if (cxm_haskw(s, cxm_ib[j], cxm_ie[j], "typedef") &&
            cxm_dname(s, cxm_ib[j], cxm_ie[j], &nb, &nl, &isfn)) {
            if (nl > 0 && cxm_hasid(s, sb, se, s + nb, nl)) return 1;
            nb = 0; nl = 0;
        }
        if (cxm_tagname(s, cxm_ib[j], cxm_ie[j], &nb, &nl) && cxm_hasid(s, sb, se, s + nb, nl)) return 1;
        j = j + 1;
    }
    return 0;
}
/* Emit one `<declarator>;` prototype for function item k into OUT at *NPOS.
   Returns 0 on success, 1 on overflow. */
static int cxm_proto(char *s, int k, char *out, int cap, int *npos) {
    int old; int len; int m;
    old = cxm_nift; cxm_nift = 0;
    if (cxm_emit(cxm_src, cxm_ib[k], cxm_ibody[k])) { cxm_nift = old; return 1; }
    cxm_ift[cxm_nift] = ';'; cxm_nift = cxm_nift + 1;
    len = cxm_nift;
    if (*npos + len > cap - 1) { cxm_nift = old; return 1; }
    m = 0; while (m < len) { out[*npos + m] = cxm_ift[m]; m = m + 1; }
    *npos = *npos + len;
    cxm_nift = old;
    return 0;
}

/* For each non-static function definition that is called from an earlier
   top-level function, emit a prototype.  A prototype is placed immediately
   before the first top-level function definition that calls it, never for a
   function with no earlier call, and skipped when the signature uses a type
   that is not yet declared at that position (this keeps the original failure
   instead of introducing a new one).  Functions in #if regions and static
   functions are left alone.  Returns the number of insertion segments (each
   OFF/PST/PLEN triple addresses a slice of OUT), or -1 on scan failure. */
#define CXM_PKMAX 4096
int cxm_prelude(char *src, int n, int *offs, int *pst, int *pln, char *out, int cap) {
    int k; int j; int nb; int nl; int isfn; int m; int nseg; int npos; int sbeg;
    if (cxm_buf(src, n)) return 0 - 1;
    if (cxm_scan(0, 0)) return 0 - 1;
    if (cxm_nitem > cxm_icap) return 0 - 1;
    k = 0;
    while (k < cxm_nitem) {
        cxm_pk[k] = 0 - 1;
        if (cxm_ibody[k] >= 0 && !cxm_icond[k] &&
            !cxm_haskw(cxm_src, cxm_ib[k], cxm_ibody[k], "typedef") &&
            !cxm_haskw(cxm_src, cxm_ib[k], cxm_ibody[k], "static") &&
            cxm_dname(cxm_src, cxm_ib[k], cxm_ibody[k], &nb, &nl, &isfn) && isfn) {
            j = 0;
            while (j < k) {
                if (cxm_ibody[j] >= 0 && cxm_ie[j] <= cxm_ib[k] &&
                    cxm_hasid(cxm_src, cxm_ibody[j], cxm_ie[j], cxm_src + nb, nl)) {
                    cxm_pk[k] = cxm_ib[j];
                    break;
                }
                j = j + 1;
            }
        }
        k = k + 1;
    }
    nseg = 0; npos = 0;
    m = 0;
    while (m < cxm_nitem) {
        if (cxm_ibody[m] >= 0) {
            int sstart = npos; int any = 0;
            if (nseg >= CXM_PKMAX) return 0 - 1;
            k = 0;
            while (k < cxm_nitem) {
                if (cxm_pk[k] == cxm_ib[m] && !cxm_typedep_late(cxm_src, cxm_ib[m], cxm_ib[k], cxm_ibody[k])) {
                    if (cxm_proto(cxm_src, k, out, cap, &npos)) return 0 - 1;
                    any = 1;
                }
                k = k + 1;
            }
            if (any) {
                offs[nseg] = cxm_ib[m];
                pst[nseg] = sstart;
                pln[nseg] = npos - sstart;
                nseg = nseg + 1;
            }
        }
        m = m + 1;
    }
    if (npos < cap) out[npos] = 0;
    return nseg;
}
