/* Shared zero-emit front-end helpers for cx logic backends (x86_64 and arm64).
 * Provides target-parameterized #if/#ifdef/#elif/#else/#endif dead-branch skipping,
 * lexer helpers, and type-span helpers with zero machine-code emission. */
#ifndef CX_FRONTEND_H
#define CX_FRONTEND_H

#include <ctype.h>
#include <stddef.h>
#include <string.h>

static int cx_fe_is_dead_ifdef(const char *r, int is_arm64, int os_kind) {
    while (*r == ' ' || *r == '\t') r++;
    if (strncmp(r, "_WIN32", 6) == 0 && !isalnum((unsigned char)r[6]) && r[6] != '_')
        return os_kind != 2;
    if (strncmp(r, "__APPLE__", 9) == 0 && !isalnum((unsigned char)r[9]) && r[9] != '_')
        return os_kind != 1;
    if (strncmp(r, "__aarch64__", 11) == 0 && !isalnum((unsigned char)r[11]) && r[11] != '_')
        return !is_arm64;
    if (strncmp(r, "__x86_64__", 10) == 0 && !isalnum((unsigned char)r[10]) && r[10] != '_')
        return is_arm64;
    return 0;
}

static int cx_fe_is_dead_ifndef(const char *r) {
    while (*r == ' ' || *r == '\t') r++;
    if (strncmp(r, "__UNISA__", 9) == 0 && !isalnum((unsigned char)r[9]) && r[9] != '_')
        return 1;
    return 0;
}

static int cx_fe_is_dead_if(const char *q, size_t llen, int is_arm64, int os_kind) {
    const char *nu = strstr(q, "!defined(__UNISA__)");
    const char *ap = strstr(q, "defined(__APPLE__)");
    const char *w3 = strstr(q, "defined(_WIN32)");
    const char *a64 = strstr(q, "defined(__aarch64__)");
    const char *x64 = strstr(q, "defined(__x86_64__)");
    if (nu && (size_t)(nu - q) < llen) return 1;
    if (os_kind != 1 && ap && (size_t)(ap - q) < llen && (ap == q || ap[-1] != '!')) return 1;
    if (os_kind != 2 && w3 && (size_t)(w3 - q) < llen && (w3 == q || w3[-1] != '!')) return 1;
    if (!is_arm64 && a64 && (size_t)(a64 - q) < llen && (a64 == q || a64[-1] != '!')) return 1;
    if (is_arm64 && x64 && (size_t)(x64 - q) < llen && (x64 == q || x64[-1] != '!')) return 1;
    return 0;
}

/* Try to skip a dead preprocessor branch starting at *pp (which points at '#').
 * Returns 1 if *pp was advanced past a dead branch, 0 otherwise. */
static int cx_fe_try_skip_pp_branch(const char **pp, int is_arm64, int os_kind) {
    const char *p = *pp;
    const char *q = p + 1;
    while (*q == ' ' || *q == '\t') q++;
    const char *eol = strchr(q, '\n');
    size_t llen = eol ? (size_t)(eol - q) : strlen(q);

    if ((strncmp(q, "else", 4) == 0 && (q[4] == ' ' || q[4] == '\t' || q[4] == '\n' || q[4] == '\r' || q[4] == 0)) ||
        (strncmp(q, "elif", 4) == 0 && (q[4] == ' ' || q[4] == '\t'))) {
        while (*p && *p != '\n') p++;
        if (*p == '\n') p++;
        int depth = 1;
        while (*p && depth > 0) {
            const char *ls = p;
            while (*ls == ' ' || *ls == '\t') ls++;
            if (*ls == '#') {
                ls++;
                while (*ls == ' ' || *ls == '\t') ls++;
                if (strncmp(ls, "if", 2) == 0) depth++;
                else if (strncmp(ls, "endif", 5) == 0) depth--;
            }
            while (*p && *p != '\n') p++;
            if (*p == '\n') p++;
        }
        *pp = p;
        return 1;
    }

    int is_dead = 0;
    if (strncmp(q, "ifdef", 5) == 0 && (q[5] == ' ' || q[5] == '\t')) {
        is_dead = cx_fe_is_dead_ifdef(q + 5, is_arm64, os_kind);
    } else if (strncmp(q, "ifndef", 6) == 0 && (q[6] == ' ' || q[6] == '\t')) {
        is_dead = cx_fe_is_dead_ifndef(q + 6);
    } else if (strncmp(q, "if", 2) == 0 && (q[2] == ' ' || q[2] == '\t')) {
        is_dead = cx_fe_is_dead_if(q, llen, is_arm64, os_kind);
    }
    if (!is_dead) return 0;

    while (*p && *p != '\n') p++;
    if (*p == '\n') p++;
    int depth = 1;
    while (*p && depth > 0) {
        const char *ls = p;
        while (*ls == ' ' || *ls == '\t') ls++;
        if (*ls == '#') {
            ls++;
            while (*ls == ' ' || *ls == '\t') ls++;
            if (strncmp(ls, "if", 2) == 0) depth++;
            else if (strncmp(ls, "endif", 5) == 0) { depth--; }
            else if (depth == 1 && strncmp(ls, "else", 4) == 0) { depth = 0; }
            else if (depth == 1 && strncmp(ls, "elif", 4) == 0) {
                const char *eeol = strchr(ls, '\n');
                size_t elen = eeol ? (size_t)(eeol - ls) : strlen(ls);
                if (!cx_fe_is_dead_if(ls, elen, is_arm64, os_kind)) depth = 0;
            }
        }
        while (*p && *p != '\n') p++;
        if (*p == '\n') p++;
    }
    *pp = p;
    return 1;
}

static int cx_fe_peek_kw_at(const char *p, const char *kw) {
    size_t n = strlen(kw);
    if (strncmp(p, kw, n) != 0) return 0;
    char c = p[n];
    return !(isalnum((unsigned char)c) || c == '_');
}

static int cx_fe_read_ident_at(const char **pp, char out[64]) {
    const char *p = *pp;
    if (!(isalpha((unsigned char)*p) || *p == '_')) return 0;
    int i = 0;
    while ((isalnum((unsigned char)*p) || *p == '_') && i < 63) {
        out[i++] = *p++;
    }
    out[i] = 0;
    *pp = p;
    return 1;
}

static int cx_fe_is_i32_type_span(const char *s, const char *e) {
    int has_int = 0, has_long = 0, has_ptr = 0, has_short = 0, has_char = 0;
    const char *q = s;
    while (q < e) {
        if (*q == '*') { has_ptr = 1; q++; continue; }
        if (isalpha((unsigned char)*q) || *q == '_') {
            const char *w = q;
            while (q < e && (isalnum((unsigned char)*q) || *q == '_')) q++;
            size_t wl = (size_t)(q - w);
            if ((wl == 3 && memcmp(w, "int", 3) == 0) ||
                (wl == 7 && memcmp(w, "int32_t", 7) == 0) ||
                (wl == 8 && memcmp(w, "uint32_t", 8) == 0)) has_int = 1;
            else if (wl == 4 && memcmp(w, "long", 4) == 0) has_long = 1;
            else if (wl == 5 && memcmp(w, "short", 5) == 0) has_short = 1;
            else if (wl == 4 && memcmp(w, "char", 4) == 0) has_char = 1;
            else if (wl == 6 && memcmp(w, "size_t", 6) == 0) has_long = 1;
            continue;
        }
        q++;
    }
    return has_int && !has_long && !has_ptr && !has_short && !has_char;
}

#endif
