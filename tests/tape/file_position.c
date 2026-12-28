/* C99 7.19.9.1 and 7.19.9.3: fgetpos and fsetpos. */
#include <stdio.h>
#include <string.h>

static int apart(int (*get)(FILE *, fpos_t *), int (*set)(FILE *, const fpos_t *), FILE *f) {
    fpos_t here[2];
    if (get(f, here) || fgetc(f) == EOF || get(f, here + 1) || set(f, here)) return -1;
    int first = fgetc(f);
    return set(f, here + 1) ? -1 : first;
}

int main(void) {
    FILE *f = tmpfile();
    fpos_t start, middle;
    char text[8] = "";
    if (!f || fgetpos(f, &start) || fputs("abcdef", f) == EOF) return 1;
    if (fsetpos(f, &start) || fgetc(f) != 'a' || fgetc(f) != 'b' || fgetpos(f, &middle)) return 2;
    fpos_t copy = middle; /* an object type that can be assigned */
    if (fread(text, 1, 7, f) != 4 || !feof(f) || strcmp(text, "cdef")) return 3;
    if (fsetpos(f, &copy) || feof(f) || fgetc(f) != 'c') return 4;
    if (ungetc('z', f) != 'z' || fsetpos(f, &middle) || fgetc(f) != 'c') return 5; /* the pushed back character is gone */
    if (fsetpos(f, &middle) || fputc('X', f) != 'X' || fsetpos(f, &start) || !fgets(text, 8, f) || strcmp(text, "abXdef")) return 6;
    if (fsetpos(f, &start) || apart(fgetpos, fsetpos, f) != 'a' || fgetc(f) != 'b') return 7;
    fclose(f);
    puts("FILE_POSITION PASS cases=7");
    return 0;
}
