// covers: C99-6.8.5.3
/* C99 6.8.5p3: the declaration of a for statement declares objects only. */
int main(void) {
    for (int i = (enum { LAST = 5 })3; i < 5; i++) {}
    return 0;
}
