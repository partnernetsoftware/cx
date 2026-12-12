/* Only launched through the system under test. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc, char **argv) {
    if (argc != 2) return 2;
    if (!strcmp(argv[1],"marker")) {
        FILE *f = fopen("started.bin","wb");
        if (!f || fputc('Y',f) == EOF || fclose(f)) return 3;
        return 127;
    }
    const char *value = getenv("CX_TIME_FIXTURE");
    if (!value || strcmp(value,"inherited") || strcmp(argv[1],"two words")) return 4;
    printf("child:%s,%s;",value,argv[1]);
    return 0;
}
