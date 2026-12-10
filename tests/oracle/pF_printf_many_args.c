#include <stdio.h>

int main(void) {
    char buf[128];
    int n = printf("%s %s %s %s %s %s %s %s %s %s %s %s (%s%%,%s)\n",
                   "01", "02", "03", "04", "05", "06", "07", "08", "09", "10", "11", "12", "65.0", "OK");
    int m = snprintf(buf, sizeof buf,
                     "%s %s %s %s %s %s %s %s %s %s %s %s (%s%%,%s) %*d",
                     "01", "02", "03", "04", "05", "06", "07", "08", "09", "10", "11", "12", "65.0", "OK", 4, 16);
    printf("%d %d |%s|\n", n, m, buf);
    printf("%s %s %s %s %s %s %s %s %s %s %s %s (%s%%,%s) %*d\n",
           "01", "02", "03", "04", "05", "06", "07", "08", "09", "10", "11", "12", "65.0", "OK", 4, 16);
    int clipped = snprintf(buf, 8, "%s%s%s%s%s%s%s%s%s%s%s%s%s%s",
                           "", "", "", "", "", "", "", "", "", "", "", "", "end-", "abcdef");
    printf("%d |%s|\n", clipped, buf);
    return 0;
}
