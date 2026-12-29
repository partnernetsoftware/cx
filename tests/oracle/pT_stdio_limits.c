/* Limits of <stdio.h>: the most open streams, the longest file name, the directory of temporary files. */
#include <stdio.h>
int main(void) { FILE *f[FOPEN_MAX]; char name[FILENAME_MAX]; int n = 0; while (n + 3 < FOPEN_MAX && (f[n] = fopen("/dev/null", "r"))) n++; printf("%s %d %d %d\n", P_tmpdir, FOPEN_MAX, (int)sizeof name, n); return 0; }
