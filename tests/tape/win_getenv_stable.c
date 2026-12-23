/* Regression test: Windows getenv keeps one stable copy per variable name (no 2-slot overwrite). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    /* Force selection of builtin cx_libc_src_a64_win_env getenv() on win/arm64. */
    if (setenv("GV_Z", "1", 1) != 0) {
        fprintf(stderr, "FAIL init GV_Z\n");
        return 1;
    }

    /* 1. Missing variable must return NULL */
    unsetenv("CX_ENV_MISSING_TEST");
    if (getenv("CX_ENV_MISSING_TEST") != 0) {
        fprintf(stderr, "FAIL missing\n");
        return 1;
    }

    /* 2. 20 distinct variables (> initial cap 16) across table growth must not overwrite earlier pointers */
    char names[20][32];
    char wants[20][32];
    char *ptrs[20];
    int i;
    for (i = 0; i < 20; i++) {
        snprintf(names[i], sizeof names[i], "CX_ENV_S_%02d", i);
        snprintf(wants[i], sizeof wants[i], "val_%02d_payload", i);
        if (setenv(names[i], wants[i], 1) != 0) {
            fprintf(stderr, "FAIL setenv %d\n", i);
            return 1;
        }
    }
    for (i = 0; i < 20; i++) {
        ptrs[i] = getenv(names[i]);
        if (!ptrs[i]) {
            fprintf(stderr, "FAIL getenv %d null\n", i);
            return 1;
        }
    }
    for (i = 0; i < 20; i++) {
        if (strcmp(ptrs[i], wants[i]) != 0) {
            fprintf(stderr, "FAIL overwrite %d got=%s want=%s\n", i, ptrs[i], wants[i]);
            return 1;
        }
    }

    /* 3. Updating variable 0 must return the updated value without clobbering 1..19 */
    if (setenv(names[0], "val_00_updated_much_longer_value", 1) != 0) {
        fprintf(stderr, "FAIL update 0\n");
        return 1;
    }
    char *p0 = getenv(names[0]);
    if (!p0 || strcmp(p0, "val_00_updated_much_longer_value") != 0) {
        fprintf(stderr, "FAIL after update 0\n");
        return 1;
    }
    for (i = 1; i < 20; i++) {
        if (strcmp(ptrs[i], wants[i]) != 0) {
            fprintf(stderr, "FAIL clobber after update %d\n", i);
            return 1;
        }
    }

    /* 4. Case-insensitive same-name lookup/update on Windows */
    if (setenv("CX_ENV_CASE", "case_v1", 1) != 0) { fprintf(stderr, "FAIL case set\n"); return 1; }
    char *pc1 = getenv("cx_env_case");
    if (!pc1 || strcmp(pc1, "case_v1") != 0) { fprintf(stderr, "FAIL case get1\n"); return 1; }
    if (setenv("cx_env_case", "case_v2", 1) != 0) { fprintf(stderr, "FAIL case set2\n"); return 1; }
    char *pc2 = getenv("CX_ENV_CASE");
    if (!pc2 || strcmp(pc2, "case_v2") != 0) { fprintf(stderr, "FAIL case get2\n"); return 1; }
    unsetenv("CX_ENV_CASE");

    /* 5. Unsetting variable 1 must return NULL without clobbering 2..19 */
    if (unsetenv(names[1]) != 0 || getenv(names[1]) != 0) {
        fprintf(stderr, "FAIL unset 1\n");
        return 1;
    }
    for (i = 2; i < 20; i++) {
        if (strcmp(ptrs[i], wants[i]) != 0) {
            fprintf(stderr, "FAIL clobber after unset %d\n", i);
            return 1;
        }
    }

    /* 6. Existing empty value (non-NULL, len 0) on win/arm64 SetEnvironmentVariableA */
#if defined(__aarch64__)
    if (setenv("CX_ENV_EMPTY", "", 1) != 0) { fprintf(stderr, "FAIL set empty\n"); return 1; }
    char *pemp = getenv("CX_ENV_EMPTY");
    if (!pemp || pemp[0] != 0) { fprintf(stderr, "FAIL get empty\n"); return 1; }
    if (unsetenv("CX_ENV_EMPTY") != 0 || getenv("CX_ENV_EMPTY") != 0) {
        fprintf(stderr, "FAIL unset empty\n");
        return 1;
    }
#endif

    for (i = 0; i < 20; i++) unsetenv(names[i]);
    unsetenv("GV_Z");
#if defined(__aarch64__)
    puts("WIN_GETENV_STABLE PASS cases=8");
#else
    puts("WIN_GETENV_STABLE PASS cases=7");
#endif
    return 0;
}
