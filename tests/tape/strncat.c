#include <stdio.h>
#include <string.h>

int main(void) {
    char buf[32];
    char *r;

    memset(buf, 'X', sizeof buf);
    buf[0] = '\0';
    r = strncat(buf, "hello", 0);
    printf("nc0:%d:%s:%zu\n", r == buf, buf, strlen(buf));

    memset(buf, 'X', sizeof buf);
    strcpy(buf, "ab");
    r = strncat(buf, "", 5);
    printf("nc1:%d:%s:%zu\n", r == buf, buf, strlen(buf));

    memset(buf, 'X', sizeof buf);
    strcpy(buf, "ab");
    r = strncat(buf, "cdefgh", 3);
    printf("nc2:%d:%s:%zu:%d\n", r == buf, buf, strlen(buf), (int)(unsigned char)buf[5]);

    memset(buf, 'X', sizeof buf);
    strcpy(buf, "ab");
    r = strncat(buf, "cd", 2);
    printf("nc3:%d:%s:%zu:%d\n", r == buf, buf, strlen(buf), (int)(unsigned char)buf[4]);

    memset(buf, 'X', sizeof buf);
    strcpy(buf, "ab");
    r = strncat(buf, "cd", 10);
    printf("nc4:%d:%s:%zu:%d\n", r == buf, buf, strlen(buf), (int)(unsigned char)buf[4]);

    memset(buf, 'X', sizeof buf);
    buf[0] = '\0';
    r = strncat(buf, "xyz", 10);
    printf("nc5:%d:%s:%zu\n", r == buf, buf, strlen(buf));
    return 0;
}
