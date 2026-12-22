/* Regression test: Windows cx_runv_timeout MS C quoting and 32,766 narrow-byte (+NUL = 32,767) limit. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char arg_buf[33000];

static int eq_line(const char *got, size_t n, const char *exp) {
    if (!got) return 0;
    size_t el = strlen(exp);
    if (n == el + 1 && got[el] == '\n') {
        size_t i;
        for (i = 0; i < el; i++) if (got[i] != exp[i]) return 0;
        return 1;
    }
    if (n == el + 2 && got[el] == '\r' && got[el + 1] == '\n') {
        size_t i;
        for (i = 0; i < el; i++) if (got[i] != exp[i]) return 0;
        return 1;
    }
    return 0;
}

static int quote_len_arg(const char *s) {
    int need_q = (s[0] == 0);
    int k = 0;
    while (s[k]) {
        if (s[k] == ' ' || s[k] == '\t' || s[k] == '"') { need_q = 1; break; }
        k++;
    }
    if (!need_q) return (int)strlen(s);
    int n = 2;
    k = 0;
    while (s[k]) {
        int bs = 0;
        while (s[k] == '\\') { bs++; k++; }
        if (s[k] == 0) { n += bs * 2; break; }
        if (s[k] == '"') { n += bs * 2 + 2; k++; }
        else { n += bs + 1; k++; }
    }
    return n;
}

int main(int argc, char **argv) {
    if (argc > 1 && strcmp(argv[1], "--echo") == 0) {
        int i;
        for (i = 2; i < argc; i++) printf("[%s]", argv[i]);
        printf("\n");
        return 0;
    }
    if (argc > 1 && strcmp(argv[1], "--len") == 0) {
        if (argc != 4) { printf("BAD_ARGC=%d\n", argc); return 2; }
        size_t n = strlen(argv[2]);
        printf("len=%d first=%c last=%c tail=%s\n", (int)n, n ? argv[2][0] : '?', n ? argv[2][n - 1] : '?', argv[3]);
        return 0;
    }
    if (argc > 2 && strcmp(argv[1], "--touch") == 0) {
        FILE *f = fopen(argv[2], "wb");
        if (f) { fputs("RAN", f); fclose(f); }
        puts("TOUCHED");
        return 0;
    }

    /* 1. MS C quoting: quotes, trailing backslashes, empty arg, backslash before quote */
    char *av1[] = { argv[0], "--echo", "a\"b", "c d\\", "", "e", "x\\\"y", "a\\\\b", "\\\\\\\"", 0 };
    char *o1 = 0; size_t n1 = 0;
    int rc1 = cx_runv_timeout(av1, 8, &o1, &n1);
    const char *exp1 = "[a\"b][c d\\][][e][x\\\"y][a\\\\b][\\\\\\\"]";
    if (rc1 != 0 || !eq_line(o1, n1, exp1)) {
        fprintf(stderr, "FAIL quote rc=%d n=%d got=%s exp=%s\n", rc1, (int)n1, o1 ? o1 : "(null)", exp1);
        return 1;
    }
    free(o1);

    /* 2. Exact 32,766 narrow-byte boundary (with quote/backslash expansion) must succeed */
    int base_len = quote_len_arg(argv[0]) + 1 + 5 + 1 + 1 + 2; /* exe + " --len " + <arg> + " OK" */
    int target_arg_quoted = 32766 - base_len;
    /* Construct arg with leading space+quote+backslash so quoting expands it:
       "a b\"\\" -> quoted is "\"a b\\\"\\\\\"" (len = 1 + 3 + 2 + 4 + 1 = 11 for raw len 6, +5 expansion).
       Pad with 'a' so quoted length == target_arg_quoted. */
    int pad_exact = target_arg_quoted - 11;
    if (pad_exact < 10 || pad_exact > 32800) { fprintf(stderr, "FAIL bad pad %d\n", pad_exact); return 1; }
    arg_buf[0] = 'a'; arg_buf[1] = ' '; arg_buf[2] = 'b';
    int i;
    for (i = 0; i < pad_exact; i++) arg_buf[3 + i] = 'a';
    arg_buf[3 + pad_exact] = '"';
    arg_buf[4 + pad_exact] = '\\';
    arg_buf[5 + pad_exact] = '\\';
    arg_buf[6 + pad_exact] = 0;
    int raw_len = 6 + pad_exact;
    if (base_len + quote_len_arg(arg_buf) != 32766) {
        fprintf(stderr, "FAIL math %d\n", base_len + quote_len_arg(arg_buf));
        return 1;
    }
    char *av2[] = { argv[0], "--len", arg_buf, "OK", 0 };
    char *o2 = 0; size_t n2 = 0;
    int rc2 = cx_runv_timeout(av2, 8, &o2, &n2);
    char exp2[96];
    snprintf(exp2, sizeof exp2, "len=%d first=a last=\\ tail=OK", raw_len);
    if (rc2 != 0 || !eq_line(o2, n2, exp2)) {
        fprintf(stderr, "FAIL exact32766 rc=%d n=%d got=%s exp=%s\n", rc2, (int)n2, o2 ? o2 : "(null)", exp2);
        return 1;
    }
    free(o2);

    /* 3. Exact 32,767 narrow-byte over-limit must return -1 without touching capture file or spawning */
    const char *td = getenv("TEMP");
    if (!td || !td[0]) td = getenv("TMP");
    if (!td || !td[0]) td = ".";
    char marker[320], cap_sentinel[320];
    snprintf(marker, sizeof marker, "%s\\cx_runv_m_%d.flg", td, getpid());
    snprintf(cap_sentinel, sizeof cap_sentinel, "%s\\cx_r_%d.tmp", td, getpid());
    remove(marker);
    /* Positive control for marker: valid short --touch call must create marker */
    char *av_pos[] = { argv[0], "--touch", marker, 0 };
    char *op = 0; size_t np = 0;
    int rcp = cx_runv_timeout(av_pos, 8, &op, &np);
    FILE *mp = fopen(marker, "rb");
    if (rcp != 0 || !eq_line(op, np, "TOUCHED") || !mp) {
        if (mp) fclose(mp);
        remove(marker);
        fprintf(stderr, "FAIL marker pos ctrl rc=%d\n", rcp);
        return 1;
    }
    fclose(mp); free(op); remove(marker);
    /* Write sentinel into exact capture filename cx_r_<pid>.tmp before over-limit call */
    const char *sent_txt = "SENTINEL_UNTOUCHED";
    FILE *sf = fopen(cap_sentinel, "wb");
    if (!sf) { fprintf(stderr, "FAIL write sentinel\n"); return 1; }
    fwrite(sent_txt, 1, strlen(sent_txt), sf);
    fclose(sf);

    int base3 = quote_len_arg(argv[0]) + 1 + 7 + 1 + quote_len_arg(marker) + 1; /* exe + " --touch " + marker + " " */
    int over_pad = (32767 - base3) - 11;
    arg_buf[0] = 'a'; arg_buf[1] = ' '; arg_buf[2] = 'b';
    for (i = 0; i < over_pad; i++) arg_buf[3 + i] = 'b';
    arg_buf[3 + over_pad] = '"';
    arg_buf[4 + over_pad] = '\\';
    arg_buf[5 + over_pad] = '\\';
    arg_buf[6 + over_pad] = 0;
    if (base3 + quote_len_arg(arg_buf) != 32767) {
        remove(cap_sentinel);
        fprintf(stderr, "FAIL math3 %d\n", base3 + quote_len_arg(arg_buf));
        return 1;
    }
    char *av3[] = { argv[0], "--touch", marker, arg_buf, 0 };
    char *o3 = (char *)1; size_t n3 = 99;
    int rc3 = cx_runv_timeout(av3, 8, &o3, &n3);
    /* Verify capture sentinel still exists with exact bytes (proves __cx_win_create_out was not called) */
    char sbuf[64]; size_t sn = 0;
    sf = fopen(cap_sentinel, "rb");
    if (sf) { sn = fread(sbuf, 1, sizeof sbuf - 1, sf); fclose(sf); }
    sbuf[sn] = 0;
    remove(cap_sentinel);
    if (!sf || sn != strlen(sent_txt) || strcmp(sbuf, sent_txt) != 0) {
        fprintf(stderr, "FAIL over32767 touched capture file got=%s\n", sbuf);
        return 1;
    }
    FILE *mf = fopen(marker, "rb");
    if (mf) { fclose(mf); remove(marker); fprintf(stderr, "FAIL over32767 spawned child\n"); return 1; }
    if (rc3 != -1 || o3 != 0 || n3 != 0) {
        fprintf(stderr, "FAIL over32767 rc=%d out=%p outn=%d\n", rc3, (void *)o3, (int)n3);
        return 1;
    }

    /* 4. Executable path with spaces must be quoted properly */
    char sp_exe[320];
    snprintf(sp_exe, sizeof sp_exe, "%s\\cx runv sp %d.exe", td, getpid());
    FILE *src = fopen(argv[0], "rb");
    FILE *dst = src ? fopen(sp_exe, "wb") : 0;
    if (!src || !dst) {
        if (src) fclose(src);
        if (dst) fclose(dst);
        fprintf(stderr, "FAIL copy sp_exe\n");
        return 1;
    }
    char cpbuf[4096];
    size_t nr;
    while ((nr = fread(cpbuf, 1, sizeof cpbuf, src)) > 0) fwrite(cpbuf, 1, nr, dst);
    fclose(src); fclose(dst);
    char *av4[] = { sp_exe, "--echo", "sp ok", "q\"1", 0 };
    char *o4 = 0; size_t n4 = 0;
    int rc4 = cx_runv_timeout(av4, 8, &o4, &n4);
    remove(sp_exe);
    if (rc4 != 0 || !eq_line(o4, n4, "[sp ok][q\"1]")) {
        fprintf(stderr, "FAIL space_exe rc=%d n=%d got=%s\n", rc4, (int)n4, o4 ? o4 : "(null)");
        return 1;
    }
    free(o4);

    puts("WIN_RUNV_QUOTE_LEN PASS cases=4");
    return 0;
}
